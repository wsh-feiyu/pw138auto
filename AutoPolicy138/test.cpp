#include "policy.h"
#include <windows.h>
#include <cstdio>
#include <cstdlib>
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "FAIL L%d %s\n", __LINE__, #x); std::exit(1); } } while(0)
static const int32_t npc = -2147483647;
struct Test {
    AP_Handle *h = AP_Create();
    AP_Frame f = {sizeof(AP_Frame),0,1,7,AP_WORLD|AP_ALIVE|AP_WEAPON|AP_MONSTER,0,npc,npc,5,30,60000,0,0,0,0};
    AP_Output o = {};
    Test() { CHECK(h); }
    ~Test() { CHECK(AP_Destroy(h)==AP_SUCCESS); }
    void step(uint32_t ms=100, uint32_t key=0, uint32_t event=0) {
        f.elapsed_ms=ms; f.key=key; f.feedback=event; o.size=sizeof(o);
        CHECK(AP_Step(h,&f,&o)==AP_SUCCESS);
        CHECK(o.reason!=AP_SCRIPT_ERROR);
    }
    void start() {
        step(0,AP_TOGGLE); CHECK(o.state==AP_READY && !o.action);
        step(); CHECK(!o.action);
        step(); CHECK(o.action==AP_ATTACK && o.state==AP_WAIT && o.target==npc);
        f.feedback_run=o.run; f.feedback_target=npc;
    }
};
static DWORD WINAPI wrongThread(void *arg) {
    auto &t=*static_cast<Test*>(arg);
    AP_Output o={}; o.size=sizeof(o);
    return AP_Step(t.h,&t.f,&o)==AP_WRONG_THREAD && AP_Destroy(t.h)==AP_WRONG_THREAD ? 0 : 1;
}
int main() {
    { Test t; t.start(); t.step(100,0,AP_ATTACK_STARTED);
      for (int i=0;i<200;++i) { t.step(); CHECK(!t.o.action && t.o.state==AP_ACTIVE); }
      t.step(1,AP_TOGGLE); CHECK(t.o.state==AP_OFF && t.o.action==AP_CANCEL);
      t.step(); CHECK(!t.o.action); }
    { Test t; t.f.selected=0; t.step(0,AP_TOGGLE); CHECK(t.o.reason==AP_INVALID_TARGET);
      t.f.auto_select=1; t.step(0,AP_TOGGLE); t.step(); t.step(); CHECK(t.o.action==AP_SELECT);
      t.step(400); CHECK(t.o.state==AP_CONFIRM && !t.o.action);
      t.f.selected=npc; t.step(); CHECK(t.o.action==AP_ATTACK); }
    { Test t; t.f.auto_select=1; t.f.selected=0; t.step(0,AP_TOGGLE); t.step(); t.step();
      t.step(2000); CHECK(t.o.reason==AP_TIMEOUT && !t.o.action); }
    { Test t; t.f.auto_select=1; t.f.selected=0; t.step(0,AP_TOGGLE); t.step(); t.step();
      t.f.selected=npc; t.step(199); CHECK(!t.o.action); t.step(1); CHECK(t.o.action==AP_ATTACK); }
    { Test t; t.start(); t.step(2000); CHECK(t.o.reason==AP_TIMEOUT && t.o.action==AP_CANCEL); }
    { Test t; t.start(); t.step(50,0,AP_TRACING); t.step(29000); CHECK(t.o.state==AP_TRACE);
      t.step(1000); CHECK(t.o.reason==AP_TIMEOUT); }
    { Test t; t.start(); t.step(1,0,AP_REJECTED); CHECK(t.o.reason==AP_REFUSED && !t.o.action); }
    { Test t; t.start(); t.step(0,AP_TOGGLE); t.start(); t.f.feedback_run--; t.step(1,0,AP_ATTACK_STARTED);
      CHECK(t.o.state==AP_WAIT); t.f.feedback_run++; t.f.feedback_target++; t.step(1,0,AP_ATTACK_ENDED);
      CHECK(t.o.state==AP_WAIT); t.f.feedback_target=npc; t.step(1,0,AP_ATTACK_STARTED); CHECK(t.o.state==AP_ACTIVE);
      t.step(1,0,AP_ATTACK_ENDED); CHECK(t.o.reason==AP_ENDED && !t.o.action); }
    { Test t; t.start(); t.f.world++; t.step(); CHECK(t.o.reason==AP_CHANGED && !t.o.action); }
    { Test t; t.start(); t.f.role++; t.step(); CHECK(t.o.reason==AP_CHANGED && !t.o.action); }
    { Test t; t.start(); t.f.flags|=AP_MANUAL; t.step(); CHECK(t.o.reason==AP_TAKEOVER && !t.o.action); }
    { Test t; t.start(); t.f.selected=42; t.step(); CHECK(t.o.state==AP_OFF && !t.o.action); }
    { Test t; t.start(); t.f.selected=t.f.target=42; t.f.flags&=~AP_MONSTER;
      t.step(); CHECK(t.o.state==AP_OFF && !t.o.action); }
    { Test t; t.start(); t.f.flags&=~AP_ALIVE; t.step(); CHECK(t.o.reason==AP_UNAVAILABLE && !t.o.action); }
    { Test t; t.start(); t.f.flags&=~AP_WEAPON; t.step(1,AP_TOGGLE); CHECK(t.o.reason==AP_USER_STOP); }
    { Test t; t.start(); t.f.distance_from_origin=31; t.step(); CHECK(t.o.reason==AP_INVALID_TARGET && t.o.action==AP_CANCEL); }
    { Test t; t.f.target=t.f.selected=123; t.step(0,AP_TOGGLE); CHECK(t.o.reason==AP_INVALID_TARGET); }
    { Test t; t.f.flags&=~AP_MONSTER; t.step(0,AP_TOGGLE); CHECK(t.o.reason==AP_INVALID_TARGET); }
    { Test t; t.f.flags|=AP_TEXT; t.step(0,AP_TOGGLE); CHECK(t.o.state==AP_OFF);
      t.f.flags&=~AP_TEXT; t.step(0,AP_SETTINGS); CHECK(t.o.action==AP_SHOW_SETTINGS);
      t.start(); t.f.flags|=AP_REPEAT; t.step(1,AP_TOGGLE); CHECK(t.o.state==AP_WAIT); }
    { Test t; t.f.limit_ms=500; t.start(); t.step(300); CHECK(t.o.reason==AP_EXPIRED && t.o.action==AP_CANCEL); }
    { Test t; t.step(0,AP_TOGGLE); t.f.flags|=AP_BUSY; t.step(800); CHECK(!t.o.action);
      t.f.flags&=~AP_BUSY; t.step(); CHECK(!t.o.action); t.step(); CHECK(t.o.action==AP_ATTACK); }
    { Test t; t.start(); HANDLE worker=CreateThread(nullptr,0,wrongThread,&t,0,nullptr); CHECK(worker);
      CHECK(WaitForSingleObject(worker,3000)==WAIT_OBJECT_0); DWORD result=1;
      CHECK(GetExitCodeThread(worker,&result) && !result); CloseHandle(worker);
      t.f.size=0; CHECK(AP_Step(t.h,&t.f,&t.o)==AP_BAD_INPUT && !t.o.action); }
    puts("PASS x86 Lua policy / feedback / thread affinity");
}
