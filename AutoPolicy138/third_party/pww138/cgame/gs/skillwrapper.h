// ============================================================
// 融合统一：v29 gs 侧与 pww cskill 侧曾各自声明 GNET::SkillWrapper
// （两物理头共用守卫 __SKILL_SKILLWRAPPER_H，导致 gs TU 与 cskill TU
//  各取一份不同布局——含 SKILL::Data 的 section/lvalue vs loopcount）。
// 现统一为唯一权威定义：cskill/skill/skillwrapper.h（含 v29 兼容声明区），
// 本文件仅转发包含，自身不设守卫（权威头的守卫负责防重）。
// ============================================================
#include "../../cskill/skill/skillwrapper.h"
