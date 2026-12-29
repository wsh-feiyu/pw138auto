#include "client138.h"
#include <windows.h>
#include <cmath>
#include <new>

struct AP_Client {
    DWORD owner=GetCurrentThreadId();
    AP_Handle *policy=AP_Create();
    volatile LONG keys=0;
    AP_Output last={};
    AP_Pos origin={};
    uint32_t role=0,world=0,radius=0;
    bool confirmed=false;
};
AP_Client* __cdecl AP_Open138() {
    auto *c=new(std::nothrow) AP_Client;
    if (c && !c->policy) { delete c; return nullptr; }
    return c;
}
int __cdecl AP_Close138(AP_Client *c) {
    if (!c) return AP_BAD_INPUT;
    if (c->owner!=GetCurrentThreadId()) return AP_WRONG_THREAD;
    AP_Destroy(c->policy);
    delete c;
    return AP_SUCCESS;
}
int __cdecl AP_PostKey138(AP_Client *c,uint32_t key,uint32_t flags) {
    if (!c || (key!=AP_TOGGLE && key!=AP_SETTINGS)) return AP_BAD_INPUT;
    // 按键只设置待处理标记，窗口线程不接触游戏对象或 Lua。
    if (!(flags & (AP_TEXT|AP_REPEAT))) InterlockedOr(&c->keys,LONG(key));
    return AP_SUCCESS;
}
namespace {
double distance2(AP_Pos a,AP_Pos b) {
    const double x=double(a.x)-b.x,y=double(a.y)-b.y,z=double(a.z)-b.z;
    return x*x+y*y+z*z;
}
void choose(const AP_Client &c,const AP_Snapshot &s,AP_Frame &f) {
    const int32_t lock=c.last.state ? c.last.target : s.selected;
    if (!lock && !s.auto_select) return;
    double nearest=0;
    const double radius2=double(c.radius)*c.radius;
    if (!(distance2(s.pos,c.origin)<=radius2)) return;
    for (uint32_t i=0;i<s.count;++i) {
        const auto &n=s.candidates[i];
        if (!n.eligible || (uint32_t(n.id)>>30)!=2 || (lock && lock!=n.id)) continue;
        double d=distance2(s.pos,n.pos), fromOrigin=distance2(c.origin,n.pos);
        // 50 是新选目标的 Tab 搜索距离。已有目标移动后仍按原点半径检查。
        if (!(fromOrigin<=radius2) || (!lock && !(d<=2500.0))) continue;
        if (f.target && (d>nearest || (d==nearest && n.id>=f.target))) continue;
        nearest=d;
        f.target=n.id;
        f.distance_from_origin=uint32_t(std::ceil(std::sqrt(fromOrigin)));
        f.flags|=AP_MONSTER;
    }
}
void receive(AP_Client &c,const AP_Snapshot &s,AP_Frame &f) {
    // 同帧按宿主提供的顺序合并，终止事件优先，禁止在处理中途再作决策。
    bool terminal=false;
    for (uint32_t i=0;i<s.event_count;++i) {
        const auto &r=s.events[i]; const auto &e=r.event;
        if (r.role!=s.role || r.world!=s.world) continue;
        if (e.type==AP_EV_KILLED || (e.type==AP_EV_SELF && e.hp<=0)) f.flags&=~AP_ALIVE;
        if (terminal || !c.last.state || r.run!=c.last.run || r.action_target!=c.last.target) continue;
        if (e.target && e.target!=c.last.target) continue;
        f.feedback_target=r.action_target; f.feedback_run=r.run;
        switch(e.type) {
            case AP_EV_SELECTED:
                if (c.last.state==AP_CONFIRM && e.target==c.last.target) c.confirmed=true;
                break;
            case AP_EV_START:
                if (e.target==c.last.target) f.feedback=AP_ATTACK_STARTED;
                break;
            case AP_EV_TRACE: f.feedback=AP_TRACING; break;
            case AP_EV_STOP:
                // 138 在超距时会重新追踪，不能据此重复请求普攻。
                if (e.stop_flag==4) f.feedback=AP_TRACING;
                else { f.feedback=AP_ATTACK_ENDED; terminal=true; }
                break;
            case AP_EV_GONE: case AP_EV_DEAD:
                if (e.target==c.last.target) { f.feedback=AP_ATTACK_ENDED; terminal=true; }
                break;
            case AP_EV_INVALID: case AP_EV_REFUSED:
                f.feedback=AP_REJECTED; terminal=true; break;
            case AP_EV_UNSELECTED:
                if (!s.selected) { f.feedback=AP_ATTACK_ENDED; terminal=true; }
                break;
            default: break;
        }
    }
}
}
int __cdecl AP_Tick138(AP_Client *c,const AP_Snapshot *s,AP_Output *out) {
    if (!out || out->size!=sizeof(*out)) return AP_BAD_INPUT;
    *out={}; out->size=sizeof(*out);
    if (!c || !s || s->size!=sizeof(*s) || (s->count && !s->candidates) ||
        (s->event_count && !s->events)) return AP_BAD_INPUT;
    if (c->owner!=GetCurrentThreadId()) return AP_WRONG_THREAD;
    for (uint32_t i=0;i<s->event_count;++i)
        if (s->events[i].event.size!=sizeof(AP_Event)) return AP_BAD_INPUT;
    LONG keys=InterlockedExchange(&c->keys,0);
    AP_Frame frame={}; frame.size=sizeof(frame);
    frame.elapsed_ms=s->elapsed_ms; frame.role=s->role; frame.world=s->world;
    frame.flags=s->flags & (AP_WORLD|AP_ALIVE|AP_WEAPON|AP_MANUAL|AP_BUSY|AP_TEXT);
    frame.key=(keys & AP_TOGGLE) ? AP_TOGGLE : (keys & AP_SETTINGS) ? AP_SETTINGS : AP_NONE;
    frame.selected=s->selected; frame.radius=s->radius; frame.limit_ms=s->limit_ms;
    frame.auto_select=s->auto_select;
    frame.attack_skill=s->attack_skill;
    if (!c->last.state && frame.key==AP_TOGGLE) {
        c->role=s->role; c->world=s->world; c->origin=s->pos; c->radius=s->radius;
        c->confirmed=false;
    }
    if ((c->last.state || frame.key==AP_TOGGLE) && c->role==s->role && c->world==s->world) {
        choose(*c,*s,frame);
        receive(*c,*s,frame);
        // 只有本次请求的反馈和客户端已选 ID 一致，才允许越过确认阶段。
        if (c->last.state==AP_CONFIRM && !c->confirmed && frame.selected==c->last.target)
            frame.selected=0;
    }
    int code=AP_Step(c->policy,&frame,out);
    if (code==AP_SUCCESS) c->last=*out;
    return code;
}
