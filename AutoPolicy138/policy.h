#pragma once
#include <stdint.h>
#ifdef AP_BUILD
#define AP_API __declspec(dllexport)
#else
#define AP_API __declspec(dllimport)
#endif
#ifdef __cplusplus
extern "C" {
#endif
// 只交换定长数值，主角、NPC 和 Lua 对象的所有权不能跨越模块边界。
typedef struct AP_Handle AP_Handle;
enum AP_Key { AP_NONE, AP_TOGGLE, AP_SETTINGS };
enum AP_Context { AP_WORLD=1, AP_ALIVE=2, AP_WEAPON=4, AP_TEXT=8,
    AP_MANUAL=16, AP_BUSY=32, AP_REPEAT=64, AP_MONSTER=128 };
enum AP_Feedback { AP_NO_EVENT, AP_ATTACK_STARTED, AP_ATTACK_ENDED, AP_REJECTED, AP_TRACING };
enum AP_State { AP_OFF, AP_SEARCH, AP_CONFIRM, AP_READY, AP_WAIT, AP_ACTIVE, AP_TRACE };
enum AP_Action { AP_NOTHING, AP_SELECT, AP_ATTACK, AP_CANCEL, AP_SHOW_SETTINGS };
enum AP_Reason { AP_OK, AP_USER_STOP, AP_UNAVAILABLE, AP_INVALID_TARGET,
    AP_CHANGED, AP_TAKEOVER, AP_TIMEOUT, AP_ENDED, AP_REFUSED, AP_SCRIPT_ERROR, AP_EXPIRED };
enum AP_Result { AP_SUCCESS=0, AP_BAD_INPUT=-1, AP_WRONG_THREAD=-2 };
typedef struct AP_Frame {
    uint32_t size, elapsed_ms, role, world, flags, key;
    // selected 只能来自已确认的选择。target 是本帧重新查询的怪物。
    int32_t selected, target;
    uint32_t distance_from_origin, radius, limit_ms, auto_select;
    uint32_t feedback, feedback_run;
    int32_t feedback_target;
    // 攻击技能：<=0 普攻（-1 同 152 配置）；>0 技能 id（来自 152 配置 attack_skill）。
    int32_t attack_skill;
} AP_Frame;
typedef struct AP_Output {
    uint32_t size, run, state, action, reason;
    int32_t target;
} AP_Output;
AP_API AP_Handle* __cdecl AP_Create(void);
AP_API int __cdecl AP_Step(AP_Handle*, const AP_Frame*, AP_Output*);
AP_API int __cdecl AP_Destroy(AP_Handle*);
#ifdef __cplusplus
}
#endif
