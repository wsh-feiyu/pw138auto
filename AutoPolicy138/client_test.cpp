#include "client138.h"
#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <cstring>
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); std::exit(1); } } while (0)
constexpr int32_t npc=-2147483620;
struct Fixture {
    AP_Client *client=AP_Open138();
    AP_Candidate list[5]={{npc+1,{20,0,0},1},{npc+2,{2,0,0},0},{npc,{3,0,4},1},
                           {7,{1,0,0},1},{-1073741823,{1,0,0},1}};
    AP_Receipt events[3]={};
    AP_Snapshot s={sizeof(s),100,33,4,AP_WORLD|AP_ALIVE|AP_WEAPON,0,{},30,60000,1,list,5,events,0};
    AP_Output out={};
    Fixture() { CHECK(client); out.size=sizeof(out); }
    ~Fixture() { CHECK(AP_Close138(client)==AP_SUCCESS); }
    void tick(uint32_t ms=100) {
        s.elapsed_ms=ms;
        CHECK(AP_Tick138(client,&s,&out)==AP_SUCCESS);
        CHECK(out.reason!=AP_SCRIPT_ERROR);
        s.event_count=0;
    }
    void push(unsigned type,int id=npc) {
        CHECK(s.event_count<3);
        auto &r=events[s.event_count++];
        r={s.role,s.world,out.run,out.target,{}};
        r.event.size=sizeof(AP_Event); r.event.type=type; r.event.target=id;
    }
    void toggle() { CHECK(AP_PostKey138(client,AP_TOGGLE,0)==0); tick(0); }
    void select() {
        toggle(); tick(); tick();
        CHECK(out.action==AP_SELECT && out.target==npc);
    }
    void attack() {
        select(); s.selected=npc; push(AP_EV_SELECTED); tick(200);
        CHECK(out.action==AP_ATTACK);
    }
};
DWORD WINAPI inputThread(void *v) {
    auto &f=*static_cast<Fixture*>(v);
    AP_Output ignored={}; ignored.size=sizeof(ignored);
    CHECK(AP_Tick138(f.client,&f.s,&ignored)==AP_WRONG_THREAD);
    CHECK(AP_Close138(f.client)==AP_WRONG_THREAD);
    CHECK(AP_PostKey138(f.client,AP_TOGGLE,0)==0);
    CHECK(AP_PostKey138(f.client,AP_TOGGLE,AP_REPEAT)==0);
    return 0;
}
int main(int argc,char **argv) {
    { Fixture t; HANDLE h=CreateThread(nullptr,0,inputThread,&t,0,nullptr); CHECK(h);
      CHECK(WaitForSingleObject(h,3000)==WAIT_OBJECT_0); CloseHandle(h);
      t.tick(); CHECK(t.out.state==AP_SEARCH);
      t.tick(); t.tick(); CHECK(t.out.action==AP_SELECT && t.out.target==npc);
      t.s.selected=npc; t.push(AP_EV_SELECTED); t.events[0].run--;
      t.tick(250); CHECK(t.out.state==AP_CONFIRM && !t.out.action);
      t.push(AP_EV_SELECTED); t.tick(); CHECK(t.out.action==AP_ATTACK);
      t.push(AP_EV_STOP,0); t.events[0].world++; t.tick(); CHECK(t.out.state==AP_WAIT);
      t.push(AP_EV_START); t.push(AP_EV_DEAD); t.push(AP_EV_START);
      t.s.count=0; t.s.selected=0; t.tick(); CHECK(t.out.reason==AP_ENDED && !t.out.action); }
    { Fixture t; t.attack(); t.push(AP_EV_START,npc+1); t.tick(); CHECK(t.out.state==AP_WAIT);
      t.push(AP_EV_START); t.tick(); CHECK(t.out.state==AP_ACTIVE);
      t.list[1].eligible=1; t.tick(); CHECK(t.out.target==npc && !t.out.action);
      t.s.pos.x=20; t.list[2].pos.x=31; t.tick(); CHECK(t.out.action==AP_CANCEL && t.out.reason==AP_INVALID_TARGET); }
    { Fixture t; t.attack(); t.push(AP_EV_KILLED,0); t.events[0].role++; t.tick(); CHECK(t.out.state==AP_WAIT);
      t.push(AP_EV_KILLED,0); t.tick(); CHECK(!t.out.state && !t.out.action); }
    { Fixture t; t.s.radius=100; t.s.count=1; t.list[0].pos.x=51; t.toggle(); CHECK(t.out.reason==AP_INVALID_TARGET);
      t.list[0].pos.x=std::numeric_limits<float>::quiet_NaN(); t.toggle(); CHECK(t.out.reason==AP_INVALID_TARGET); }
    { Fixture t; t.attack(); t.push(AP_EV_TRACE); t.tick(); CHECK(t.out.state==AP_TRACE);
      t.push(AP_EV_START); t.tick(); CHECK(t.out.state==AP_ACTIVE);
      t.s.world++; t.tick(); CHECK(t.out.reason==AP_CHANGED && !t.out.action); }
    { Fixture t; t.select(); t.push(AP_EV_SELECTED); t.tick(200); CHECK(!t.out.action);
      t.s.selected=npc; t.tick(); CHECK(t.out.action==AP_ATTACK);
      t.push(AP_EV_STOP,0); t.events[0].run--; t.tick(); CHECK(t.out.state==AP_WAIT);
      t.push(AP_EV_STOP,0); t.tick(); CHECK(t.out.reason==AP_ENDED); }
    { Fixture t; t.s.candidates=nullptr; CHECK(AP_Tick138(t.client,&t.s,&t.out)==AP_BAD_INPUT);
      t.s.count=0; t.s.event_count=1; CHECK(AP_Tick138(t.client,&t.s,&t.out)==AP_BAD_INPUT); }
    puts("PASS cross-thread input, snapshot and event correlation");
}
