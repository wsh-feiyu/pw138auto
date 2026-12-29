#include "policy.h"
#include <windows.h>
#include <new>
#include <cstring>
extern "C" {
#include "lua.h"
#include "lualib.h"
#include "lauxlib.h"
}
struct Script { const unsigned char *data; size_t length; const char *name; };
#include "scripts.inc"
static_assert(sizeof(void*) == 4, "x86 host required");

struct AP_Handle {
    DWORD thread = GetCurrentThreadId();
    lua_State *vm = nullptr;
    uint32_t state = AP_OFF, run = 0, role = 0, world = 0, radius = 0, limit = 0;
    uint64_t elapsed = 0, waiting = 0, tick = 0;
    int32_t target = 0;
    bool first = true;
    ~AP_Handle() { close(); }
    void close() {
        if (vm) lua_close(vm);
        vm = nullptr;
        state = AP_OFF;
        target = 0;
    }
    bool open() {
        // 每轮独立 Lua 状态，避免原策略重启后继承巡逻计时和动作。
        vm = luaL_newstate();
        if (!vm) return false;
        luaL_openlibs(vm);
        for (const Script &s : scripts) {
            if (luaL_loadbuffer(vm, reinterpret_cast<const char*>(s.data), s.length, s.name) ||
                lua_pcall(vm, 0, 0, 0)) return false;
        }
        first = true;
        return true;
    }
    int decide(const AP_Frame &f) {
        lua_getglobal(vm, "updatePolicy");
        lua_pushboolean(vm, first);
        lua_pushnumber(vm, static_cast<double>(tick));
        lua_pushnumber(vm, target);
        lua_pushnumber(vm, f.selected);
        lua_pushnumber(vm, f.distance_from_origin);
        lua_pushnumber(vm, radius);
        lua_pushnumber(vm, limit);
        lua_pushboolean(vm, (f.flags & AP_BUSY) != 0);
        lua_pushnumber(vm, f.attack_skill);
        first = false;
        tick = 0;
        if (lua_pcall(vm, 9, 1, 0)) return -1;
        const char *s = lua_tostring(vm, -1);
        int result = -1;
        if (s && !strcmp(s, "idle")) result = AP_NOTHING;
        if (s && !strcmp(s, "select")) result = AP_SELECT;
        if (s && !strcmp(s, "attack")) result = AP_ATTACK;
        lua_pop(vm, 1);
        return result;
    }
};

AP_Handle* __cdecl AP_Create(void) { return new(std::nothrow) AP_Handle; }
int __cdecl AP_Destroy(AP_Handle *h) {
    if (!h) return AP_BAD_INPUT;
    if (h->thread != GetCurrentThreadId()) return AP_WRONG_THREAD;
    delete h;
    return AP_SUCCESS;
}
int __cdecl AP_Step(AP_Handle *h, const AP_Frame *input, AP_Output *out) {
    if (!out || out->size != sizeof(AP_Output)) return AP_BAD_INPUT;
    *out = {sizeof(AP_Output), 0, AP_OFF, AP_NOTHING, AP_OK, 0};
    if (!h || !input || input->size != sizeof(AP_Frame)) return AP_BAD_INPUT;
    if (h->thread != GetCurrentThreadId()) return AP_WRONG_THREAD;
    const AP_Frame &f = *input;
    auto emit = [&](uint32_t action=AP_NOTHING, uint32_t reason=AP_OK) {
        *out = {sizeof(AP_Output), h->run, h->state, action, reason, h->target};
        return AP_SUCCESS;
    };
    auto stop = [&](uint32_t reason, bool cancel=true) {
        // 取消只对本轮未结束的动作有效，切角色和手动接管后不能影响新动作。
        bool ours = h->state == AP_WAIT || h->state == AP_ACTIVE || h->state == AP_TRACE;
        int32_t target = h->target;
        h->close();
        emit(ours && cancel ? AP_CANCEL : AP_NOTHING, reason);
        out->target = target;
        return AP_SUCCESS;
    };
    const bool running = h->state != AP_OFF;
    uint32_t key = (f.flags & (AP_TEXT | AP_REPEAT)) ? uint32_t(AP_NONE) : f.key;
    if (running && (!(f.flags & AP_WORLD) || f.role != h->role || f.world != h->world))
        return stop(AP_CHANGED, false);
    if (f.flags & AP_MANUAL) return running ? stop(AP_TAKEOVER, false) : emit();
    if (running && key == AP_TOGGLE) return stop(AP_USER_STOP);
    if (!running && key == AP_SETTINGS) return emit(AP_SHOW_SETTINGS);
    if (!running && key != AP_TOGGLE) return emit();
    const uint32_t needed = AP_WORLD | AP_ALIVE | AP_WEAPON;
    if ((f.flags & needed) != needed || !f.role || (!running && ((f.flags & AP_BUSY) ||
        !f.limit_ms || f.radius < 20 || f.radius > 9999))) return stop(AP_UNAVAILABLE, !!(f.flags & AP_ALIVE));
    if (!running) {
        if (f.selected != f.target && (f.selected || !f.auto_select)) return emit(AP_NOTHING, AP_INVALID_TARGET);
        h->role = f.role; h->world = f.world; h->target = f.target;
        h->limit = f.limit_ms; h->radius = f.radius;
        h->elapsed = h->waiting = h->tick = 0;
        if (++h->run == 0) ++h->run;
        h->state = f.selected ? AP_READY : AP_SEARCH;
    }
    if (running && f.selected && f.selected != h->target) return stop(AP_CHANGED, false);
    bool matches = running && f.feedback_run == h->run && f.feedback_target == h->target;
    // 怪物消失和终止反馈往往在同一帧到达，不能为已结束的动作补发取消。
    if (matches && f.feedback == AP_ATTACK_ENDED) return stop(AP_ENDED, false);
    if (matches && f.feedback == AP_REJECTED) return stop(AP_REFUSED, false);
    if (!(f.flags & AP_MONSTER) || (uint32_t(f.target) >> 30) != 2 ||
        f.target != h->target || f.distance_from_origin > h->radius) return stop(AP_INVALID_TARGET);
    if (!running) {
        if (!h->open()) return stop(AP_SCRIPT_ERROR);
        return emit();
    }
    if (!f.selected && h->state >= AP_READY) return stop(AP_CHANGED, false);
    h->elapsed += f.elapsed_ms;
    h->waiting += f.elapsed_ms;
    h->tick += f.elapsed_ms;
    if (h->elapsed >= h->limit) return stop(AP_EXPIRED);
    if (h->state == AP_CONFIRM) {
        if (f.selected == h->target && h->waiting >= 200) h->state = AP_READY;
        else if (h->waiting >= 2000) return stop(AP_TIMEOUT);
    }
    if (h->state == AP_SEARCH && f.selected == h->target) h->state = AP_READY;
    if (matches && f.feedback == AP_TRACING && (h->state == AP_WAIT || h->state == AP_ACTIVE)) {
        h->state = AP_TRACE; h->waiting = 0;
    }
    if (h->state == AP_WAIT || h->state == AP_TRACE) {
        if (matches && f.feedback == AP_ATTACK_STARTED) h->state = AP_ACTIVE;
        else if (h->waiting >= (h->state == AP_WAIT ? 2000u : 30000u)) return stop(AP_TIMEOUT);
    }
    if (key == AP_SETTINGS) return emit(AP_SHOW_SETTINGS);
    if (h->tick < 100 || (f.flags & AP_BUSY) || (h->state != AP_READY && h->state != AP_SEARCH)) return emit();
    // 丢帧后只作一次决策，不追发积压的指令。
    int action = h->decide(f);
    if (action == AP_NOTHING) return emit();
    if (action == AP_SELECT && h->state == AP_SEARCH) h->state = AP_CONFIRM;
    else if (action == AP_ATTACK && h->state == AP_READY && f.selected == h->target) h->state = AP_WAIT;
    else return stop(AP_SCRIPT_ERROR);
    h->waiting = 0;
    return emit(action);
}
