#include "client138.h"
#include <cstring>
#include <common/protocol.h>

namespace {
using namespace S2C;
// gs 写入 max_ap，旧版 self_info_00 声明少了这个末尾字段。
#pragma pack(push,1)
struct Self138 { CMD::self_info_00 base; int32_t max_ap; };
#pragma pack(pop)
static_assert(sizeof(Self138)==38 && sizeof(CMD::self_start_attack)==9 &&
              sizeof(CMD::self_stop_attack)==6 && sizeof(single_data_header)==2,
              "Check pww138 wire layout");
static_assert(SELECT_TARGET==52 && UNSELECT==39 && SELF_START_ATTACK==84 &&
              SELF_STOP_ATTACK==23 && SELF_INFO_00==38, "Different client version");

template<class T, class F>
int decode(const void *bytes,uint32_t n,AP_Event &e,uint32_t type,F fill) {
    if (n!=sizeof(T)) return AP_BAD_INPUT;
    T packet;
    std::memcpy(&packet,bytes,n);
    e.type=type;
    fill(packet);
    return AP_SUCCESS;
}
}
int __cdecl AP_Decode138(const void *bytes,uint32_t n,AP_Event *out) {
    if (!out || out->size!=sizeof(*out)) return AP_BAD_INPUT;
    *out={}; out->size=sizeof(*out);
    if (!bytes || n<sizeof(single_data_header)) return AP_BAD_INPUT;
    single_data_header header;
    std::memcpy(&header,bytes,sizeof(header));
    AP_Event &e=*out;
    switch (header.cmd) {
        case SELECT_TARGET: return decode<CMD::player_select_target>(bytes,n,e,AP_EV_SELECTED,[&](auto &p){ e.target=p.id; });
        case UNSELECT: return decode<CMD::unselect>(bytes,n,e,AP_EV_UNSELECTED,[](auto &){});
        case SELF_START_ATTACK: return decode<CMD::self_start_attack>(bytes,n,e,AP_EV_START,[&](auto &p){
            e.target=p.tid; e.ammo=p.ammo_remain; e.speed=p.attack_speed;
        });
        case SELF_STOP_ATTACK: return decode<CMD::self_stop_attack>(bytes,n,e,AP_EV_STOP,[&](auto &p){ e.stop_flag=p.flag; });
        case OBJECT_IS_INVALID: return decode<CMD::object_is_invalid>(bytes,n,e,AP_EV_INVALID,[&](auto &p){ e.target=p.id; });
        case NPC_DEAD: return decode<CMD::npc_dead>(bytes,n,e,AP_EV_DEAD,[&](auto &p){ e.target=p.nid; });
        case NPC_DEAD_2: return decode<CMD::npc_dead_2>(bytes,n,e,AP_EV_DEAD,[&](auto &p){ e.target=p.nid; });
        case OBJECT_DISAPPEAR: return decode<CMD::object_disappear>(bytes,n,e,AP_EV_GONE,[&](auto &p){ e.target=p.nid; });
        case OBJECT_LEAVE_SLICE: return decode<CMD::leave_slice>(bytes,n,e,AP_EV_GONE,[&](auto &p){ e.target=p.id; });
        case BE_KILLED: return decode<CMD::be_killed>(bytes,n,e,AP_EV_KILLED,[](auto &){});
        case SELF_INFO_00: return decode<Self138>(bytes,n,e,AP_EV_SELF,[&](auto &p){
            const auto &s=p.base.info;
            e.hp=s.hp; e.max_hp=s.max_hp; e.mp=s.mp; e.max_mp=s.max_mp; e.ap=s.ap; e.max_ap=p.max_ap;
        });
        default: return 1;
    }
}
