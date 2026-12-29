# 138 客户端 F12 自动挂机集成

**版本 1.0.0**

在 138 版 `elementclient.exe` 上，通过 PE 补丁 + 桥接 DLL 接入 152 的 F12 自动挂机策略。
不改协议、不改服务端、不改资源包；只改 exe 字节（加 `.ap` 区段 + 入口 trampoline）并放置两个 DLL。

## 功能（v1.0.0）

| 功能 | 说明 |
|---|---|
| F12 自动挂机 | 自动找怪 → 选怪 → 技能循环 → 拾取 → 下一只，F12 开/关 |
| 技能循环 | 首攻技 → 真元技能 → 怪近身 → 技能1–5，冷却/条件不足自动跳下一个 |
| 状态技能（Buff） | 按状态图标检测（图标不在才补）；按 F12 开始时先检查状态 |
| 拾取 | 关闭 / 拾取金币 / 拾取所有（152 的 autopick 三种模式） |
| 药水 | 自动补红 / 九龙补红 / 自动补蓝（百分比阈值 + 冷却） |
| 设置窗口 | Ctrl+F12 打开，「设置」「技能」两个页签 |
| 按角色存配置 | `element\userdata\auto\<角色名>.ini` |
| 运行日志 | 默认关闭（`bridge.cpp` 的 `logFmt` 里注释掉了输出） |

## 目录结构

```
F12挂机集成分析/
├── 集成分析.md           152 F12 挂机的调用链、138 可复用点、实施顺序
├── patch方案.md          PE 补丁机制、原生函数 ABI、桥接设计、实机验证记录
├── 138辅助功能分析.md    138辅助（易语言）功能分析 与 移植设计
├── test_autopolicy.lua   152 原始 Lua 策略的离线验证脚本
└── AutoPolicy138/
    ├── bridge.cpp        138 进程内桥接层（钩子、读状态、翻译动作）
    ├── bridge.h / bridge.lua
    ├── client138.cpp/.h  宿主适配层（AP_Tick138 等）
    ├── policy.cpp/.h     策略引擎（内嵌 Lua 5.1 + 152 原始 autopolicy 脚本）
    ├── decode138.cpp     138 S2C 包解码
    ├── skillnames.inc    技能名表（由 configs_skillstr.txt 生成）
    ├── patch_exe.ps1     幂等补丁脚本（-Deploy / -Restore）
    ├── build.ps1         CMake + Ninja 构建 + ctest
    ├── CMakeLists.txt
    └── build-x86/        构建产物（不进仓库）
```

## 构建

```powershell
& './F12挂机集成分析/AutoPolicy138/build.ps1'
```

依赖：

- MSYS2 MINGW32（GCC）、CMake、Ninja、Python 3
- `third_party/`（已随仓库提供）：Lua 5.1 源码、152 策略脚本
- **pww138 服务端源码（不内置）**：请放到 `../pww138`（即与 `F12挂机集成分析` 同级），或用 `-DPWW138=<路径>` 指定。
  编译需要它的 `cgame/common/protocol.h`（S2C 命令号枚举）；`gs_contract` 测试还需要 `cgame/common/protocol_imp.h` 等

## 部署

```powershell
# 部署补丁 exe + 两个 DLL 到 element 目录（先备份，可还原）
powershell -File './F12挂机集成分析/AutoPolicy138/patch_exe.ps1' -Deploy
Copy-Item './F12挂机集成分析/AutoPolicy138/build-x86/AutoPolicyBridge.dll' 'D:/123pan/WM138/138客户端-版本号1274/element/' -Force
Copy-Item './F12挂机集成分析/AutoPolicy138/build-x86/AutoPolicy138.dll'    'D:/123pan/WM138/138客户端-版本号1274/element/' -Force

# 还原原始 exe
powershell -File './F12挂机集成分析/AutoPolicy138/patch_exe.ps1' -Restore
```

## 使用

- **F12**：开/关自动挂机
- **Ctrl+F12**：打开设置窗口（设置 / 技能）
  - 设置：自动补红/九龙补红/自动补蓝、自动选怪、自动状态、拾取模式（关闭/金币/所有）、挂机半径
  - 技能：首攻技、技能1–5、怪近身、真元≥N、状态1–5

## 文档

- [集成分析.md](集成分析.md) — 152 F12 调用链、138 可复用点、推荐实施顺序
- [patch方案.md](patch方案.md) — PE 事实、补丁机制、原生 ABI、桥接设计、实机验证
- [138辅助功能分析.md](138辅助功能分析.md) — 138辅助功能分析与移植设计
- [AutoPolicy138/README.md](AutoPolicy138/README.md) — 离线验证版说明

## 更新日志

- **1.0.0**（2026-12-29）— 首个版本：F12 自动挂机（搜怪/技能循环/状态/拾取/药水）+ Ctrl+F12 设置窗口 + 按角色存配置

> AI生成
