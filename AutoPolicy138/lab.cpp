#define UNICODE
#define _UNICODE
#include <windows.h>
#include <cwchar>
#include <initializer_list>
#include <cstdio>
#include <shellapi.h>
#include "client138.h"

// 离线宿主只驱动自己的窗口，所有反馈均由同一个消息线程生成。
namespace {
AP_Client *policy;
constexpr int32_t npc = -2147483647;
const AP_Candidate monsters[] = {{npc+1,{14,0,0},1},{npc,{3,0,4},1},{npc+2,{2,0,0},0}};
AP_Receipt receipt={};
AP_Snapshot f = {sizeof(AP_Snapshot),0,1,7,AP_WORLD|AP_ALIVE|AP_WEAPON,npc,{},30,60000,0,monsters,3,&receipt,0};
AP_Output out = {};
bool settings = false, respond = true;
unsigned pending = 0, attacks = 0, cancels = 0;
DWORD previous;
const wchar_t *states[] = {L"已停止",L"寻找目标",L"等待选中确认",L"目标已选中",L"等待普攻反馈",L"持续普攻",L"追踪中"};
const wchar_t *reasons[] = {L"",L"F12 停止",L"角色或装备不可用",L"目标不可用",L"角色或目标改变",L"手动接管",L"等待反馈超时",L"战斗结束",L"请求被拒绝",L"策略脚本错误",L"运行时间已到"};
void logLine(HWND w, const wchar_t *text) {
    HWND list = GetDlgItem(w,108);
    if (SendMessage(list,LB_GETCOUNT,0,0) >= 100) SendMessage(list,LB_DELETESTRING,0,0);
    LRESULT index=SendMessage(list,LB_ADDSTRING,0,reinterpret_cast<LPARAM>(text));
    SendMessage(list,LB_SETTOPINDEX,index,0);
}
void update(HWND w, DWORD ms, unsigned key=AP_NONE, unsigned flags=0) {
    if (!out.state && key==AP_TOGGLE) {
        f.auto_select=IsDlgButtonChecked(w,105)==BST_CHECKED;
        f.selected=f.auto_select ? 0 : npc;
        respond=IsDlgButtonChecked(w,106)!=BST_CHECKED;
        attacks=cancels=pending=0;
    }
    f.event_count=0;
    if (respond && pending && ms) {
        if (pending>ms) pending-=ms;
        else {
            pending=0;
            if (out.state==AP_CONFIRM) {
                receipt.event.type=AP_EV_SELECTED;
                f.selected=receipt.event.target;
                f.event_count=1;
                logLine(w,L"模拟反馈 · 已选中怪物");
            }
            if (out.state==AP_WAIT) {
                receipt.event.type=AP_EV_START;
                f.event_count=1;
                logLine(w,L"模拟反馈 · 普攻开始");
            }
        }
    }
    uint32_t before=out.state;
    if (key && AP_PostKey138(policy,key,flags)!=AP_SUCCESS) { logLine(w,L"按键提交失败"); return; }
    f.elapsed_ms=ms; f.flags|=flags; out.size=sizeof(out);
    int code=AP_Tick138(policy,&f,&out);
    f.flags&=~flags;
    if (code!=AP_SUCCESS) { logLine(w,L"模块调用失败"); return; }
    if (!before && out.state) logLine(w,L"策略启动 · 单目标，半径 30，最长 60 秒");
    if (out.action==AP_SHOW_SETTINGS) settings=!settings;
    if (out.action==AP_SELECT || out.action==AP_ATTACK) {
        pending=350;
        receipt={f.role,f.world,out.run,out.target,{}};
        receipt.event.size=sizeof(AP_Event); receipt.event.target=out.target;
        if (out.action==AP_SELECT) logLine(w,L"策略请求 · 选中怪物");
        else { ++attacks; logLine(w,L"策略请求 · 发起普攻"); }
    }
    if (out.action==AP_CANCEL) { ++cancels; logLine(w,L"策略请求 · 取消本轮动作"); }
    if (out.reason) logLine(w,reasons[out.reason]);
    if (!out.state) pending=0;
    if (before==out.state && !out.action && !out.reason && !key && ms) return;
    for (int id : {105,106}) EnableWindow(GetDlgItem(w,id),settings && !out.state);
    EnableWindow(GetDlgItem(w,104),out.state!=AP_OFF);
    SetDlgItemText(w,102,out.state ? L"停止   F12" : L"启动   F12");
    SetDlgItemText(w,103,settings ? L"收起设置   Ctrl+F12" : L"打开设置   Ctrl+F12");
    wchar_t buf[128];
    swprintf(buf,128,L"%ls     ·     第 %u 轮     ·     普攻请求 %u 次     ·     取消 %u 次",states[out.state],out.run,attacks,cancels);
    SetDlgItemText(w,101,buf);
}
INT_PTR CALLBACK proc(HWND w,UINT msg,WPARAM wp,LPARAM) {
    if (msg==WM_INITDIALOG) {
        SetWindowText(w,L"AutoPolicy 138  |  单目标离线验证");
        SetDlgItemText(w,100,L"离线测试窗口    仅使用模拟角色和怪物，不连接游戏服务端");
        SetDlgItemText(w,104,L"模拟手动接管");
        SetDlgItemText(w,105,L"自动选中模拟怪物");
        SetDlgItemText(w,106,L"模拟反馈超时");
        SetDlgItemText(w,107,L"本次运行记录");
        logLine(w,L"默认已选中目标。停止时按 Ctrl+F12 可修改下一轮设置。");
        update(w,0);
        previous=GetTickCount(); return TRUE;
    }
    if (msg==WM_TIMER) { DWORD now=GetTickCount(); update(w,now-previous); previous=now; return TRUE; }
    if (msg==WM_COMMAND) {
        switch(LOWORD(wp)) {
            case 102: update(w,0,AP_TOGGLE); return TRUE;
            case 103: update(w,0,AP_SETTINGS); return TRUE;
            case 104: update(w,0,0,AP_MANUAL); return TRUE;
            case IDCANCEL: DestroyWindow(w); return TRUE;
        }
    }
    if (msg==WM_CLOSE) { DestroyWindow(w); return TRUE; }
    if (msg==WM_DESTROY) { if (out.state) update(w,0,AP_TOGGLE); PostQuitMessage(0); return TRUE; }
    return FALSE;
}
bool onKey(HWND w, WPARAM vk, LPARAM lp, bool ctrl) {
    if (vk!=VK_F12) return false;
    if (!(lp & (1L<<30))) update(w,0,ctrl ? AP_SETTINGS : AP_TOGGLE);
    return true;
}
bool smoke(HWND w) {
    onKey(w,VK_F12,0,true);
    if (!IsWindowEnabled(GetDlgItem(w,105))) return false;
    CheckDlgButton(w,105,BST_CHECKED);
    onKey(w,VK_F12,0,false); onKey(w,VK_F12,1L<<30,false);
    for (int i=0;i<30;++i) update(w,100);
    if (out.state!=AP_ACTIVE || attacks!=1 || out.target!=npc) return false;
    SendMessage(w,WM_COMMAND,102,0);
    if (out.state || cancels!=1) return false;
    CheckDlgButton(w,106,BST_CHECKED);
    SendMessage(w,WM_COMMAND,102,0);
    for (int i=0;i<22;++i) update(w,100);
    if (out.reason!=AP_TIMEOUT || attacks || cancels) return false;
    CheckDlgButton(w,105,BST_UNCHECKED);
    CheckDlgButton(w,106,BST_UNCHECKED);
    onKey(w,VK_F12,0,false);
    for (int i=0;i<10;++i) update(w,100);
    if (out.state!=AP_ACTIVE) return false;
    SendMessage(w,WM_COMMAND,104,0);
    return out.reason==AP_TAKEOVER && !out.state && !cancels;
}
}
int WINAPI WinMain(HINSTANCE instance,HINSTANCE,LPSTR,int show) {
    // 安装目录可能含中文，避免旧版 CRT 按本地代码页解析参数。
    int argc=0;
    auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
    bool test=args && argc==2 && !wcscmp(args[1],L"--test");
    if (args) LocalFree(args);
    if (test) std::fprintf(stderr,"Creating hidden dialog\n");
    policy=AP_Open138(); if (!policy) return 1;
    HWND w=CreateDialog(instance,MAKEINTRESOURCE(101),nullptr,proc);
    if (!w) { AP_Close138(policy); return 2; }
    int result=0;
    if (test) {
        std::fprintf(stderr,"Running dialog checks\n");
        result=smoke(w)?0:3;
        DestroyWindow(w);
        std::fprintf(stderr,"Dialog checks completed: %d\n",result);
    }
    else {
        if (!SetTimer(w,1,50,nullptr)) { DestroyWindow(w); AP_Close138(policy); return 4; }
        ShowWindow(w,show);
        MSG msg;
        while (GetMessage(&msg,nullptr,0,0)>0) {
            if (msg.message==WM_KEYDOWN && onKey(w,msg.wParam,msg.lParam,GetKeyState(VK_CONTROL)<0)) continue;
            if (!IsDialogMessage(w,&msg)) { TranslateMessage(&msg); DispatchMessage(&msg); }
        }
    }
    AP_Close138(policy);
    return result;
}
