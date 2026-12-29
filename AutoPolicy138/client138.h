#pragma once
#include "policy.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct AP_Client AP_Client;
typedef struct AP_Pos { float x,y,z; } AP_Pos;
typedef struct AP_Candidate {
    int32_t id;
    AP_Pos pos;
    // 宿主已检查类型、存活、归属、可见性和 AttackableJudge，不能只看 ID 高位。
    uint32_t eligible;
} AP_Candidate;
enum AP_EventType {
    AP_EV_NONE, AP_EV_SELECTED, AP_EV_UNSELECTED, AP_EV_START, AP_EV_STOP,
    AP_EV_INVALID, AP_EV_DEAD, AP_EV_GONE, AP_EV_SELF, AP_EV_KILLED,
    AP_EV_TRACE, AP_EV_REFUSED
};
typedef struct AP_Event {
    uint32_t size,type;
    int32_t target,stop_flag,hp,max_hp,mp,max_mp,ap,max_ap;
    uint32_t ammo,speed;
} AP_Event;
// 关联标记由宿主保留。138 的消息本身没有本地轮次，无法关联时不得沿用最新值。
typedef struct AP_Receipt {
    uint32_t role,world,run;
    int32_t action_target;
    AP_Event event;
} AP_Receipt;
typedef struct AP_Snapshot {
    uint32_t size,elapsed_ms,role,world,flags;
    int32_t selected;
    AP_Pos pos;
    uint32_t radius,limit_ms,auto_select;
    const AP_Candidate *candidates;
    uint32_t count;
    const AP_Receipt *events;
    uint32_t event_count;
    int32_t attack_skill;   // <=0 普攻（-1 同 152 配置）；>0 技能 id
} AP_Snapshot;
// 输入为客户端已分离的一条游戏消息，包含两字节命令号。未知类型返回 1。
AP_API int __cdecl AP_Decode138(const void *data,uint32_t length,AP_Event *event);
AP_API AP_Client* __cdecl AP_Open138(void);
// 只有按键提交可跨线程；关闭前需由宿主停止生产按键。
AP_API int __cdecl AP_PostKey138(AP_Client*,uint32_t key,uint32_t flags);
AP_API int __cdecl AP_Tick138(AP_Client*,const AP_Snapshot*,AP_Output*);
AP_API int __cdecl AP_Close138(AP_Client*);
#ifdef __cplusplus
}
#endif
