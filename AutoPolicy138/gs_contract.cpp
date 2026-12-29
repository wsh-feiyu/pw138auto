// 仅测试程序编译 gs 模板，生产模块不链接地图服务。
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arandomgen.h>
#include <common/protocol.h>
#include "world.h"
#include "player_imp.h"
#include <common/protocol_imp.h>
#include "client138.h"

#define REQUIRE(x) do { if (!(x)) { fprintf(stderr,"FAIL %d: %s\n",__LINE__,#x); exit(1); } } while (0)
// 保留实际写入的各字段宽度，避免把旧声明的 sizeof 当成线上的长度。
struct Writer {
    unsigned char bytes[256];
    unsigned len=0;
    template<typename T> Writer &operator<<(T n) {
        REQUIRE(len+sizeof(T)<=sizeof(bytes));
        memcpy(bytes+len,&n,sizeof(T)); len+=sizeof(T); return *this;
    }
};
template<typename T,typename... Args>
AP_Event fromGs(unsigned type,unsigned size,Args&&... args) {
    Writer w;
    S2C::CMD::Make<T>::From(w,args...);
    REQUIRE(w.len==size);
    AP_Event e={}; e.size=sizeof(e);
    REQUIRE(AP_Decode138(w.bytes,w.len-1,&e)==AP_BAD_INPUT && e.type==AP_EV_NONE);
    REQUIRE(AP_Decode138(w.bytes,w.len+1,&e)==AP_BAD_INPUT && e.type==AP_EV_NONE);
    REQUIRE(AP_Decode138(w.bytes,w.len,&e)==AP_SUCCESS && e.type==type);
    return e;
}
int main() {
    namespace cmd=S2C::CMD;
    const int id=-2147483647;
    auto sel=fromGs<cmd::player_select_target>(AP_EV_SELECTED,6,id);
    REQUIRE(sel.target==id);
    fromGs<cmd::unselect>(AP_EV_UNSELECTED,2);
    auto start=fromGs<cmd::self_start_attack>(AP_EV_START,9,id,23,455);
    REQUIRE(start.target==id && start.ammo==455 && start.speed==23);
    auto far=fromGs<cmd::self_stop_attack>(AP_EV_STOP,6,4);
    auto end=fromGs<cmd::self_stop_attack>(AP_EV_STOP,6,0);
    REQUIRE(far.stop_flag==4 && end.stop_flag==0 && end.target==0);
    REQUIRE(fromGs<cmd::object_is_invalid>(AP_EV_INVALID,6,id).target==id);
    XID target(1,id);
    REQUIRE(fromGs<cmd::object_disappear>(AP_EV_GONE,6,target).target==id);
    basic_prop bp={}; extend_prop ep={};
    bp.level=45; bp.hp=351; bp.mp=714; bp.ap=90;
    ep.max_hp=1000; ep.max_mp=1200; ep.max_ap=399;
    auto hp=fromGs<cmd::self_info_00>(AP_EV_SELF,38,bp,ep,1);
    REQUIRE(hp.hp==351 && hp.mp==714 && hp.ap==90 && hp.max_ap==399 && hp.max_hp==1000 && hp.max_mp==1200);
    printf("SELF_INFO_00 declaration=%u serialized=38 payload=36\n",unsigned(sizeof(cmd::self_info_00)));
    AP_Client *client=AP_Open138(); REQUIRE(client);
    AP_Candidate candidate={id,{3,0,0},1};
    AP_Snapshot s={}; s.size=sizeof(s); s.role=37; s.world=9; s.flags=AP_WORLD|AP_ALIVE|AP_WEAPON;
    s.auto_select=1; s.radius=30; s.limit_ms=60000; s.count=1; s.candidates=&candidate;
    AP_Output o={}; o.size=sizeof(o);
    AP_Receipt receipt={};
    auto tick=[&](unsigned ms, const AP_Event *event=nullptr) {
        s.elapsed_ms=ms; s.event_count=event?1:0;
        if (event) { receipt={s.role,s.world,o.run,o.target,*event}; s.events=&receipt; }
        REQUIRE(AP_Tick138(client,&s,&o)==AP_SUCCESS);
    };
    REQUIRE(AP_PostKey138(client,AP_TOGGLE,0)==AP_SUCCESS);
    tick(0); tick(100); tick(100); REQUIRE(o.action==AP_SELECT);
    // 原生选中处理结束后，已确认的 selection 才对本轮生效。
    s.selected=sel.target; tick(200,&sel); REQUIRE(o.action==AP_ATTACK);
    tick(10,&start); REQUIRE(o.state==AP_ACTIVE && !o.action);
    tick(10,&far); REQUIRE(o.state==AP_TRACE && !o.action);
    tick(2500); REQUIRE(o.state==AP_TRACE && !o.action);
    tick(10,&start); REQUIRE(o.state==AP_ACTIVE && !o.action);
    tick(10,&end); REQUIRE(o.reason==AP_ENDED && !o.action);
    REQUIRE(AP_PostKey138(client,AP_TOGGLE,0)==AP_SUCCESS); tick(0); tick(100); tick(100);
    bp.hp=0; auto dead=fromGs<cmd::self_info_00>(AP_EV_SELF,38,bp,ep,0);
    tick(10,&dead); REQUIRE(o.reason==AP_UNAVAILABLE && !o.action);
    REQUIRE(AP_Close138(client)==AP_SUCCESS);
    puts("PASS pww138 serializers -> client events -> policy");
}
