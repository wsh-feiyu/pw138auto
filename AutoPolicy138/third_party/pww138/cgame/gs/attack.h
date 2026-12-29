#ifndef __ONLINEGAME_GS_ATTACK_H__
#define __ONLINEGAME_GS_ATTACK_H__


#include "config.h"
#include <common/types.h>

//考虑在这里面加入宠物的内容 ， 以让宠物攻击算成玩家的攻击
struct attacker_info_t
{
	XID attacker;			//攻击者的ID 对于宠物， 此ID与消息ID不一致
	short level;			//攻击者级别
	short eff_level;		//有效级别 为组队做准备的
	int team_id;			//攻击者组id
	int team_seq;			//攻击者组的序号
	int cs_index;			//如果是player，表示了player的cs_index
	int sid;			//如果是player，表示了player的cs_index 对应的sid 
	int mafia_id;			//帮派id，组团序号，非0则为组团攻击，此攻击不会影响团内成员
	int wallow_level;
	int alignment;
};

struct infected_skill_data { int skill; int level; };
struct attack_msg
{
	attacker_info_t ainfo;		//攻击者的信息

	float attack_range;		//此次攻击的范围（攻击点在消息里面）
	float short_range;		//此次攻击的最小范围  超出这个攻击范围则攻击力减半 魔法攻击不算
	float short_range_adjust_factor;
	int target_layer_adjust_mask;
	float target_layer_adjust_factor;
	int physic_damage;		//物理攻击的伤害力
	int attack_rate;		//物理攻击的命中
	int magic_damage[MAGIC_CLASS];	//魔法伤害力
	int attacker_faction;		//攻击者阵营
	int target_faction;		//攻击者的敌人阵营(自己的阵营只有符合这个阵营才能被非强制攻击伤害)
	int crit_rate;
	char physic_attack;		//是否物理攻击
	char attack_attr;
	char force_attack;		//是否强制攻击
	char attacker_layer;		//攻击者处于什么位置 0 地上 1 天上 2 水上 
	int attack_state;		//0x01 重击  0x02 攻击优化符
	short speed;
	char attacker_mode;		//攻击者的状态(0x01 PK , 0x02 FREE, 0x04 已进入PK模式)
	char is_invader;		//是否卑劣攻击,现在提前判定了
	int skill_id;			//是否技能攻击， 及其对应的技能号
	int penetration;		//碎骨，减少伤害因为等级的衰减
	int skill_modify[3];
	int region_number;
	int hp_steal_rate;		//吸血百分比，只对物理攻击有效
	int armor_pierce;		//护甲穿透等级
	int magic_pierce;		//法术穿透等级
	int crit_damage_bonus; //暴击伤害增加比例
	int debuff_attack_rate;	//状态命中概率
	int attack_degree;		//攻击等级
	int weapon_class;
	int feedback_filter;
	infected_skill_data infected_skill;
	int skill_enhance;
	int skill_enhance2;
	struct
	{
		int skill;
		int level;
	} attached_skill;

	enum 
	{
		PVP_ENABLE 	= 0x01,
		PVP_FREE    	= 0x02,
		PVP_DURATION 	= 0x04,
		PVP_DUEL	= 0x08,
	};
	enum ATTACK_ATTR
	{
		MAGIC_ATTACK = 0,
		PHYSIC_ATTACK = 1,
		PHYSIC_ATTACK_HIT_DEFINITE = 7,
		MAGIC_ATTACK_GOLD = 2,
		MAGIC_ATTACK_WOOD = 3,
		MAGIC_ATTACK_WATER = 4,
		MAGIC_ATTACK_FIRE = 5,
		MAGIC_ATTACK_EARTH = 6,
	};
	int _attack_state;
	int vigour;
	int section;
};

struct enchant_msg
{
	attacker_info_t ainfo;		//攻击者的信息

	int attacker_faction;		//攻击者阵营
	int target_faction;		//攻击者的敌人阵营(自己的阵营只有符合这个阵营才能被非强制攻击伤害)
	float attack_range;
	int skill;
	int skill_reserved1;		//技能内部使用
	char force_attack;		//是否强制攻击
	char skill_level;
	char attacker_layer;
	char helpful;			//是否善意法术
	char attacker_mode;		//攻击者的状态(0 非PK,1:PK)
	char is_invader;		//是否卑劣攻击,现在提前判定了
	int attack_state;		//0x01 重击  0x02 攻击优化符  0x80 免疫此次公鸡
	int penetration;		//碎骨
	int skill_modify[3];
	int region_number;
	int debuff_attack_rate;	//状态命中概率
	infected_skill_data infected_skill;
	int _attack_state;
	int vigour;
	int section;
	int attack_degree;
};

struct damage_entry
{
	float physic_damage;
	float magic_damage[MAGIC_CLASS];
	float distance;
};

#endif





