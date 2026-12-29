// AutoPolicyBridge —— 138 客户端进程内的宿主桥接层
//
// 目标：把 152 的 F12 自动挂机（AutoPolicy138.dll 里的 Lua 策略）接入 138 elementclient.exe。
// 本文件只做三件事：装钩子、读 138 客户端状态、把策略决策翻译成 138 原生动作。
//
// 关键事实（全部来自 138v29 反编译 elementclient.exe.c，地址为固定 VA，无 ASLR）：
//   - CECGameRun::Tick 只有一个调用点：0x4381DF 的 `call sub_43D660`，调用前 `mov ecx,[ebp+0x1c]`
//     装 this、`push [ebp+0x4a0]` 装增量毫秒。重定向这个 call 即可每帧驱动策略。
//   - 场景对象 scene = *(*(*(int*)0xB30D34 + 28) + 52)。
//   - 当前已选目标 id = *(int*)(scene + 2956)；宿主角色 id = *(int*)(scene + 1140)。
//   - 选目标 sub_473D20(scene,id)，(scene,0) 取消；选下一目标 sub_473880(scene)。
//   - 普攻 sub_45AF70(scene, 0,0,0,-1)。
//
// 这些偏移/签名由反编译语义推断，未经游戏内验证；实机验证步骤见 patch方案.md。
// 本版为“定点普攻”里程碑：只对玩家当前选中的怪物发起一次普攻并跟踪其开始/结束，
// 不做自动搜怪、巡逻、拾取、技能和原生 AUI。全部防御性检查，读不到状态时安全跳过。
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdarg>
#include <cmath>
#include <cstdlib>
#include "client138.h"

#define AP_VERSION L"1.0.0"

namespace {

// ---- 固定 VA（138 基址 0x400000，无 ASLR）------------------------------------------
constexpr uintptr_t GAME_GLOBAL = 0xB30D34;   // dword_B30D34（游戏对象指针）
constexpr uintptr_t FN_TICK     = 0x43D660;   // sub_43D660  CECGameRun::Tick（原始）
constexpr uintptr_t FN_SELECT   = 0x473D20;   // sub_473D20  (scene,id) 选中 / (scene,0) 取消
constexpr uintptr_t FN_FINDNEXT = 0x473880;   // sub_473880  (scene) 选下一目标（返回目标）
constexpr uintptr_t FN_ATTACK   = 0x45AF70;   // sub_45AF70  (scene,0,0,0,-1) 普攻
constexpr uintptr_t FN_FINDDROP = 0x6165B0;   // sub_6165B0  (npcMgr,10.0,1) 最近掉落对象
constexpr uintptr_t FN_PICKUPCmd= 0x45B110;   // sub_45B110  (scene) 拾取命令（含忙碌检查）
constexpr uintptr_t FN_SKILL    = 0x469D40;   // sub_469D40  (scene, skillId, 0.0f, 0, -1) 单技能
constexpr uintptr_t FN_SELECT_ID= 0x6635C0;   // sub_6635C0  (id) 按系统ID选怪（cdecl）
constexpr uintptr_t FN_PICK_ID  = 0x663640;   // sub_663640  (序号, 物品ID) 按ID捡物（cdecl）
constexpr uintptr_t FN_POTION   = 0x663680;   // sub_663680  (0, 格子, 物品ID, 1) 吃药（cdecl）
constexpr uintptr_t CALL_SITE   = 0x4381DF;   // `call sub_43D660` 指令地址
constexpr uintptr_t CALL_NEXT   = 0x4381E4;   // 该 call 的下一条指令（重定向目标）

// ---- 状态 -------------------------------------------------------------------------
struct Bridge {
    HMODULE policyDll = nullptr;
    AP_Client *client = nullptr;
    bool hooked = false, cfgLoaded = false;
    int lastErr = 0;   // 上一帧错误码（用于错误日志去重）
    // 原生状态（跨帧）
    int prevSelected = 0;
    bool pendingStart = false;
    // 策略最近一次输出（用于给反馈打运行号/目标号）
    AP_Output last = {};
    // 自动搜怪（auto_select=1）：F12 开关一个“找怪→选中→普攻”循环
    bool autoLoop = false;
    int autoTarget = 0;            // sub_473880 给出的候选（等待服务端确认选中）
    unsigned lastFindMs = 0, lastToggleMs = 0;
    // 拾取（autopick: 0 不捡 / 1 全捡 / 2 只捡金币）
    unsigned autopick = 0;
    unsigned pickScanMs = 0, pickSentMs = 0, pickSince = 0;
    int pickId = 0, pickSkipId = 0;
    int mobHist[2] = {};
    unsigned work11Since = 0, lastNoMobMs = 0;            // 上次/上上次选过的怪物（系统ID，过滤时跳过）
    wchar_t cfgPath[MAX_PATH] = {}; // 当前配置文件路径（按角色名）
    wchar_t curName[64] = {};       // 当前角色名
    // 配置
    unsigned radius = 30, limitMs = 600000, autoSelect = 0;
    int skillId = -1;              // <=0 普攻（-1 同 152 配置）；>0 技能 id
    // 设置窗口（Ctrl+F12）：角色已学技能列表
    int skillOpts[64] = {};
    int skillOptCount = 0;
    // 技能页（对应 138辅助 技能 tab）
    int  slotId[5] = {}, slotOn[5] = {};      // 技能1..5
    int  firstId = 0; bool firstOn = false;    // 首攻技
    int  nearId = 0;  bool nearOn = false;     // 怪近身
    int  zyId = 0;    bool zyOn = false; int zyNeed = 100;  // 真元≥N
    int  buffId[5] = {}, buffOn[5] = {};       // 状态1..5
    int  buffInterval = 60000;
    unsigned lastBuffMs = 0;
    unsigned lastLoopCastMs = 0;
    bool loopFail = false;
    // 设置页
    int hpPct = 0, mpPct = 0, jiuPct = 0;
    unsigned lastPotionMs = 0;
    bool autoAttack = true;
    // 过滤页
    bool pickWhiteOn = false, pickBlackOn = false;
    bool mobWhiteOn = false, mobBlackOn = false;
    wchar_t mobWhite[512] = {}, mobBlack[512] = {};
    wchar_t pickWhite[512] = {}, pickBlack[512] = {};
    bool hasPendingSettings = false;
    wchar_t logPath[MAX_PATH] = {};
} g;

// ---- 日志 -------------------------------------------------------------------------
void logLine(const char *msg) {
    if (!g.logPath[0]) return;
    SYSTEMTIME st; GetLocalTime(&st);
    FILE *f = nullptr;
    if (_wfopen_s(&f, g.logPath, L"a") == 0 && f) {
        fprintf(f, "[%02u:%02u:%02u.%03u] %s\n", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, msg);
        fclose(f);
    }
}
void logFmt(const char *fmt, ...) {
    (void)fmt;
    return;   // 运行日志已注释：需要排查时删掉本行即可恢复
    char buf[256];
    va_list ap; va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    logLine(buf);
}

// ---- 原生函数（__thiscall）-------------------------------------------------------
typedef int  (__thiscall *SelectFn)(void *, int);
typedef int  (__thiscall *FindNextFn)(void *);
typedef char (__thiscall *AttackFn)(void *, char, char, int, int);
typedef char (__thiscall *TickFn)(void *, unsigned);
typedef void *( __thiscall *FindDropFn)(void *, float, char);
typedef char (__thiscall *PickupCmdFn)(void *);
typedef char (__thiscall *SkillFn)(void *, int, float, int, int);
typedef void (__cdecl *PotionFn)(int, int, int, int);
typedef void (__cdecl *SelectIdFn)(int);
typedef void (__cdecl *PickIdFn)(int, int);

// 读全局 → 场景对象。任何一环为空都返回 nullptr。
void *readScene() {
    uintptr_t g0 = *(uintptr_t *)GAME_GLOBAL;
    if (!g0) return nullptr;
    uintptr_t obj7 = *(uintptr_t *)(g0 + 28);
    if (!obj7) return nullptr;
    return (void *)*(uintptr_t *)(obj7 + 52);
}
int readSelected(void *scene) { return scene ? *(int *)((uintptr_t)scene + 2956) : 0; }
int readRole(void *scene)     { return scene ? *(int *)((uintptr_t)scene + 1140) : 0; }

// 找 10 单位内最近的掉落（sub_6165B0），按 autopick 过滤后返回 id/tid。
bool findDrop(int *idOut, int *tidOut) {
    uintptr_t g0 = *(uintptr_t *)GAME_GLOBAL;
    if (!g0) return false;
    uintptr_t obj7 = *(uintptr_t *)(g0 + 28);
    if (!obj7) return false;
    uintptr_t p = *(uintptr_t *)(obj7 + 28);
    if (!p) return false;
    void *mgr = *(void **)(p + 40);
    if (!mgr) return false;
    void *drop = ((FindDropFn)FN_FINDDROP)(mgr, 10.0f, 1);
    if (!drop) return false;
    int id  = *(int *)((uintptr_t)drop + 272);
    int tid = *(int *)((uintptr_t)drop + 276);
    if (!id) return false;
    if (g.autopick == 2 && tid != 3044) return false;   // 只捡金币
    *idOut = id; *tidOut = tid;
    return true;
}

// 当前进行中的工作类型（scene+3432 → +20 → +4，索引到 off_ACB950）：11 = WORK_PICKUP，10 = WORK_SIT。
int readWorkType(void *scene) {
    uintptr_t act = *(uintptr_t *)((uintptr_t)scene + 3432);
    if (!act) return 0;
    uintptr_t w = *(uintptr_t *)(act + 20);
    if (!w) return 0;
    return *(int *)(w + 4);
}

// 日志：角色已学技能 id 列表（scene+3472 数组、+3476 数量，每项 +8 为技能 id）。
int readSkills(void *scene, int *out, int max) {
    uintptr_t arr = *(uintptr_t *)((uintptr_t)scene + 3472);
    int n = *(int *)((uintptr_t)scene + 3476);
    if (!arr || n <= 0) return 0;
    int k = 0;
    for (int i = 0; i < n && k < max; ++i) {
        uintptr_t e = *(uintptr_t *)(arr + 4 * i);
        if (!e) continue;
        out[k++] = *(int *)(e + 8);
    }
    return k;
}
void logSkills(void *scene) {
    int ids[64];
    int k = readSkills(scene, ids, 64);
    if (k <= 0) { logFmt("skills: none"); return; }
    char buf[600]; int len = 0;
    for (int i = 0; i < k && len < (int)sizeof(buf) - 16; ++i)
        len += snprintf(buf + len, sizeof(buf) - len, " %d", ids[i]);
    logFmt("skills(%d):%s", k, buf);
}

// ---- 人物状态（138辅助 的偏移，见 138辅助功能分析.md）----
int readHp1(void *scene)  { return scene ? *(int *)((uintptr_t)scene + 1160) : 0; }
int readHp2(void *scene)  { return scene ? *(int *)((uintptr_t)scene + 1220) : 0; }
int readMp1(void *scene)  { return scene ? *(int *)((uintptr_t)scene + 1164) : 0; }
int readMp2(void *scene)  { return scene ? *(int *)((uintptr_t)scene + 1224) : 0; }
int readCasting(void *scene) { return scene ? *(int *)((uintptr_t)scene + 1864) : 0; }
int readZhenyuan(void *scene) { return scene ? *(int *)((uintptr_t)scene + 1180) : 0; }

// 选中的目标在怪物列表里的距离（float）；找不到返回 0。
bool rpm(uintptr_t addr, void *buf, size_t n);
uintptr_t rdPtr(uintptr_t addr);
int rdInt(uintptr_t addr);
float rdFloat(uintptr_t addr);
int skillIcon(int id);
bool hasIcon(void *scene, int icon);

float targetDistance(void *scene) {
    int sel = readSelected(scene);
    if (!sel || !scene) return 0;
    uintptr_t g0 = rdPtr(GAME_GLOBAL);
    if (!g0) return 0;
    uintptr_t p1 = rdPtr(g0 + 28);
    if (!p1) return 0;
    uintptr_t a = rdPtr(p1 + 28);
    if (!a) return 0;
    uintptr_t b = rdPtr(a + 36);
    if (!b) return 0;
    uintptr_t arr = rdPtr(b + 88);
    if (!arr) return 0;
    for (int i = 0; i < 769; ++i) {
        uintptr_t o = rdPtr(arr + 4 * i);
        if (!o) continue;
        if (rdInt(o + 288) == sel) return rdFloat(o + 636);
    }
    return 0;
}

// 已学技能数组里按 id 找技能对象。
void *findSkillObj(void *scene, int id) {
    if (!scene) return nullptr;
    uintptr_t arr = *(uintptr_t *)((uintptr_t)scene + 3472);
    int n = *(int *)((uintptr_t)scene + 3476);
    if (!arr || n <= 0) return nullptr;
    for (int i = 0; i < n; ++i) {
        uintptr_t e = *(uintptr_t *)(arr + 4 * i);
        if (e && *(int *)(e + 8) == id) return (void *)e;
    }
    return nullptr;
}
// 技能冷却（毫秒）；找不到返回 -1。
int skillCooldown(void *scene, int id) {
    void *e = findSkillObj(scene, id);
    return e ? *(int *)((uintptr_t)e + 20) : -1;
}

// 背包里找一瓶药（type==9 且 id 在范围）：kind 0=红 1=蓝 2=九阳。返回格子号，id 写回 idOut。
bool findPotion(void *scene, int kind, int *slotOut, int *idOut) {
    uintptr_t bp = *(uintptr_t *)((uintptr_t)scene + 3296);
    if (!bp) return false;
    uintptr_t arr = *(uintptr_t *)(bp + 16);
    int n = *(int *)(bp + 24);
    if (!arr || n <= 0) return false;
    if (n > 200) n = 200;
    for (int i = 0; i < n; ++i) {
        uintptr_t e = *(uintptr_t *)(arr + 4 * i);
        if (!e) continue;
        if (*(int *)(e + 4) != 9) continue;
        int id = *(int *)(e + 8);
        bool ok = false;
        if (kind == 0) ok = (id > 2045 && id <= 8621) || (id >= 20090 && id <= 20100);
        else if (kind == 1) ok = (id > 8637 && id < 10000) || (id >= 20101 && id < 20340);
        else ok = (id >= 8622 && id < 8637) || (id >= 20341 && id < 20400);
        if (ok) { *slotOut = i; *idOut = id; return true; }
    }
    return false;
}

// 喝药：HP/MP 低于阈值且冷却为 0 → 背包找药 → 吃药 CALL。
void potionTick(void *scene) {
    if (!scene || (g.hpPct <= 0 && g.mpPct <= 0 && g.jiuPct <= 0)) return;
    unsigned now = GetTickCount();
    if (now - g.lastPotionMs < 500) return;
    int hp = readHp1(scene), hp2 = readHp2(scene), mp = readMp1(scene), mp2 = readMp2(scene);
    if (hp <= 0 || hp2 <= 0 || mp < 0 || mp2 <= 0) return;   // 死亡/换线/未就绪
    if (g.jiuPct > 0 && hp * 100 < hp2 * g.jiuPct && *(int *)((uintptr_t)scene + 2592) == 0) {
        int slot = 0, id = 0;
        if (findPotion(scene, 2, &slot, &id)) {
            g.lastPotionMs = now;
            ((PotionFn)FN_POTION)(0, slot, id, 1);
            logFmt("potion: jiu id=%d slot=%d hp=%d/%d", id, slot, hp, hp2);
        }
    }
    if (g.hpPct > 0 && hp * 100 < hp2 * g.hpPct && *(int *)((uintptr_t)scene + 2656) == 0) {
        int slot = 0, id = 0;
        if (findPotion(scene, 0, &slot, &id)) {
            g.lastPotionMs = now;
            ((PotionFn)FN_POTION)(0, slot, id, 1);
            logFmt("potion: hp id=%d slot=%d hp=%d/%d", id, slot, hp, hp2);
        }
    }
    if (g.mpPct > 0 && mp * 100 < mp2 * g.mpPct && *(int *)((uintptr_t)scene + 2664) == 0) {
        int slot = 0, id = 0;
        if (findPotion(scene, 1, &slot, &id)) {
            g.lastPotionMs = now;
            ((PotionFn)FN_POTION)(0, slot, id, 1);
            logFmt("potion: mp id=%d slot=%d mp=%d/%d", id, slot, mp, mp2);
        }
    }
}

// 技能循环：战斗中且不在施法时，按优先级（已学技能顺序）放第一个冷却好的技能。
void skillLoopTick(void *scene, unsigned state) {
    if (state != 5 || !scene) return;
    if (readHp1(scene) <= 0) return;                     // 死亡：不放技能
    unsigned now = GetTickCount();
    if (now - g.lastLoopCastMs < (g.loopFail ? 1000u : 300u) || readCasting(scene) != 0) return;
    // 候选：真元技能（真元够）→ 怪近身（距离<5.5）→ 技能1..5
    int cand[8]; int n = 0;
    if (g.zyOn && g.zyId > 0 && readZhenyuan(scene) >= g.zyNeed) cand[n++] = g.zyId;
    if (g.nearOn && g.nearId > 0 && targetDistance(scene) < 5.5f) cand[n++] = g.nearId;
    for (int i = 0; i < 5; ++i) if (g.slotOn[i] && g.slotId[i] > 0) cand[n++] = g.slotId[i];
    // 按优先级依次尝试：冷却好就放；条件不足（施放失败）→ 试下一个
    for (int i = 0; i < n; ++i) {
        int id = cand[i];
        if (skillCooldown(scene, id) != 0) continue;
        char ok = ((SkillFn)FN_SKILL)(scene, id, 0.0f, 0, -1);
        logFmt("loop: skill id=%d ok=%d", id, (int)ok);
        if (ok) { g.lastLoopCastMs = now; g.loopFail = false; return; }
    }
    g.lastLoopCastMs = now;
    g.loopFail = true;
}

// Buff 技能：每隔 buffInterval 毫秒把启用的状态技能依次放一遍。
void buffTick(void *scene) {
    if (g.buffInterval < 1000) return;
    if (!scene || readHp1(scene) <= 0) return;
    unsigned now = GetTickCount();
    if (now - g.lastBuffMs < (unsigned)g.buffInterval) return;
    if (readCasting(scene) != 0) return;
    g.lastBuffMs = now;
    for (int i = 0; i < 5; ++i) {
        if (!g.buffOn[i] || g.buffId[i] <= 0) continue;
        int ic = skillIcon(g.buffId[i]);
        if (ic > 0 && hasIcon(scene, ic)) continue;      // 图标还在：不用补
        char ok = ((SkillFn)FN_SKILL)(scene, g.buffId[i], 0.0f, 0, -1);
        logFmt("buff: skill id=%d icon=%d ok=%d", g.buffId[i], ic, (int)ok);
    }
}

// ---- 设置窗口（Ctrl+F12）：列出角色已学技能，选一个写回 ini --------------------------
struct SkillName { int id; const char *name; };
static const SkillName SKILL_NAMES[] = {
#include "skillnames.inc"
};
const char *skillName(int id) {
    for (const SkillName &s : SKILL_NAMES) if (s.id == id) return s.name;
    return "";
}

constexpr int IDC_OK = 102, IDC_CANCEL = 103;
constexpr int IDC_TAB0 = 200, IDC_TAB1 = 201, IDC_TAB2 = 202;
// 设置 tab
constexpr int IDC_HP_CHK = 108, IDC_HP_EDIT = 109, IDC_MP_CHK = 110, IDC_MP_EDIT = 111;
constexpr int IDC_JIU_CHK = 112, IDC_JIU_EDIT = 113, IDC_RADIUS_EDIT = 114;
constexpr int IDC_AUTO_SEL = 116, IDC_AUTO_PICK = 118, IDC_AUTO_BUFF = 119;
constexpr int IDC_PICK_OFF = 120, IDC_PICK_MONEY = 121, IDC_PICK_ALL = 122;
// 技能 tab
constexpr int IDC_SLOT_CHK = 300, IDC_SLOT_COMBO = 310;
constexpr int IDC_FIRST_CHK = 320, IDC_FIRST_COMBO = 321;
constexpr int IDC_NEAR_CHK = 322, IDC_NEAR_COMBO = 323;
constexpr int IDC_ZY_CHK = 324, IDC_ZY_EDIT = 325, IDC_ZY_COMBO = 326;
constexpr int IDC_BUFF_CHK = 330, IDC_BUFF_COMBO = 340, IDC_BUFF_INT = 345;
// 过滤 tab
constexpr int IDC_PICK_W_CHK = 400, IDC_PICK_W_EDIT = 401;
constexpr int IDC_PICK_B_CHK = 402, IDC_PICK_B_EDIT = 403;
constexpr int IDC_MOB_W_CHK = 404, IDC_MOB_W_EDIT = 405;
constexpr int IDC_MOB_B_CHK = 406, IDC_MOB_B_EDIT = 407;
constexpr int IDC_REFRESH_ITEM = 410, IDC_REFRESH_MOB = 411;
constexpr int IDC_ITEM_LIST = 412, IDC_MOB_LIST = 413;
LONG gSettingsOpen = 0;
int gSettingsPanel = 0;
HFONT gUiFont = nullptr;
const wchar_t *kTabNames[2] = { L"设置", L"技能" };
HWND gPanelCtl[2][80]; int gPanelN[2] = { 0, 0 };

void saveConfig();

void skillComboText(int id, wchar_t *out, int cap) {
    const char *nm = skillName(id);
    wchar_t wn[64]; wn[0] = 0;
    if (nm[0]) MultiByteToWideChar(CP_UTF8, 0, nm, -1, wn, 64);
    if (wn[0]) swprintf(out, cap, L"%ls（%d）", wn, id);
    else swprintf(out, cap, L"技能 %d", id);
}
void fillSkillCombo(HWND combo) {
    SendMessageW(combo, CB_ADDSTRING, 0, (LPARAM)L"（无）");
    for (int i = 0; i < g.skillOptCount; ++i) {
        wchar_t item[128];
        skillComboText(g.skillOpts[i], item, 128);
        SendMessageW(combo, CB_ADDSTRING, 0, (LPARAM)item);
    }
}
void selectComboBySkill(HWND combo, int id) {
    int sel = 0;
    if (id > 0) for (int i = 0; i < g.skillOptCount; ++i) if (g.skillOpts[i] == id) { sel = i + 1; break; }
    SendMessageW(combo, CB_SETCURSEL, sel, 0);
}
int comboSkill(HWND combo) {
    int sel = (int)SendMessageW(combo, CB_GETCURSEL, 0, 0);
    if (sel > 0 && sel - 1 < g.skillOptCount) return g.skillOpts[sel - 1];
    return 0;
}

void settingsPanel(HWND hwnd, int panel) {
    for (int p = 0; p < 2; ++p)
        for (int i = 0; i < gPanelN[p]; ++i)
            ShowWindow(gPanelCtl[p][i], p == panel ? SW_SHOW : SW_HIDE);
    for (int k = 0; k < 2; ++k) {
        wchar_t t[32];
        if (k == panel) swprintf(t, 32, L"● %ls", kTabNames[k]);
        else swprintf(t, 32, L"%ls", kTabNames[k]);
        SetWindowTextW(GetDlgItem(hwnd, IDC_TAB0 + k), t);
    }
    gSettingsPanel = panel;
}

// ---- 安全读：用 ReadProcessMemory（本进程也一样），坏地址只失败不崩 --------------------
bool rpm(uintptr_t addr, void *buf, size_t n) {
    if (!addr) return false;
    SIZE_T got = 0;
    return ReadProcessMemory(GetCurrentProcess(), (const void *)addr, buf, n, &got) && got == n;
}
int rdInt(uintptr_t addr) { int v = 0; rpm(addr, &v, 4); return v; }
uintptr_t rdPtr(uintptr_t addr) { uintptr_t v = 0; rpm(addr, &v, 4); return v; }
float rdFloat(uintptr_t addr) { float v = 0; rpm(addr, &v, 4); return v; }

// 读一个 Unicode 名称（安全读；最多 cap-1 个字符）。
void readWName(uintptr_t p, wchar_t *out, int cap) {
    out[0] = 0;
    if (!p || cap <= 1) return;
    wchar_t tmp[64];
    memset(tmp, 0, sizeof(tmp));
    if (!rpm(p, tmp, sizeof(tmp))) {
        memset(tmp, 0, sizeof(tmp));
        if (!rpm(p, tmp, 8)) return;
    }
    int i = 0;
    for (; i < cap - 1 && i < 63 && tmp[i]; ++i) out[i] = tmp[i];
    out[i] = 0;
}

// 读地面物品列表 → "名称\t物品ID\t序号"
int listGroundItems(wchar_t items[][128], int max) {
    int n = 0;
    uintptr_t g0 = rdPtr(GAME_GLOBAL);
    if (!g0) return 0;
    uintptr_t p1 = rdPtr(g0 + 28);
    if (!p1) return 0;
    uintptr_t a = rdPtr(p1 + 28);
    if (!a) return 0;
    uintptr_t b = rdPtr(a + 40);
    if (!b) return 0;
    uintptr_t arr = rdPtr(b + 28);
    if (!arr) return 0;
    for (int i = 0; i < 769 && n < max; ++i) {
        uintptr_t slot = rdPtr(arr + 4 * i);
        if (!slot) continue;
        uintptr_t o = rdPtr(slot + 4);
        if (!o) continue;
        int seq = rdInt(o + 272);
        int id = rdInt(o + 276);
        wchar_t name[64];
        readWName(rdPtr(o + 360), name, 64);
        if (!name[0] && !id) continue;
        swprintf(items[n], 128, L"%ls\t%d\t%d", name, id, seq);
        ++n;
    }
    return n;
}

// 读周围怪物列表 → "名称\t怪物ID\t距离"
int listMonsters(wchar_t items[][128], int max) {
    int n = 0;
    uintptr_t g0 = rdPtr(GAME_GLOBAL);
    if (!g0) return 0;
    uintptr_t p1 = rdPtr(g0 + 28);
    if (!p1) return 0;
    uintptr_t a = rdPtr(p1 + 28);
    if (!a) return 0;
    uintptr_t b = rdPtr(a + 36);
    if (!b) return 0;
    uintptr_t arr = rdPtr(b + 88);
    if (!arr) return 0;
    for (int i = 0; i < 769 && n < max; ++i) {
        uintptr_t o = rdPtr(arr + 4 * i);
        if (!o) continue;
        if (rdInt(o + 180) != 6) continue;           // 6 = 怪
        int id = rdInt(o + 292);
        float dist = rdFloat(o + 636);
        wchar_t name[64];
        readWName(rdPtr(o + 596), name, 64);
        if (!name[0]) continue;
        swprintf(items[n], 128, L"%ls\t%d\t%.0f", name, id, dist);
        ++n;
    }
    return n;
}

// ---- 状态图标（138辅助 的 初始化状态技能 表：技能ID → 图标ID）-------------------
struct SkillIcon { int skill; int icon; };
static const SkillIcon SKILL_ICONS[] = {
    {77, 65},
    {82, 28},
    {83, 66},
    {89, 29},
    {91, 38},
    {96, 6},
    {111, 67},
    {120, 64},
    {121, 31},
    {122, 26},
    {124, 68},
    {155, 40},
    {177, 62},
    {178, 61},
    {180, 7},
    {181, 11},
    {191, 31},
    {192, 26},
    {193, 68},
    {194, 64},
    {244, 70},
    {254, 34},
    {306, 4},
    {422, 65},
    {423, 65},
    {426, 61},
    {427, 61},
    {428, 62},
    {429, 62},
    {442, 6},
    {443, 6},
    {458, 7},
    {459, 7},
    {474, 11},
    {475, 11},
    {512, 28},
    {513, 28},
    {514, 67},
    {515, 67},
    {516, 66},
    {517, 66},
    {532, 40},
    {533, 40},
    {564, 64},
    {565, 64},
    {566, 31},
    {567, 31},
    {568, 26},
    {569, 26},
    {570, 68},
    {571, 68},
    {612, 70},
    {613, 70},
    {628, 34},
    {629, 34},
    {648, 4},
    {649, 4},
};
int skillIcon(int id) {
    for (const SkillIcon &s : SKILL_ICONS) if (s.skill == id) return s.icon;
    return 0;
}
// 图标列表：scene+880 数组指针、scene+892 数量，每项 4 字节（取低字节）。
bool hasIcon(void *scene, int icon) {
    if (!scene || icon <= 0) return false;
    uintptr_t arr = rdPtr((uintptr_t)scene + 880);
    int n = rdInt((uintptr_t)scene + 892);
    if (!arr || n <= 0) return false;
    if (n > 1000) n = 1000;
    for (int i = 0; i < n; ++i) {
        if ((rdInt(arr + 4 * i) & 0xFF) == icon) return true;
    }
    return false;
}

// ---- 名单过滤 ---------------------------------------------------------------
// 名单用空格/逗号分隔关键词；名称里包含任一关键词即命中。
bool listMatch(const wchar_t *list, const wchar_t *name) {
    if (!list[0] || !name[0]) return false;
    const wchar_t *p = list;
    while (*p) {
        while (*p == L' ' || *p == L',' || *p == L';' || *p == L'、') ++p;
        const wchar_t *s = p;
        while (*p && *p != L' ' && *p != L',' && *p != L';' && *p != L'、') ++p;
        size_t len = (size_t)(p - s);
        if (len > 0 && len < 64) {
            wchar_t tok[64];
            wcsncpy(tok, s, len); tok[len] = 0;
            if (wcsstr(name, tok)) return true;
        }
    }
    return false;
}
bool mobFilterOn()  { return false; }   // 过滤页签已移除
bool pickFilterOn() { return false; }

// 按名字过滤找怪：遍历周围怪物，返回最近的符合条件的系统ID(+288)；0 = 无。
// 同名怪有不同系统ID；上次/上上次选过的跳过（避免重复选已死的）。
int findFilteredMonster(void *scene) {
    (void)scene;
    uintptr_t g0 = rdPtr(GAME_GLOBAL);
    if (!g0) return 0;
    uintptr_t p1 = rdPtr(g0 + 28);
    if (!p1) return 0;
    uintptr_t a = rdPtr(p1 + 28);
    if (!a) return 0;
    uintptr_t b = rdPtr(a + 36);
    if (!b) return 0;
    uintptr_t arr = rdPtr(b + 88);
    if (!arr) return 0;
    int best = 0; float bestD = 1e9f;
    for (int i = 0; i < 769; ++i) {
        uintptr_t o = rdPtr(arr + 4 * i);
        if (!o) continue;
        if (rdInt(o + 180) != 6) continue;            // 6 = 怪
        float d = rdFloat(o + 636);
        if (d >= bestD) continue;
        int id = rdInt(o + 288);
        if (!id || id == g.mobHist[0] || id == g.mobHist[1]) continue;
        wchar_t name[64];
        readWName(rdPtr(o + 596), name, 64);
        if (!name[0]) continue;
        if (g.mobWhiteOn && g.mobWhite[0] && !listMatch(g.mobWhite, name)) continue;
        if (g.mobBlackOn && g.mobBlack[0] && listMatch(g.mobBlack, name)) continue;
        bestD = d; best = id;
    }
    return best;
}

// 按名字过滤找最近的掉落（距离 < 10）：返回 true 并写出 序号(+272) 与 物品ID(+276)。
bool findFilteredDrop(void *scene, int *seqOut, int *idOut) {
    uintptr_t g0 = rdPtr(GAME_GLOBAL);
    if (!g0) return false;
    uintptr_t p1 = rdPtr(g0 + 28);
    if (!p1) return false;
    uintptr_t a = rdPtr(p1 + 28);
    if (!a) return false;
    uintptr_t b = rdPtr(a + 40);
    if (!b) return false;
    uintptr_t arr = rdPtr(b + 28);
    if (!arr) return false;
    float px = rdFloat((uintptr_t)scene + 60);
    float py = rdFloat((uintptr_t)scene + 68);
    float pz = rdFloat((uintptr_t)scene + 64);
    float bestD = 1e9f; int bestSeq = 0, bestId = 0;
    for (int i = 0; i < 769; ++i) {
        uintptr_t slot = rdPtr(arr + 4 * i);
        if (!slot) continue;
        uintptr_t o = rdPtr(slot + 4);
        if (!o) continue;
        wchar_t name[64];
        readWName(rdPtr(o + 360), name, 64);
        if (!name[0]) continue;
        if (g.pickWhiteOn && g.pickWhite[0] && !listMatch(g.pickWhite, name)) continue;
        if (g.pickBlackOn && g.pickBlack[0] && listMatch(g.pickBlack, name)) continue;
        float dx = rdFloat(o + 60) - px, dy = rdFloat(o + 68) - py, dz = rdFloat(o + 64) - pz;
        float d = sqrtf(dx * dx + dy * dy + dz * dz);
        if (d > 10.0f || d >= bestD) continue;
        int seq = rdInt(o + 272), id = rdInt(o + 276);
        if (!seq || !id) continue;
        bestD = d; bestSeq = seq; bestId = id;
    }
    if (!bestSeq) return false;
    *seqOut = bestSeq; *idOut = bestId;
    return true;
}

LRESULT CALLBACK settingsProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        HINSTANCE hi = GetModuleHandleW(nullptr);
        gPanelN[0] = gPanelN[1] = 0;
        gUiFont = CreateFontW(-14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
            L"Microsoft YaHei UI");
        auto mk = [&](const wchar_t *cls, const wchar_t *txt, DWORD style, DWORD exstyle,
                      int x, int y, int w, int h, int id, int panel) -> HWND {
            HWND hh = CreateWindowExW(exstyle, cls, txt, WS_CHILD | style, x, y, w, h, hwnd,
                                      (HMENU)(intptr_t)id, hi, nullptr);
            if (gUiFont) SendMessageW(hh, WM_SETFONT, (WPARAM)gUiFont, TRUE);
            if (panel >= 0 && panel < 3 && gPanelN[panel] < 80) gPanelCtl[panel][gPanelN[panel]++] = hh;
            return hh;
        };
        for (int k = 0; k < 2; ++k)
            mk(L"BUTTON", kTabNames[k], WS_VISIBLE | BS_PUSHBUTTON, 0, 12 + k * 90, 10, 84, 30, IDC_TAB0 + k, -1);

        // ---------- 设置 tab ----------
        mk(L"BUTTON", L"保护设置", WS_VISIBLE | BS_GROUPBOX, 0, 10, 46, 220, 160, 0, 0);
        HWND hc = mk(L"BUTTON", L"自动补红", WS_VISIBLE | BS_AUTOCHECKBOX, 0, 20, 70, 80, 24, IDC_HP_CHK, 0);
        if (g.hpPct > 0) SendMessageW(hc, BM_SETCHECK, BST_CHECKED, 0);
        wchar_t buf[32]; swprintf(buf, 32, L"%d", g.hpPct > 0 ? g.hpPct : 50);
        mk(L"EDIT", buf, WS_VISIBLE | ES_AUTOHSCROLL | ES_NUMBER, WS_EX_CLIENTEDGE, 104, 70, 50, 24, IDC_HP_EDIT, 0);
        mk(L"STATIC", L"%", WS_VISIBLE, 0, 158, 74, 16, 18, 0, 0);
        HWND jc = mk(L"BUTTON", L"九龙补红", WS_VISIBLE | BS_AUTOCHECKBOX, 0, 20, 100, 80, 24, IDC_JIU_CHK, 0);
        if (g.jiuPct > 0) SendMessageW(jc, BM_SETCHECK, BST_CHECKED, 0);
        swprintf(buf, 32, L"%d", g.jiuPct > 0 ? g.jiuPct : 40);
        mk(L"EDIT", buf, WS_VISIBLE | ES_AUTOHSCROLL | ES_NUMBER, WS_EX_CLIENTEDGE, 104, 100, 50, 24, IDC_JIU_EDIT, 0);
        mk(L"STATIC", L"%", WS_VISIBLE, 0, 158, 104, 16, 18, 0, 0);
        HWND mc = mk(L"BUTTON", L"自动补蓝", WS_VISIBLE | BS_AUTOCHECKBOX, 0, 20, 130, 80, 24, IDC_MP_CHK, 0);
        if (g.mpPct > 0) SendMessageW(mc, BM_SETCHECK, BST_CHECKED, 0);
        swprintf(buf, 32, L"%d", g.mpPct > 0 ? g.mpPct : 30);
        mk(L"EDIT", buf, WS_VISIBLE | ES_AUTOHSCROLL | ES_NUMBER, WS_EX_CLIENTEDGE, 104, 130, 50, 24, IDC_MP_EDIT, 0);
        mk(L"STATIC", L"%", WS_VISIBLE, 0, 158, 134, 16, 18, 0, 0);
        HWND sc = mk(L"BUTTON", L"技能补红（未实现）", WS_VISIBLE | BS_AUTOCHECKBOX | WS_DISABLED, 0, 20, 160, 160, 24, 0, 0);
        (void)sc;

        mk(L"BUTTON", L"回城条件设置（未实现）", WS_VISIBLE | BS_GROUPBOX, 0, 240, 46, 230, 160, 0, 0);
        mk(L"BUTTON", L"接受复活", WS_VISIBLE | BS_AUTOCHECKBOX | WS_DISABLED, 0, 250, 70, 100, 24, 0, 0);
        mk(L"BUTTON", L"死亡回城", WS_VISIBLE | BS_AUTOCHECKBOX | WS_DISABLED, 0, 360, 70, 100, 24, 0, 0);
        mk(L"BUTTON", L"没红回城", WS_VISIBLE | BS_AUTOCHECKBOX | WS_DISABLED, 0, 250, 96, 100, 24, 0, 0);
        mk(L"BUTTON", L"包满回城", WS_VISIBLE | BS_AUTOCHECKBOX | WS_DISABLED, 0, 360, 96, 100, 24, 0, 0);
        mk(L"BUTTON", L"没蓝回城", WS_VISIBLE | BS_AUTOCHECKBOX | WS_DISABLED, 0, 250, 122, 100, 24, 0, 0);
        mk(L"BUTTON", L"没箭回城", WS_VISIBLE | BS_AUTOCHECKBOX | WS_DISABLED, 0, 360, 122, 100, 24, 0, 0);
        mk(L"BUTTON", L"武器全换完回城", WS_VISIBLE | BS_AUTOCHECKBOX | WS_DISABLED, 0, 250, 148, 150, 24, 0, 0);

        mk(L"BUTTON", L"主要功能开关", WS_VISIBLE | BS_GROUPBOX, 0, 10, 214, 460, 130, 0, 0);
        HWND as = mk(L"BUTTON", L"自动选怪", WS_VISIBLE | BS_AUTOCHECKBOX, 0, 20, 238, 100, 24, IDC_AUTO_SEL, 0);
        if (g.autoSelect) SendMessageW(as, BM_SETCHECK, BST_CHECKED, 0);
        HWND ab = mk(L"BUTTON", L"自动状态", WS_VISIBLE | BS_AUTOCHECKBOX, 0, 130, 238, 100, 24, IDC_AUTO_BUFF, 0);
        mk(L"STATIC", L"拾取", WS_VISIBLE, 0, 240, 238, 40, 20, 0, 0);
        HWND p0 = mk(L"BUTTON", L"关闭", WS_VISIBLE | BS_AUTORADIOBUTTON | WS_GROUP, 0, 282, 238, 56, 24, IDC_PICK_OFF, 0);
        HWND p1 = mk(L"BUTTON", L"金币", WS_VISIBLE | BS_AUTORADIOBUTTON, 0, 342, 238, 56, 24, IDC_PICK_MONEY, 0);
        HWND p2 = mk(L"BUTTON", L"所有", WS_VISIBLE | BS_AUTORADIOBUTTON, 0, 402, 238, 56, 24, IDC_PICK_ALL, 0);
        if (g.autopick == 2) SendMessageW(p1, BM_SETCHECK, BST_CHECKED, 0);
        else if (g.autopick == 1) SendMessageW(p2, BM_SETCHECK, BST_CHECKED, 0);
        else SendMessageW(p0, BM_SETCHECK, BST_CHECKED, 0);
        for (int i = 0; i < 5; ++i) if (g.buffOn[i]) { SendMessageW(ab, BM_SETCHECK, BST_CHECKED, 0); break; }
        mk(L"STATIC", L"挂机半径", WS_VISIBLE, 0, 20, 272, 70, 20, 0, 0);
        swprintf(buf, 32, L"%u", g.radius);
        mk(L"EDIT", buf, WS_VISIBLE | ES_AUTOHSCROLL | ES_NUMBER, WS_EX_CLIENTEDGE, 92, 272, 50, 24, IDC_RADIUS_EDIT, 0);
        mk(L"STATIC", L"米", WS_VISIBLE, 0, 146, 276, 20, 18, 0, 0);
        mk(L"STATIC", L"F12 开/关自动挂机；Ctrl+F12 打开本设置", WS_VISIBLE, 0, 20, 306, 400, 20, 0, 0);

        // ---------- 技能 tab ----------
        mk(L"BUTTON", L"设置攻击技能（请先锁定角色）", WS_VISIBLE | BS_GROUPBOX, 0, 10, 46, 250, 320, 0, 1);
        mk(L"BUTTON", L"普通攻击", WS_VISIBLE | BS_AUTOCHECKBOX, 0, 20, 68, 100, 24, 0, 1);
        for (int i = 0; i < 5; ++i) {
            int y = 94 + i * 26;
            wchar_t lbl[16]; swprintf(lbl, 16, L"技能%d", i + 1);
            HWND c = mk(L"BUTTON", lbl, WS_VISIBLE | BS_AUTOCHECKBOX, 0, 20, y, 76, 24, IDC_SLOT_CHK + i, 1);
            if (g.slotOn[i]) SendMessageW(c, BM_SETCHECK, BST_CHECKED, 0);
            HWND cb = mk(L"COMBOBOX", L"", WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL, 0, 100, y - 2, 150, 200, IDC_SLOT_COMBO + i, 1);
            fillSkillCombo(cb); selectComboBySkill(cb, g.slotId[i]);
        }
        HWND fc = mk(L"BUTTON", L"首攻技", WS_VISIBLE | BS_AUTOCHECKBOX, 0, 20, 226, 76, 24, IDC_FIRST_CHK, 1);
        if (g.firstOn) SendMessageW(fc, BM_SETCHECK, BST_CHECKED, 0);
        HWND fcb = mk(L"COMBOBOX", L"", WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL, 0, 100, 224, 150, 200, IDC_FIRST_COMBO, 1);
        fillSkillCombo(fcb); selectComboBySkill(fcb, g.firstId);
        HWND nc = mk(L"BUTTON", L"怪近身", WS_VISIBLE | BS_AUTOCHECKBOX, 0, 20, 252, 76, 24, IDC_NEAR_CHK, 1);
        if (g.nearOn) SendMessageW(nc, BM_SETCHECK, BST_CHECKED, 0);
        HWND ncb = mk(L"COMBOBOX", L"", WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL, 0, 100, 250, 150, 200, IDC_NEAR_COMBO, 1);
        fillSkillCombo(ncb); selectComboBySkill(ncb, g.nearId);
        HWND zc = mk(L"BUTTON", L"真元≥", WS_VISIBLE | BS_AUTOCHECKBOX, 0, 20, 278, 60, 24, IDC_ZY_CHK, 1);
        if (g.zyOn) SendMessageW(zc, BM_SETCHECK, BST_CHECKED, 0);
        swprintf(buf, 32, L"%d", g.zyNeed);
        mk(L"EDIT", buf, WS_VISIBLE | ES_AUTOHSCROLL | ES_NUMBER, WS_EX_CLIENTEDGE, 80, 278, 50, 24, IDC_ZY_EDIT, 1);
        mk(L"STATIC", L"时使用", WS_VISIBLE, 0, 134, 282, 40, 18, 0, 1);
        HWND zcb = mk(L"COMBOBOX", L"", WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL, 0, 170, 276, 84, 200, IDC_ZY_COMBO, 1);
        fillSkillCombo(zcb); selectComboBySkill(zcb, g.zyId);

        mk(L"BUTTON", L"设置状态技能", WS_VISIBLE | BS_GROUPBOX, 0, 270, 46, 250, 220, 0, 1);
        for (int i = 0; i < 5; ++i) {
            int y = 68 + i * 26;
            wchar_t lbl[16]; swprintf(lbl, 16, L"状态%d", i + 1);
            HWND c = mk(L"BUTTON", lbl, WS_VISIBLE | BS_AUTOCHECKBOX, 0, 280, y, 76, 24, IDC_BUFF_CHK + i, 1);
            if (g.buffOn[i]) SendMessageW(c, BM_SETCHECK, BST_CHECKED, 0);
            HWND cb = mk(L"COMBOBOX", L"", WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL, 0, 360, y - 2, 150, 200, IDC_BUFF_COMBO + i, 1);
            fillSkillCombo(cb); selectComboBySkill(cb, g.buffId[i]);
        }
        mk(L"BUTTON", L"设置保护技能（未实现）", WS_VISIBLE | BS_GROUPBOX, 0, 270, 272, 250, 90, 0, 1);
        mk(L"BUTTON", L"毛毛自动解毒", WS_VISIBLE | BS_AUTOCHECKBOX | WS_DISABLED, 0, 280, 294, 150, 24, 0, 1);
        mk(L"BUTTON", L"红< 70 %", WS_VISIBLE | BS_AUTOCHECKBOX | WS_DISABLED, 0, 280, 320, 110, 24, 0, 1);
        mk(L"BUTTON", L"红< 40 %", WS_VISIBLE | BS_AUTOCHECKBOX | WS_DISABLED, 0, 400, 320, 110, 24, 0, 1);

        mk(L"BUTTON", L"确定", WS_VISIBLE | BS_DEFPUSHBUTTON, 0, 450, 434, 76, 28, IDC_OK, -1);
        mk(L"BUTTON", L"取消", WS_VISIBLE, 0, 536, 434, 76, 28, IDC_CANCEL, -1);
        settingsPanel(hwnd, 0);
        break;
    }
    case WM_COMMAND: {
        int id = LOWORD(wp);
        int code = HIWORD(wp);
        if (id >= IDC_TAB0 && id <= IDC_TAB1) {
            settingsPanel(hwnd, id - IDC_TAB0);
        } else if (id == IDC_OK) {
            for (int i = 0; i < 5; ++i) {
                g.slotOn[i] = IsDlgButtonChecked(hwnd, IDC_SLOT_CHK + i) != 0;
                g.slotId[i] = comboSkill(GetDlgItem(hwnd, IDC_SLOT_COMBO + i));
                g.buffOn[i] = IsDlgButtonChecked(hwnd, IDC_BUFF_CHK + i) != 0;
                g.buffId[i] = comboSkill(GetDlgItem(hwnd, IDC_BUFF_COMBO + i));
            }
            g.firstOn = IsDlgButtonChecked(hwnd, IDC_FIRST_CHK) != 0;
            g.firstId = comboSkill(GetDlgItem(hwnd, IDC_FIRST_COMBO));
            g.nearOn = IsDlgButtonChecked(hwnd, IDC_NEAR_CHK) != 0;
            g.nearId = comboSkill(GetDlgItem(hwnd, IDC_NEAR_COMBO));
            g.zyOn = IsDlgButtonChecked(hwnd, IDC_ZY_CHK) != 0;
            g.zyNeed = (int)GetDlgItemInt(hwnd, IDC_ZY_EDIT, nullptr, FALSE);
            g.zyId = comboSkill(GetDlgItem(hwnd, IDC_ZY_COMBO));
            g.hpPct = IsDlgButtonChecked(hwnd, IDC_HP_CHK) ? (int)GetDlgItemInt(hwnd, IDC_HP_EDIT, nullptr, FALSE) : 0;
            g.jiuPct = IsDlgButtonChecked(hwnd, IDC_JIU_CHK) ? (int)GetDlgItemInt(hwnd, IDC_JIU_EDIT, nullptr, FALSE) : 0;
            g.mpPct = IsDlgButtonChecked(hwnd, IDC_MP_CHK) ? (int)GetDlgItemInt(hwnd, IDC_MP_EDIT, nullptr, FALSE) : 0;
            g.autoSelect = IsDlgButtonChecked(hwnd, IDC_AUTO_SEL) ? 1 : 0;
            g.autopick = IsDlgButtonChecked(hwnd, IDC_PICK_ALL) ? 1 : IsDlgButtonChecked(hwnd, IDC_PICK_MONEY) ? 2 : 0;
            g.radius = (unsigned)GetDlgItemInt(hwnd, IDC_RADIUS_EDIT, nullptr, FALSE);
            if (g.radius < 20 || g.radius > 9999) g.radius = 30;
            g.pickWhiteOn = IsDlgButtonChecked(hwnd, IDC_PICK_W_CHK) != 0;
            g.pickBlackOn = IsDlgButtonChecked(hwnd, IDC_PICK_B_CHK) != 0;
            g.mobWhiteOn = IsDlgButtonChecked(hwnd, IDC_MOB_W_CHK) != 0;
            g.mobBlackOn = IsDlgButtonChecked(hwnd, IDC_MOB_B_CHK) != 0;
            GetDlgItemTextW(hwnd, IDC_PICK_W_EDIT, g.pickWhite, 512);
            GetDlgItemTextW(hwnd, IDC_PICK_B_EDIT, g.pickBlack, 512);
            GetDlgItemTextW(hwnd, IDC_MOB_W_EDIT, g.mobWhite, 512);
            GetDlgItemTextW(hwnd, IDC_MOB_B_EDIT, g.mobBlack, 512);
            g.hasPendingSettings = true;
            DestroyWindow(hwnd);
        } else if (id == IDC_CANCEL) {
            DestroyWindow(hwnd);
        }
        break;
    }
    case WM_CLOSE: DestroyWindow(hwnd); break;
    case WM_DESTROY:
        gSettingsOpen = 0;
        if (gUiFont) { DeleteObject(gUiFont); gUiFont = nullptr; }
        PostQuitMessage(0);
        break;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

DWORD WINAPI settingsThread(LPVOID) {
    HINSTANCE hi = GetModuleHandleW(nullptr);
    WNDCLASSW wc = {};
    wc.lpfnWndProc = settingsProc;
    wc.hInstance = hi;
    wc.lpszClassName = L"APSettingsWnd";
    wc.hCursor = LoadCursorA(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    RegisterClassW(&wc);
    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST, L"APSettingsWnd", L"F12 挂机设置 v" AP_VERSION,
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, 640, 500, nullptr, nullptr, hi, nullptr);
    if (!hwnd) { gSettingsOpen = 0; return 0; }
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    return 0;
}


// 拾取一步：返回 true 表示“还在拾取”（本帧不找怪）。
// 附近有可捡的掉落就一直捡（每 400ms 扫描一次，同一掉落 800ms 内不重发）；
// 3 秒还没消失就放弃该掉落；拾取动作（work type 10）没结束也先等着。
bool pickupStep(void *scene, unsigned now) {
    if (now - g.pickScanMs >= 400) {
        g.pickScanMs = now;
        if (pickFilterOn()) {
            int seq = 0, id = 0;
            bool found = findFilteredDrop(scene, &seq, &id) && seq != g.pickSkipId;
            if (found) {
                if (seq != g.pickId) { g.pickId = seq; g.pickSince = now; g.pickSentMs = 0; }
                if (now - g.pickSince > 3000) { g.pickSkipId = seq; g.pickId = 0; found = false; }
            } else {
                g.pickId = 0;
            }
            if (found) {
                if (now - g.pickSentMs >= 800) {
                    g.pickSentMs = now;
                    ((PickIdFn)FN_PICK_ID)(seq, id);
                    logFmt("pickup: filter seq=%d id=%d", seq, id);
                }
                return true;
            }
        } else {
            int id = 0, tid = 0;
            bool found = findDrop(&id, &tid) && id != g.pickSkipId;
            if (found) {
                if (id != g.pickId) { g.pickId = id; g.pickSince = now; g.pickSentMs = 0; }
                if (now - g.pickSince > 3000) {          // 3 秒还没消失：放弃这个掉落
                    g.pickSkipId = id; g.pickId = 0; found = false;
                }
            } else {
                g.pickId = 0;
            }
            if (found) {
                if (now - g.pickSentMs >= 800) {
                    g.pickSentMs = now;
                    ((PickupCmdFn)FN_PICKUPCmd)(scene);
                    logFmt("pickup: id=%d tid=%d", id, tid);
                }
                return true;
            }
        }
    } else if (g.pickId) {
        return true;
    }
    // 拾取动作还没结束：先不找怪（11=WORK_PICKUP，10=WORK_SIT）；最多等 5 秒，避免卡住
    if (readWorkType(scene) == 11) {
        if (!g.work11Since) g.work11Since = now;
        if (now - g.work11Since < 5000) return true;
        g.work11Since = 0;
        logFmt("pickup: work11 timeout, continue");
        return false;
    }
    g.work11Since = 0;
    return false;
}

// 把策略决策翻译成 138 原生动作。动作是否“属于本轮”由策略侧把关。
void execute(const AP_Output &out, void *scene) {
    if (!scene) return;   // 离开世界后不调任何原生函数
    switch (out.action) {
        case AP_SELECT:
            if (out.target) {
                // 自动搜怪时目标来自 sub_473880 的返回，这里统一用 sub_473D20 选中该目标。
                ((SelectFn)FN_SELECT)(scene, out.target);
                logFmt("action: select target=%d", out.target);
            }
            break;
        case AP_ATTACK:
            // 只对“已选中的当前目标”发起攻击，避免打空或打到别的东西。
            if (readSelected(scene) == out.target) {
                char ok = 0;
                if (g.firstOn && g.firstId > 0 && skillCooldown(scene, g.firstId) == 0) {
                    ok = ((SkillFn)FN_SKILL)(scene, g.firstId, 0.0f, 0, -1);
                    logFmt("action: first skill id=%d target=%d ok=%d", g.firstId, out.target, (int)ok);
                }
                for (int i = 0; !ok && i < 5; ++i) {
                    if (!g.slotOn[i] || g.slotId[i] <= 0) continue;
                    if (skillCooldown(scene, g.slotId[i]) != 0) continue;
                    ok = ((SkillFn)FN_SKILL)(scene, g.slotId[i], 0.0f, 0, -1);
                    logFmt("action: skill%d id=%d target=%d ok=%d", i + 1, g.slotId[i], out.target, (int)ok);
                }
                if (!ok && g.skillId > 0) {
                    ok = ((SkillFn)FN_SKILL)(scene, g.skillId, 0.0f, 0, -1);
                    logFmt("action: skill id=%d target=%d ok=%d", g.skillId, out.target, (int)ok);
                }
                if (!ok) {
                    ok = ((AttackFn)FN_ATTACK)(scene, 0, 0, 0, -1);
                    logFmt("action: attack target=%d ok=%d", out.target, (int)ok);
                }
                g.pendingStart = ok != 0;
            }
            break;
        case AP_CANCEL:
            // 取消只用于仍由本轮策略控制的动作；手动接管时策略不输出取消。
            ((SelectFn)FN_SELECT)(scene, 0);
            logFmt("action: cancel target=%d", out.target);
            break;
        default: break;
    }
}

// 读取 autopolicy138.ini（与 exe 同目录）。缺省：半径 30、10 分钟、定点不自动搜怪。
void loadConfig();
void buildCfgPath(const wchar_t *name);

// 读取 138 客户端状态，构建快照并调用策略引擎。
void bridgeTick(void *gameRun, unsigned elapsed) {
    (void)gameRun;
    if (!g.cfgLoaded) { g.cfgLoaded = true; loadConfig(); }
    if (!g.hooked) return;
    if (g.hasPendingSettings) {
        g.hasPendingSettings = false;
        saveConfig();
        logFmt("settings saved: slots=%d%d%d%d%d hp=%d%% mp=%d%% jiu=%d%% radius=%u",
               g.slotOn[0], g.slotOn[1], g.slotOn[2], g.slotOn[3], g.slotOn[4], g.hpPct, g.mpPct, g.jiuPct, g.radius);
    }
    // AP_Open138 会把创建线程记为 owner；tick 由游戏工作线程驱动，必须在 tick 线程上创建。
    if (!g.client) {
        g.policyDll = GetModuleHandleW(L"AutoPolicy138.dll");
        g.client = AP_Open138();
        if (!g.client) return;
        logFmt("client opened on tick thread tid=%lu", GetCurrentThreadId());
    }

    void *scene = readScene();
    int sel = readSelected(scene);
    int role = readRole(scene);
    bool inWorld = scene && role != 0;

    // 按角色名切换配置：element\userdata\auto\<角色名>.ini
    if (inWorld) {
        wchar_t nm[64];
        readWName(rdPtr((uintptr_t)scene + 1620), nm, 64);
        if (nm[0] && wcscmp(nm, g.curName) != 0) {
            wcscpy(g.curName, nm);
            buildCfgPath(nm);
            loadConfig();
            char u8[128] = {0};
            WideCharToMultiByte(CP_UTF8, 0, nm, -1, u8, 128, nullptr, nullptr);
            logFmt("config for role: %s", u8);
        }
    }
    uint32_t world = (uint32_t)(uintptr_t)scene;

    // F12 切换 / Ctrl+F12 设置（边沿检测，忽略自动重复）
    bool f12 = (GetAsyncKeyState(VK_F12) & 0x8000) != 0;
    bool ctrl = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
    // 用局部静态记录上一帧，避免与 g 初始化顺序冲突
    static bool f12Prev = false;
    if (f12 && !f12Prev) {
        if (ctrl) {
            AP_PostKey138(g.client, AP_SETTINGS, 0);
            g.skillOptCount = scene ? readSkills(scene, g.skillOpts, 64) : 0;
            logFmt("key: Ctrl+F12 (settings) skills=%d", g.skillOptCount);
            if (!gSettingsOpen) {
                gSettingsOpen = 1;
                HANDLE h = CreateThread(nullptr, 0, settingsThread, nullptr, 0, nullptr);
                if (h) CloseHandle(h); else gSettingsOpen = 0;
            }
        } else if (g.autoSelect) {
            // 自动搜怪：F12 开关循环；TOGGLE 由循环在拿到候选后投递。
            g.autoLoop = !g.autoLoop;
            if (g.autoLoop) {
                g.lastFindMs = g.lastToggleMs = 0;
                g.lastBuffMs = 0;          // F12 开始先检查状态图标并补状态
                logFmt("key: F12 (auto loop on)");
                if (scene) logSkills(scene);
            } else {
                if (g.last.state != 0) AP_PostKey138(g.client, AP_TOGGLE, 0);
                g.autoTarget = 0;
                logFmt("key: F12 (auto loop off)");
            }
        } else {
            AP_PostKey138(g.client, AP_TOGGLE, 0);
            logFmt("key: F12");
        }
    }
    f12Prev = f12;

    // 自动搜怪循环：策略空闲时用 138 的 Tab 候选（sub_473880）找怪，拿到候选后投递 TOGGLE。
    if (g.autoLoop && !inWorld) {
        // 离开世界（登出/切图/换角）：退出循环，避免用空 scene 调原生函数。
        g.autoLoop = false; g.autoTarget = 0; g.pickId = 0;
        logFmt("auto loop reset: left world");
    }
    bool dead = inWorld && readHp1(scene) <= 0;
    if (g.autoLoop && scene && !dead) {
        unsigned now = GetTickCount();
        if (g.last.state == 0) {
            bool selMonster = sel && sel != role && ((uint32_t)sel >> 30) == 2;
            bool picked = false;
            // 先拾取：有可捡的掉落（或拾取动作未结束）时本帧不找怪。
            if (sel == 0 && g.autopick) picked = pickupStep(scene, now);
            if (!picked) {
                if (sel == 0) {
                    if (!g.autoTarget && now - g.lastFindMs >= 500) {
                        g.lastFindMs = now;
                        if (mobFilterOn()) {
                            int id = findFilteredMonster(scene);
                            if (id) {
                                ((SelectIdFn)FN_SELECT_ID)(id);
                                g.mobHist[1] = g.mobHist[0]; g.mobHist[0] = id;
                                g.autoTarget = id;
                                logFmt("auto: filter pick -> %d", id);
                            } else if (now - g.lastNoMobMs >= 5000) {
                                g.lastNoMobMs = now;
                                logFmt("auto: filter none (no matching monster)");
                            }
                        } else {
                            int id = ((FindNextFn)FN_FINDNEXT)(scene);
                            if (id) { g.autoTarget = id; logFmt("auto: find -> %d", id); }
                        }
                    }
                } else if (selMonster) {
                    g.autoTarget = sel;    // 已手动选中怪：直接用
                }
                if (g.autoTarget && now - g.lastToggleMs >= 500) {
                    g.lastToggleMs = now;
                    AP_PostKey138(g.client, AP_TOGGLE, 0);
                    logFmt("auto: toggle target=%d", g.autoTarget);
                }
            }
        } else if (sel && sel == g.autoTarget) {
            g.autoTarget = 0;          // 选中已确认，候选改由 selected 提供
        }
    }

    // 快照：只交换定长数值。里程碑 1 用“原点和目标同点、距离 0”，范围由服务端把关。
    AP_Snapshot snap = {}; snap.size = sizeof(snap);
    snap.elapsed_ms = elapsed;
    snap.role = (uint32_t)role;
    snap.world = world;
    snap.flags = inWorld ? (AP_WORLD | AP_ALIVE | AP_WEAPON) : 0;
    snap.selected = sel;
    snap.radius = g.radius;
    snap.limit_ms = g.limitMs;
    snap.auto_select = g.autoSelect;
    snap.attack_skill = g.skillId;

    // 候选：已选中怪优先；自动搜怪等待确认时用 sub_473880 给出的候选。
    // 类型判定沿用 152 约定 (id>>30)==2。
    AP_Candidate cand[1]; unsigned n = 0;
    int candId = sel ? sel : g.autoTarget;
    if (candId && candId != role && ((uint32_t)candId >> 30) == 2) {
        cand[0] = {candId, {0.f, 0.f, 0.f}, 1};
        n = 1;
    }
    snap.candidates = n ? cand : nullptr;
    snap.count = n;

    // 反馈：由跨帧状态迁移合成，供策略推进状态机。
    AP_Receipt ev[4]; unsigned ec = 0;
    int32_t tgt = g.last.target;
    auto pushEvent = [&](unsigned type, int id = 0) {
        if (ec >= 4) return;
        AP_Receipt &r = ev[ec++];
        r.role = snap.role; r.world = snap.world;
        r.run = g.last.run; r.action_target = g.last.target;
        r.event.size = sizeof(AP_Event);
        r.event.type = type; r.event.target = id;
    };
    if (tgt && sel == tgt && g.prevSelected != tgt)
        pushEvent(AP_EV_SELECTED, tgt);                      // 选中确认
    if (g.pendingStart && sel == tgt) {
        pushEvent(AP_EV_START, tgt);                         // 普攻开始（乐观）
        g.pendingStart = false;
    }
    if (tgt && g.prevSelected == tgt && sel != tgt)
        pushEvent(AP_EV_STOP, tgt);                          // 目标被取消/消失 → 普攻结束
    if (!sel && g.prevSelected)
        pushEvent(AP_EV_UNSELECTED, 0);
    g.prevSelected = sel;
    snap.events = ec ? ev : nullptr;
    snap.event_count = ec;

    AP_Output out = {}; out.size = sizeof(out);
    int code = AP_Tick138(g.client, &snap, &out);
    if (code == AP_WRONG_THREAD) {
        // tick 线程换了：在當前线程重新创建客户端（旧对象不释放，避免跨线程调用 AP_Close138）。
        g.client = AP_Open138();
        if (g.client) code = AP_Tick138(g.client, &snap, &out);
    }
    if (code != AP_SUCCESS) {
        if (code != g.lastErr) logFmt("AP_Tick138 err=%d tid=%lu", code, GetCurrentThreadId());
        g.lastErr = code;
        return;
    }
    g.lastErr = 0;
    if (out.state != g.last.state || out.action || out.reason)
        logFmt("state=%d action=%d reason=%d target=%d run=%u",
               out.state, out.action, out.reason, out.target, out.run);
    // 自动搜怪：本轮未成功启动（被拒）→ 丢弃候选，下一帧重新找。
    if (g.autoLoop && out.state == 0 && out.reason == AP_INVALID_TARGET) g.autoTarget = 0;
    execute(out, scene);
    skillLoopTick(scene, out.state);
    buffTick(scene);
    potionTick(scene);
    g.last = out;
}

// 把宽字符串拷到 dst 并去掉尾部换行/空白。
void trimCopy(wchar_t *dst, const wchar_t *src, int cap) {
    wcsncpy(dst, src, cap - 1); dst[cap - 1] = 0;
    wchar_t *e = dst + wcslen(dst);
    while (e > dst && (e[-1] == L'\n' || e[-1] == L'\r' || e[-1] == L' ' || e[-1] == L'\t')) *--e = 0;
}

// 配置路径：element\userdata\auto\<角色名>.ini（角色名未知时用 element\autopolicy138.ini）。
void buildCfgPath(const wchar_t *name) {
    wchar_t dir[MAX_PATH];
    if (!GetModuleFileNameW(g.policyDll, dir, MAX_PATH)) GetModuleFileNameW(nullptr, dir, MAX_PATH);
    wchar_t *p = wcsrchr(dir, L'\\');
    if (p) *p = 0;
    if (!name || !name[0]) { swprintf(g.cfgPath, MAX_PATH, L"%ls\\autopolicy138.ini", dir); return; }
    wchar_t sub[MAX_PATH];
    swprintf(sub, MAX_PATH, L"%ls\\userdata", dir); CreateDirectoryW(sub, nullptr);
    swprintf(sub, MAX_PATH, L"%ls\\userdata\\auto", dir); CreateDirectoryW(sub, nullptr);
    wchar_t safe[64]; int k = 0;
    for (int i = 0; name[i] && k < 60; ++i) {
        wchar_t ch = name[i];
        if (ch == L'\\' || ch == L'/' || ch == L':' || ch == L'*' || ch == L'?' || ch == L'"' || ch == L'<' || ch == L'>' || ch == L'|') ch = L'_';
        safe[k++] = ch;
    }
    safe[k] = 0;
    swprintf(g.cfgPath, MAX_PATH, L"%ls\\userdata\\auto\\%ls.ini", dir, safe);
}

// 读取当前角色的配置（g.cfgPath）。缺省：半径 30、10 分钟、定点不自动搜怪。
void loadConfig() {
    if (!g.cfgPath[0]) buildCfgPath(L"");
    wchar_t dir[MAX_PATH];
    if (!GetModuleFileNameW(g.policyDll, dir, MAX_PATH)) GetModuleFileNameW(nullptr, dir, MAX_PATH);
    wchar_t *p = wcsrchr(dir, L'\\');
    if (p) *p = 0;
    swprintf(g.logPath, MAX_PATH, L"%ls\\autopolicy_bridge.log", dir);
    const wchar_t *ini = g.cfgPath;
    unsigned radius = 30, limitMs = 600000, autoSelect = 0, autopick = 0;
    int skill = -1, hpPct = 0, mpPct = 0, jiuPct = 0;
    int slotId[5] = {}, slotOn[5] = {};
    int firstId = 0, firstOn = 0, nearId = 0, nearOn = 0, zyId = 0, zyOn = 0, zyNeed = 100;
    int buffId[5] = {}, buffOn[5] = {};
    int buffInterval = 60000;
    int pwOn = 0, pbOn = 0, mwOn = 0, mbOn = 0;
    wchar_t mobW[512] = {}, mobB[512] = {}, pickW[512] = {}, pickB[512] = {};
    wchar_t line[512];
    FILE *f = nullptr;
    if (_wfopen_s(&f, ini, L"rb") == 0 && f) {
        // 读 UTF-8 文本（fwprintf 在 C locale 下写不了中文，改用手动转换）
        fseek(f, 0, SEEK_END); long fsz = ftell(f); fseek(f, 0, SEEK_SET);
        char *raw = nullptr; wchar_t *wb = nullptr; wchar_t *cur = nullptr;
        if (fsz > 0 && fsz < 65536) {
            raw = (char *)malloc((size_t)fsz + 1);
            if (raw) {
                size_t got = fread(raw, 1, (size_t)fsz, f); raw[got] = 0;
                int wn = MultiByteToWideChar(CP_UTF8, 0, raw, (int)got, nullptr, 0);
                if (wn > 0) {
                    wb = (wchar_t *)malloc((size_t)(wn + 1) * sizeof(wchar_t));
                    if (wb) { MultiByteToWideChar(CP_UTF8, 0, raw, (int)got, wb, wn); wb[wn] = 0; cur = wb; }
                }
            }
        }
        while (cur && *cur) {
            wchar_t *nl = wcschr(cur, L'\n');
            if (nl) *nl = 0;
            wcsncpy(line, cur, 511); line[511] = 0;
            wchar_t *cr = wcschr(line, L'\r'); if (cr) *cr = 0;
            cur = nl ? nl + 1 : nullptr;
            unsigned v;
            int sv, idx;
            if (swscanf(line, L"radius=%u", &v) == 1) radius = v;
            else if (swscanf(line, L"limit_ms=%u", &v) == 1) limitMs = v;
            else if (swscanf(line, L"auto_select=%u", &v) == 1) autoSelect = v;
            else if (swscanf(line, L"autopick=%u", &v) == 1) autopick = v;
            else if (swscanf(line, L"skill=%d", &sv) == 1) skill = sv;
            else if (swscanf(line, L"hp_pct=%d", &sv) == 1) hpPct = sv;
            else if (swscanf(line, L"mp_pct=%d", &sv) == 1) mpPct = sv;
            else if (swscanf(line, L"jiu_pct=%d", &sv) == 1) jiuPct = sv;
            else if (swscanf(line, L"buff_interval=%d", &sv) == 1) buffInterval = sv;
            else if (swscanf(line, L"slot%d_on=%d", &idx, &sv) == 2 && idx >= 1 && idx <= 5) slotOn[idx - 1] = sv;
            else if (swscanf(line, L"slot%d=%d", &idx, &sv) == 2 && idx >= 1 && idx <= 5) slotId[idx - 1] = sv;
            else if (swscanf(line, L"buff%d_on=%d", &idx, &sv) == 2 && idx >= 1 && idx <= 5) buffOn[idx - 1] = sv;
            else if (swscanf(line, L"buff%d=%d", &idx, &sv) == 2 && idx >= 1 && idx <= 5) buffId[idx - 1] = sv;
            else if (swscanf(line, L"first=%d", &sv) == 1) firstId = sv;
            else if (swscanf(line, L"first_on=%d", &sv) == 1) firstOn = sv;
            else if (swscanf(line, L"near=%d", &sv) == 1) nearId = sv;
            else if (swscanf(line, L"near_on=%d", &sv) == 1) nearOn = sv;
            else if (swscanf(line, L"zy=%d", &sv) == 1) zyId = sv;
            else if (swscanf(line, L"zy_on=%d", &sv) == 1) zyOn = sv;
            else if (swscanf(line, L"zy_need=%d", &sv) == 1) zyNeed = sv;
            else if (swscanf(line, L"pick_white_on=%d", &sv) == 1) pwOn = sv;
            else if (swscanf(line, L"pick_black_on=%d", &sv) == 1) pbOn = sv;
            else if (swscanf(line, L"mob_white_on=%d", &sv) == 1) mwOn = sv;
            else if (swscanf(line, L"mob_black_on=%d", &sv) == 1) mbOn = sv;
            else if (wcsncmp(line, L"mob_whitelist=", 14) == 0) trimCopy(mobW, line + 14, 512);
            else if (wcsncmp(line, L"mob_blacklist=", 14) == 0) trimCopy(mobB, line + 14, 512);
            else if (wcsncmp(line, L"pick_whitelist=", 15) == 0) trimCopy(pickW, line + 15, 512);
            else if (wcsncmp(line, L"pick_blacklist=", 15) == 0) trimCopy(pickB, line + 15, 512);
            else if (wcsncmp(line, L"skill_loop=", 11) == 0) {          // 旧格式兼容：skill_loop=300,299
                wchar_t *q = line + 11; int k = 0;
                while (*q && k < 5) {
                    wchar_t *e2 = nullptr;
                    long sv2 = wcstol(q, &e2, 10);
                    if (e2 == q) break;
                    if (sv2 > 0) { slotId[k] = (int)sv2; slotOn[k] = 1; ++k; }
                    q = e2;
                    while (*q == L',' || *q == L' ') ++q;
                }
            }
            else if (swscanf(line, L"skill_first=%d", &sv) == 1 && sv > 0) { firstId = sv; firstOn = 1; }
            else if (swscanf(line, L"buff_skill=%d", &sv) == 1 && sv > 0) { buffId[0] = sv; buffOn[0] = 1; }
        }
        if (wb) free(wb);
        if (raw) free(raw);
        fclose(f);
    }
    g.radius = radius; g.limitMs = limitMs; g.autoSelect = autoSelect; g.autopick = autopick;
    g.skillId = skill; g.hpPct = hpPct; g.mpPct = mpPct; g.jiuPct = jiuPct;
    for (int i = 0; i < 5; ++i) { g.slotId[i] = slotId[i]; g.slotOn[i] = slotOn[i]; g.buffId[i] = buffId[i]; g.buffOn[i] = buffOn[i]; }
    g.firstId = firstId; g.firstOn = firstOn != 0; g.nearId = nearId; g.nearOn = nearOn != 0;
    g.zyId = zyId; g.zyOn = zyOn != 0; g.zyNeed = zyNeed;
    g.buffInterval = 5000;          // 状态技能：按图标检测，固定 5 秒轮询（界面已无间隔设置）
    g.pickWhiteOn = pwOn != 0; g.pickBlackOn = pbOn != 0; g.mobWhiteOn = mwOn != 0; g.mobBlackOn = mbOn != 0;
    wcscpy(g.mobWhite, mobW); wcscpy(g.mobBlack, mobB);
    wcscpy(g.pickWhite, pickW); wcscpy(g.pickBlack, pickB);
    logFmt("config: radius=%u auto_select=%u autopick=%u skill=%d hp=%d mp=%d jiu=%d slots=%d%d%d%d%d first=%d/%d buffs=%d%d%d%d%d/%d",
           radius, autoSelect, autopick, skill, hpPct, mpPct, jiuPct,
           slotOn[0], slotOn[1], slotOn[2], slotOn[3], slotOn[4], firstOn, firstId,
           buffOn[0], buffOn[1], buffOn[2], buffOn[3], buffOn[4], buffInterval);
}

// 把当前配置写回 autopolicy138.ini（设置窗口确认后调用）。
void saveConfig() {
    if (!g.cfgPath[0]) buildCfgPath(L"");
    const wchar_t *ini = g.cfgPath;
    wchar_t *wb = (wchar_t *)malloc(16384 * sizeof(wchar_t));
    if (!wb) return;
    int len = 0;
    len += swprintf(wb + len, 16384 - len, L"radius=%u\nlimit_ms=%u\nauto_select=%u\nautopick=%u\nskill=%d\n",
                    g.radius, g.limitMs, g.autoSelect, g.autopick, g.skillId);
    for (int i = 0; i < 5; ++i)
        len += swprintf(wb + len, 16384 - len, L"slot%d=%d\nslot%d_on=%d\n", i + 1, g.slotId[i], i + 1, g.slotOn[i]);
    len += swprintf(wb + len, 16384 - len, L"first=%d\nfirst_on=%d\nnear=%d\nnear_on=%d\nzy=%d\nzy_on=%d\nzy_need=%d\n",
                    g.firstId, g.firstOn ? 1 : 0, g.nearId, g.nearOn ? 1 : 0, g.zyId, g.zyOn ? 1 : 0, g.zyNeed);
    for (int i = 0; i < 5; ++i)
        len += swprintf(wb + len, 16384 - len, L"buff%d=%d\nbuff%d_on=%d\n", i + 1, g.buffId[i], i + 1, g.buffOn[i]);
    len += swprintf(wb + len, 16384 - len, L"buff_interval=%d\nhp_pct=%d\nmp_pct=%d\njiu_pct=%d\n",
                    g.buffInterval, g.hpPct, g.mpPct, g.jiuPct);
    len += swprintf(wb + len, 16384 - len, L"pick_white_on=%d\npick_black_on=%d\nmob_white_on=%d\nmob_black_on=%d\n",
                    g.pickWhiteOn ? 1 : 0, g.pickBlackOn ? 1 : 0, g.mobWhiteOn ? 1 : 0, g.mobBlackOn ? 1 : 0);
    len += swprintf(wb + len, 16384 - len, L"mob_whitelist=%ls\nmob_blacklist=%ls\npick_whitelist=%ls\npick_blacklist=%ls\n",
                    g.mobWhite, g.mobBlack, g.pickWhite, g.pickBlack);
    if (len > 0) {
        int n = WideCharToMultiByte(CP_UTF8, 0, wb, len, nullptr, 0, nullptr, nullptr);
        if (n > 0) {
            char *u8 = (char *)malloc((size_t)n + 1);
            if (u8) {
                WideCharToMultiByte(CP_UTF8, 0, wb, len, u8, n, nullptr, nullptr);
                FILE *f = nullptr;
                if (_wfopen_s(&f, ini, L"wb") == 0 && f) { fwrite(u8, 1, (size_t)n, f); fclose(f); }
                free(u8);
            }
        }
    }
    free(wb);
}

// 钩子：__thiscall，接收原 Tick 的 this(ecx) 和增量毫秒(栈)。先跑原逻辑，再驱动策略。
char __thiscall hookTick(void *gameRun, unsigned elapsed) {
    char r = ((TickFn)FN_TICK)(gameRun, elapsed);
    bridgeTick(gameRun, elapsed);
    return r;
}

// 重定向 0x4381DF 的 `call sub_43D660` 到 hookTick。写回 .text 前临时改页属性。
bool hookCallSite() {
    uintptr_t rel = (uintptr_t)hookTick - CALL_NEXT;
    void *p = (void *)(CALL_SITE + 1);          // rel32 位于 call 指令之后 1 字节
    DWORD old;
    if (!VirtualProtect(p, 4, PAGE_EXECUTE_READWRITE, &old)) return false;
    std::memcpy(p, &rel, 4);
    DWORD unused;
    VirtualProtect(p, 4, old, &unused);
    FlushInstructionCache(GetCurrentProcess(), p, 4);
    g.hooked = true;
    return true;
}

} // namespace

// 导出：安装钩子 + 打开策略客户端。DllMain 的 DLL_PROCESS_ATTACH 也会调用。
extern "C" int __cdecl AP_BridgeInstall(void) {
    if (g.hooked) return 0;
    if (!hookCallSite()) return -1;
    // 策略客户端延迟到首个 tick（tick 线程）再创建：AP_Open138 把创建线程记为 owner，
    // 在 DllMain 里创建会与游戏工作线程不一致，导致 AP_Tick138 返回 AP_WRONG_THREAD。
    // 链接 AutoPolicy138.lib，依赖 DLL 自动加载；找不到时策略不运行，游戏照常。
    g.policyDll = GetModuleHandleW(L"AutoPolicy138.dll");
    return 0;
}
extern "C" int __cdecl AP_BridgeUninstall(void) {
    if (g.client) { AP_Close138(g.client); g.client = nullptr; }
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE inst, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(inst);
        // 只做最小安装；复杂初始化延迟到首个 tick（此时不在加载器锁内）。
        AP_BridgeInstall();
    } else if (reason == DLL_PROCESS_DETACH) {
        AP_BridgeUninstall();
    }
    return TRUE;
}
