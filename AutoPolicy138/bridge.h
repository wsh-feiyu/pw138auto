#pragma once
// AutoPolicyBridge —— 138 客户端进程内的宿主桥接层
//
// 加载方式：由 patch 后的 elementclient.exe 入口 trampoline 通过 LoadLibrary 载入，
// DllMain 安装 CECGameRun::Tick 调用点钩子；其余全部逻辑在游戏主线程的 tick 钩子里执行。
// 链接 AutoPolicy138.dll（策略引擎），二者需同目录部署到 138 element 目录。
//
// 只读交换定长数值；不跨模块共享 STL、AUI 对象、虚表或 Lua 状态。
#ifdef __cplusplus
extern "C" {
#endif
// 供 patch 脚本自检/调试：安装钩子并返回 0 表示成功。DllMain 也会自动调用一次。
__declspec(dllexport) int __cdecl AP_BridgeInstall(void);
// 卸载钩子（进程退出前一般无需调用，DllMain 的 DLL_PROCESS_DETACH 会处理）。
__declspec(dllexport) int __cdecl AP_BridgeUninstall(void);
#ifdef __cplusplus
}
#endif
