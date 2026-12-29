# 如何给 138 elementclient.exe 打补丁接入 152 的 F12 挂机

分析日期 2026-12-29。承接同目录 `集成分析.md`（接入可行性）与 `AutoPolicy138/`（离线策略引擎 + 宿主适配层）。本文回答“怎么 patch 这个 exe”：给出 PE 事实、补丁机制、运行时钩子、原生函数 ABI、桥接层设计与实机验证步骤。

**结论先行：不改协议、不改服务端、不改资源包。只改 exe 的两处字节 + 新增一个可执行区段，再在 element 目录放两个 DLL（`AutoPolicyBridge.dll` + `AutoPolicy138.dll`）。** 原理是：入口 trampoline 加载桥接 DLL → DLL 在游戏主线程重定向 `CECGameRun::Tick` 的唯一调用点 → 每帧读取 138 客户端状态、驱动 152 的 Lua 策略、再翻译成 138 原生动作。F12 切换、Ctrl+F12 设置由桥接层在 tick 内轮询。

---

## 1. 为什么能直接 patch：PE 事实

对 `138客户端-版本号1274/element/elementclient.exe`（7,561,317 字节，SHA-256 `ccddd0cc…595e`）只读核对：

| 项 | 值 | 意义 |
|---|---|---|
| 类型 | PE32，Machine `0x14C`（x86） | 固定指令长度，patch 容易 |
| ImageBase | `0x400000` | 所有符号地址 = RVA + 0x400000 |
| ASLR / DEP | 都关闭（DllCharacteristics `0`） | **函数地址固定**，桥接层可硬编码 VA 调用；`.text` 可直接写 |
| 区段 | `.text`(0x1000) `.rdata`(0x61F000) `.data`(0x6C2000) `.tls`(0x762000) `.data1`(0x764000) `.rsrc`(0x765000) | SizeOfImage `0x767000` |
| 导入 | 21 个 DLL；KERNEL32 已导入 `LoadLibraryA`（IAT 槽 VA `0xA1F23C`） | 入口 trampoline 可直接 `call [0xA1F23C]` |
| 校验和 | `0` | 用户态 exe 加载器不校验，改后无需计算 |

关键收益：**无 ASLR → 桥接 DLL 可以用固定 VA 直接 `call` 客户端内部的 `sub_XXXXXX`**；无需解析导出表或动态定位。`.text` 可写 → 运行时改 `call` 目标只需 `VirtualProtect` + 写 4 字节。

反编译文件 `138v29 linux 反编译/elementclient.exe.c`（1,285,901 行）与上述 exe 抽样相符（`verify_client.py` 已对 11 条定长消息校验通过），可作为语义来源。**函数名如 `sub_43D660` 是 VA**，RVA = VA − 0x400000。

---

## 2. 补丁机制：入口 trampoline + 运行时 call-site 钩子

整个集成只做**一个 exe 静态补丁**（入口）和**一个 DLL 运行时钩子**（tick 调用点），其余状态读取、动作派发全部由桥接 DLL 完成。

### 2.1 静态补丁（`AutoPolicy138/patch_exe.ps1` 自动完成）

在 exe 末尾追加一个可执行区段 `.ap`（RVA `0x767000`，`0x60000020`），写入：

```
; 入口 trampoline（位于 0xB67000）
68 15 70 B6 00        push 0xB67015                ; dllname 地址
FF 15 3C F2 A1 00     call [0xA1F23C]              ; LoadLibraryA("AutoPolicyBridge.dll")
55 8B EC 6A FF        push ebp; mov ebp,esp; push -1   ; 原入口前 5 字节（重定位）
E9 D0 2C E6 FF        jmp  0x9C9CE5                ; 回到原入口 +5
; 0xB67015: "AutoPolicyBridge.dll\0"
```

并把入口点（RVA `0x5C9CE0`，VA `0x9C9CE0`）的前 5 字节改为 `E9 <rel>` 跳到 `0xB67000`。

要点：
- 原入口前 5 字节是 `55 8B EC 6A FF`（`push ebp; mov ebp,esp; push -1`），**恰为 5 字节且与位置无关**，可安全重定位；`entry+5 = 0x9C9CE5` 是下一条指令 `push 0xA55A38` 的边界。
- `LoadLibraryA` 是 `__stdcall`，自动清栈；所以 `push dllname; call [LoadLibraryA]` 之后栈恢复到入口初态，再执行重定位的 prologue，跳回 `entry+5` 时帧与异常处理链完全一致。
- 桥接 DLL 在 `LoadLibraryA` 内部触发 `DllMain(DLL_PROCESS_ATTACH)`，此时仍在主线程、尚未进入 CRT/main，适合装钩子；**不要在 DllMain 里做复杂初始化**（加载器锁），把状态读取延后到首个 tick。
- 若 `AutoPolicyBridge.dll` 缺失，`LoadLibraryA` 返回 0，入口 trampoline 照常跳回原入口——**游戏不受影响**，只是挂机不启用。

脚本幂等：首次运行把原始 exe 备份到 `AutoPolicy138\.temp\elementclient.exe.bak`，之后始终从备份重建，重复运行结果一致。默认输出 `AutoPolicy138\.temp\elementclient_ap.exe`，不覆盖游戏目录；`-Deploy` 才写入 `element\elementclient.exe`（此前可用 `-Restore` 还原）。脚本内含前置校验：入口 prologue、tick 调用点目标、IAT 槽、区段空间，任一项不符即拒绝，避免误 patch 到已改版本。

### 2.2 运行时钩子（桥接 DLL 的 `DllMain` 完成）

`CECGameRun::Tick`（`sub_43D660`）在整份 exe 中**只有一个直接调用点**：

```
0x4381DB: 51            push ecx            ; 传增量毫秒 a2
0x4381DC: 8B 4D 1C      mov ecx,[ebp+0x1C]  ; this（CECGameRun 对象）
0x4381DF: E8 7C 54 00 00  call sub_43D660   ; 唯一调用点
0x4381E4: 84 C0         test al,al
```

桥接 DLL 把 `0x4381DF` 处 `E8` 的 rel32（原指向 `0x43D660`）改成指向其内部 `hookTick`：

```cpp
char __thiscall hookTick(void* gameRun, unsigned elapsed_ms) {
    char r = ((TickFn)0x43D660)(gameRun, elapsed_ms);  // 先跑原逻辑
    bridgeTick(gameRun, elapsed_ms);                    // 再驱动策略
    return r;
}
```

- 因调用点已装好 `this`（ECX）与 `a2`（栈上），`hookTick` 用 `__thiscall` 即可无缝接收；`0x43D660` 未被改动，无需 trampoline 重定位。
- 该调用点每帧执行一次（`CECGame::Run` 内），所以策略 tick 每帧一次；`a2` 是增量毫秒（`sub_43D660` 内用它累加 30ms/100ms 定时器）。
- 修改 `.text` 前用 `VirtualProtect(PAGE_EXECUTE_READWRITE)`，写后 `FlushInstructionCache`。

---

## 3. 原生函数 ABI（桥接层调用；2026-12-29 实机验证通过）

`bridge.cpp` 用固定 VA 调用以下函数。**2026-12-29 已在 138 客户端实机验证**：`scene` 读取链、`role`/`selected`、`sub_45AF70` 普攻返回 1、`sub_473D20(scene,0)` 取消。验证记录见第 6 节。

| 用途 | 函数/字段 | 反编译依据 |
|---|---|---|
| 游戏全局 | `dword_B30D34` @ VA `0xB30D34` | 全文件贯穿 |
| 场景对象 | `scene = *(int*)(*(int*)(*(int*)0xB30D34 + 28) + 52)` | `sub_5F6110`：`v5 = *(_DWORD *)(*((_DWORD *)dword_B30D34 + 7) + 52)` |
| 当前已选目标 id | `*(int*)(scene + 2956)` | `sub_45ED20`（SELECT_TARGET=52 时写 `this+2956`）；`sub_4BB500` case 2 用 `this[739]`=+2956 |
| 宿主角色 id | `*(int*)(scene + 1140)` | `sub_473880`：`v3 == *(_DWORD *)(this + 1140)` 判断“选中的是自己” |
| 选中指定目标 | `sub_473D20(scene, id)`，`(scene, 0)` 取消 | `char __thiscall sub_473D20(void*, int)`；内部 `sub_635340` 发请求 |
| 选下一目标 | `sub_473880(scene)` | `int __thiscall sub_473880(int)`；内部按距离 ≤50 筛选并 `sub_473D20` |
| 普攻 | `sub_45AF70(scene, 0,0,0,-1)` | `char __thiscall sub_45AF70(_DWORD*, char,char,int,int)`；case 2 即普攻 |
| 宿主位置 | `player+60/64/68`（x,y,z） | `sub_43D660`：`sub_401B30(v24, *(v11+60), *(v11+64), *(v11+68))`；`v11=sub_434DB0(*(this+28))` |

对象 id 语义沿用 152 约定 `(id >> 30) == 2` 表示怪物（`client_test.cpp` 的 npc = `0x8000001C` 满足）。**这条也需要实机确认**：若 138 的怪物 id 高位不同，需放宽 `policy.cpp:113` 的类型判定或在桥接层做类型映射。

---

## 4. 桥接层设计（`AutoPolicy138/bridge.cpp`）

职责分三块，全部在游戏主线程：

1. **装钩子**（`DllMain`/`AP_BridgeInstall`）：只重定向 tick 调用点；`AP_Open138()`（策略客户端）延到首个 tick 在 tick 线程上创建（`AP_Open138` 把创建线程记为 owner，在 DllMain 里建会与 tick 线程不一致）。
2. **每帧驱动**（`bridgeTick`）：读 `scene`/`selected`/`role`，构建 `AP_Snapshot`（含跨帧合成的 `AP_Receipt` 事件），调 `AP_Tick138`，执行 `AP_Output` 动作，记录 `last` 供事件关联。
3. **翻译动作**：`AP_SELECT`→`sub_473D20(scene,target)`；`AP_ATTACK`→`sub_45AF70(scene,0,0,0,-1)`；`AP_CANCEL`→`sub_473D20(scene,0)`。取消是否允许由策略侧把关（手动接管时策略不输出取消）。

事件合成（里程碑 1 用跨帧状态迁移，不依赖消息钩子）：`selected` 变到目标 → `AP_EV_SELECTED`；发出攻击后下一帧 `selected` 仍为目标 → `AP_EV_START`（乐观）；`selected` 离开目标 → `AP_EV_STOP`；`selected` 变 0 → `AP_EV_UNSELECTED`。事件用 `last.run/last.target` 打标，交由 `client138.cpp` 的 `receive()` 做运行号/目标号关联与过期过滤。

**里程碑 1 边界（定点普攻）**：只对玩家当前选中的怪物发起一次普攻并跟踪开始/结束；不做自动搜怪、巡逻、拾取、技能、原生 AUI。范围检查用“原点=目标=玩家、距离 0”占位，真实范围由服务端把关。防御式：`scene` 为空、角色 id 为 0、策略客户端未打开时安全跳过。

**里程碑 2（自动搜怪，`auto_select=1`）**：F12 变成循环开关。开启后策略空闲且 `selected==0` 时，桥接层每 500ms 调一次 `sub_473880(scene)`（138 自带的 Tab 候选，返回刚选中的 id，内部已调 `sub_473D20`），拿到候选后以该 id 作为 `AP_Candidate` 并投递 `AP_TOGGLE` 启动一轮；选中确认后走现有状态机普攻，`AP_ENDED` 后回到空闲自动找下一只，直到再按 F12 关闭（`AP_USER_STOP` + cancel）。`AP_SELECT` 统一用 `sub_473D20(scene, out.target)`（目标来自候选，不再重复 Tab 轮换）。`auto_select=0` 时行为与里程碑 1 一致。

配置：与 exe 同目录 `autopolicy138.ini`（可选）：`radius`（默认 30）、`limit_ms`（默认 600000）、`auto_select`（默认 0）、`autopick`（0 不捡 / 1 全捡 / 2 只捡金币，默认 0）。日志写 `autopolicy_bridge.log`（同目录）。

**里程碑 3（拾取，`autopick=1/2`）**：在 autoLoop 里、策略空闲且 `selected==0` 时先拾取。`sub_6165B0(npcMgr, 10.0f, 1)` 找 10 单位内最近的掉落对象（`+272`=对象 id、`+276`=模板 id），按 `autopick` 过滤（`2` 时只捡 tid=3044 金币），然后调 138 的拾取命令 `sub_45B110(scene)`（内部带忙碌检查与 `sub_46FF30`）。附近有可捡的就一直捡：每 400ms 扫描、同一下落 800ms 内不重发、3 秒未消失则放弃该掉落；并等拾取工作（work type **11 = WORK_PICKUP**；10 是 WORK_SIT，切勿弄错）结束再找怪。`sub_6165B0` 的入参链：`*(*(*(g0+28)+28)+40)` = npcMgr。

### 与既有工程的关系

- `AutoPolicy138.dll`：策略引擎（内嵌 Lua 5.1 + 152 原始 `autopolicy` 脚本），已有 5 项测试全绿。
- `client138.cpp`（`AP_Tick138` 等）：宿主适配层，负责候选选择、事件关联、超时/取消；`bridge.cpp` 只是它的**真实 138 宿主**，替代离线版 `lab.cpp` 的模拟输入。
- `bridge.cpp` 不持有客户端对象跨模块共享；只交换定长数值（`AP_Snapshot`/`AP_Output`）。

---

## 5. 部署与产物

构建（工作区根目录，需 MSYS2 MINGW32 + CMake + Ninja + 152 Lua 源）：

```powershell
& './F12挂机集成分析/AutoPolicy138/build.ps1'
```

产物（`AutoPolicy138/build-x86/`）：`AutoPolicyBridge.dll`、`AutoPolicy138.dll`（策略引擎）。补丁（改副本，不覆盖）：

```powershell
powershell -File './F12挂机集成分析/AutoPolicy138/patch_exe.ps1'        # 输出 .temp\elementclient_ap.exe
```

部署到游戏目录（先备份，再打补丁，可还原）：

```powershell
powershell -File './F12挂机集成分析/AutoPolicy138/patch_exe.ps1' -Deploy
powershell -File './F12挂机集成分析/AutoPolicy138/patch_exe.ps1' -Restore
```

部署时把 `AutoPolicyBridge.dll`、`AutoPolicy138.dll` 复制到 `138客户端-版本号1274/element/`（与 exe 同目录，`LoadLibraryA` 与依赖解析都从这里找）。`elementclient.exe` 由 `-Deploy` 替换。

---

## 6. 实机验证顺序（关键：先确认 ABI，再放开功能）

补丁机制（入口 trampoline、区段、调用点）已离线验证；**2026-12-29 实机验证通过**（见下方记录）。按此顺序推进，每步通过再进下一步：

1. **加载自检** ✅ 通过（2026-12-29）：启动到登录框无崩溃；DLL 加载成功（`AutoPolicyBridge.dll` 在进程模块列表里）；`0x4381DF` 处 rel32 被改写为 `hookTick`（0x664F1F70 = base 0x664F0000 + RVA 0x1F70，nm 确认）。
2. **只读状态** ✅ 通过：`0xB30D34 → g0+28 → obj7+52 → scene`，`role=1026`、`selected` 高位 `>>30==2`（怪）→ 读取链正确。
3. **定点普攻** ✅ 通过（2026-12-29）：手动选怪 → F12 → `state=3` → `state=4 action=2` → `action: attack ok=1` → `state=5` → 5.7 秒后 `state=0 reason=7`（AP_ENDED）→ 再按 F12 → `state=0 action=3 reason=1`（AP_USER_STOP）+ `action: cancel`。
4. **ABI 修正** — 已用掉两次修正（只改了 `bridge.cpp`）：
   - `swprintf(..., L"%s\\autopolicy_bridge.log", dir)` 用 `%s` 拼宽路径，被 MinGW 的 C99 实现按**窄字符串**截断（`"D"`）→ 日志从未写出；改成 `%ls`。
   - `AP_Open138()` 在 DllMain（主线程）创建，`owner` 与 tick 线程不一致 → `AP_Tick138` 返回 `AP_WRONG_THREAD(-2)`；改为首个 tick 时在 tick 线程上创建，并在返回 `-2` 时于当前线程重建。
5. **放开功能**：部分完成 —— 自动搜怪 ✅、拾取 ✅（2026-12-29，见下方记录）；待做：巡逻、技能、原生 AUI（`Win_AutoPolicy`，见 `集成分析.md` 第四步）。

### 实机验证记录（2026-12-29）

`element\autopolicy_bridge.log` 关键行：

```
[12:26:22.306] config: radius=30 limit_ms=600000 auto_select=0
[12:26:22.307] client opened on tick thread tid=26976
[12:27:42.807] key: F12
[12:27:42.809] state=3 action=0 reason=0 target=-2146420423 run=1
[12:27:43.021] state=4 action=2 reason=0 target=-2146420423 run=1
[12:27:43.021] action: attack target=-2146420423 ok=1
[12:27:43.035] state=5 action=0 reason=0 target=-2146420423 run=1
[12:27:48.707] state=0 action=0 reason=7 target=-2146420423 run=1
[12:27:57.756] key: F12
[12:27:57.971] action: attack target=-2146420425 ok=1
[12:27:58.570] key: F12
[12:27:58.570] state=0 action=3 reason=1 target=-2146420425 run=2
[12:27:58.572] action: cancel target=-2146420425
```

结论：定点普攻（选怪→F12→普攻→结束/停止）全链路跑通；取消动作已下发（画面效果未单独确认）。

**里程碑 2 实机记录（`auto_select=1`）**：

```
[12:59:57.188] key: F12 (auto loop on)
[12:59:57.188] auto: find -> -2146420423
[12:59:57.188] auto: toggle target=-2146420423
[12:59:57.190] state=1 action=0 reason=0 target=-2146420423 run=1   ← SEARCH
[12:59:57.399] state=2 action=1 reason=0 target=-2146420423 run=1   ← CONFIRM + AP_SELECT
[12:59:57.401] action: select target=-2146420423
[12:59:57.599] state=4 action=2 reason=0 target=-2146420423 run=1   ← WAIT + AP_ATTACK
[12:59:57.601] action: attack target=-2146420423 ok=1
[12:59:57.614] state=5 action=0 reason=0 target=-2146420423 run=1   ← ACTIVE
[13:00:00.107] state=0 action=0 reason=7 target=-2146420423 run=1   ← AP_ENDED（怪死）
[13:00:00.122] auto: find -> -2146420425
[13:00:00.122] auto: toggle target=-2146420425                        ← run=2
...
[13:00:03.603] state=0 action=0 reason=7 target=-2146420425 run=2
[13:00:03.616] auto: find -> -2146403061                            ← run=3
...
[13:00:48.664] state=0 action=0 reason=7 target=-2146403061 run=3
[13:00:48.678] auto: find -> -2146403060                            ← run=4（选中已确认，state 直接 3=READY）
...
[13:00:57.334] key: F12 (auto loop off)
[13:00:57.334] state=0 action=3 reason=1 target=-2146403060 run=4
[13:00:57.335] action: cancel target=-2146403060
```

结论：自动搜怪循环跑通——4 轮连续“找怪→选中→普攻→怪死→找下一只”，F12 关闭后 `AP_USER_STOP` + cancel。

**里程碑 3 实机记录（`autopick=1`）**：

```
[13:25:37.928] config: radius=30 limit_ms=600000 auto_select=1 autopick=1
[13:25:56.407] state=0 action=0 reason=7 target=-2146417832 run=1   ← 怪死
[13:25:56.425] pickup: id=-1072684323 tid=8083
[13:25:56.827] pickup: id=-1072684322 tid=3044
[13:25:57.642] pickup: id=-1072684322 tid=3044                      ← 800ms 后重发
[13:25:58.627] auto: find -> -2146417831                           ← 捡完继续找怪
[13:25:58.846] action: attack target=-2146417831 ok=1
...（本轮共 13 轮循环、6 个掉落，全部捡起并继续）
[13:28:10.253] key: F12 (auto loop off)
[13:28:10.253] state=0 action=3 reason=1 target=-2146417830 run=13
[13:28:10.253] action: cancel target=-2146417830
```

退出无崩溃（`EC.log`：`Log file closed successfully!`，无新 dump）。

本轮修复的三个问题：
1. **只拾取一次** → 原逻辑发出一次拾取后因 1.5s 防重发返回“不在拾取”，立刻去找怪，附近其他掉落被丢下。改为捡到附近没有可捡的掉落为止。
2. **拾取后立刻攻击被吞** → 拾取命令发出 13ms 后就找怪+攻击，角色还在拾取工作里。改为等 `WORK_PICKUP` 结束。
3. **退出崩溃** → dump 定位 `sub_473880` 内 `*(this+1780)` 空指针（`this=0`，读地址 `0x6F4`）：登出后 `scene=NULL` 仍调 `FN_FINDNEXT(NULL)`。改为离场重置循环 + `scene` 判空。
4. 工作类型编号弄错（`10`=WORK_SIT 打坐，`11`=WORK_PICKUP）→ 打坐时卡 10 秒；已改 `11`。

**已知限制（本版）**：事件由轮询合成，非消息驱动，攻击结束依赖“目标被取消选中”；目标死亡后若客户端不自动取消选中，需等 30 秒追踪超时。位置/范围用占位值，真实寻路与越界返回未做。自动搜怪只做“最近一只”，没有优先级（打我的怪优先）、没有巡逻、没有技能。拾取后要等 `WORK_PICKUP` 结束，偶尔会停 6-10 秒（角色走过去捡的动作时长）；`autopick=2` 时如果最近的掉落不是金币会被一直跳过（未做排除列表）。

---

## 7. 风险与取舍

| 风险 | 处置 |
|---|---|
| 原生函数签名/偏移为反编译推断 | 按第 6 节逐步验证；每步失败只改 `bridge.cpp`，不动已确认的机制 |
| 对象 id 高位约定未必与 152 相同 | 验证后放宽 `policy.cpp` 判定或桥接层映射 |
| `scene` 全局链在切图/换角时变化 | 桥接层每帧重读 `scene`；`role`/`world` 变化时策略自动停止（`client138.cpp` 已处理） |
| 加载器锁内做复杂初始化 | DllMain 只装钩子；策略/状态初始化延后到首个 tick |
| `AP_Open138` 的线程归属 | 在首个 tick（tick 线程）创建客户端；`AP_Tick138` 返回 `AP_WRONG_THREAD` 时于当前线程重建（旧对象不释放） |
| patch 命中已改版本的 exe | 脚本前置校验（入口 prologue、调用点、IAT、区段），不符即拒绝 |
| 影响玩家手动操作 | 动作只在策略轮次内下发；手动接管时策略不输出取消（`AP_TAKEOVER`→无取消） |

**不采用**：改 IAT（空间不足）、整段热补丁 trampoline（需重定位，脆弱）、把 152 整套客户端改兼容 138（成本过高）、把策略放进 gs（改变运行语义）。入口 trampoline + 运行时 call-site 钩子是**最小侵入且可逆**（`-Restore`）的方案。

> AI生成
