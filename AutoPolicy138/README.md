# AutoPolicy138

138 客户端 F12 自动挂机的两个 DLL 的源码。

## 产物

| 文件 | 说明 |
|---|---|
| `AutoPolicy138.dll` | 策略引擎：内嵌 Lua 5.1 + 152 原始 `autopolicy` 脚本（`third_party/autopolicy`），导出 `AP_Create`/`AP_Step`/`AP_Destroy` 等 |
| `AutoPolicyBridge.dll` | 138 进程内的桥接层：装钩子、读状态、翻译动作（依赖 `AutoPolicy138.dll`） |

## 构建

```powershell
& './AutoPolicy138/build.ps1'
```

依赖：MSYS2 MINGW32（GCC）、CMake、Ninja、Python 3。`third_party/` 已自带 Lua 5.1 源码和 152 策略脚本，不需要外部路径。

产物在 `build-x86/`：`AutoPolicy138.dll`、`AutoPolicyBridge.dll`。

## 部署

把两个 DLL 复制到 `element\`（与 `elementclient.exe` 同目录），并用 `patch_exe.ps1 -Deploy` 打补丁：

```powershell
powershell -File './AutoPolicy138/patch_exe.ps1' -Deploy
```

`patch_exe.ps1` 给 `elementclient.exe` 加 `.ap` 区段 + 入口 trampoline（`LoadLibrary("AutoPolicyBridge.dll")` 后接原入口前 5 字节再跳回 `entry+5`）。幂等、先备份，`-Restore` 还原。

## 桥接层做了什么

`bridge.cpp` 的 `DllMain` 重定向 `CECGameRun::Tick` 的唯一调用点（VA `0x4381DF`，`__thiscall`），每帧：

1. 读 138 客户端内存（`scene`、选中目标、角色、HP/MP、技能冷却、背包、状态图标…）
2. 构建 `AP_Snapshot` 调 `AP_Tick138`（策略引擎）
3. 把 `AP_Output` 翻译成 138 原生动作：`sub_473D20` 选中/取消、`sub_473880` 选下一目标、`sub_469D40` 技能、`sub_45B110` 拾取、`sub_663680` 吃药

详细偏移与实机验证记录见根目录 `patch方案.md`、`138辅助功能分析.md`。

## 设置

- `Ctrl+F12` 打开设置窗口（「设置」「技能」两个页签）
- 配置按角色名保存到 `element\userdata\auto\<角色名>.ini`

> AI生成
