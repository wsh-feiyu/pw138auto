#ifndef __ONLINEGAME_GS_TITLE_MANAGER_H__
#define __ONLINEGAME_GS_TITLE_MANAGER_H__
#include <hashmap.h>
#include <amemory.h>

typedef unsigned short TITLE_ID;
typedef abase::pair<TITLE_ID,int> TITLE_EXPIRE;

class gplayer_imp;
class itemdataman;
struct TITLE_CONFIG;
class title_essence
{
public:
	title_essence(const TITLE_CONFIG& tc);
	~title_essence() {}

public:
	bool IsRare() const { return _is_rare; }

	int _armor_pierce; //护甲穿透等级
	int _magic_pierce; //法术穿透等级
	int _attack_degree;	//攻击等级
	int _defend_degree; //防御等级
	int _max_hp; //最大生命加值
	int _max_mp; //最大mana加值
	int _penetration; //碎骨，减免对怪物攻击时的等级惩罚
	int _resilience; //坚韧，减免被玩家攻击时的暴击率和暴击伤害
	int _crit_damage_bonus; //额外暴击伤害加成
	int _scale_armor; //闪躲加值(装备)
	int _scale_attack; //攻击率
	int _exp_addon;	//经验加成
	int _sp_addon; //元神加成
	int _debuff_attack_rate; //状态命中概率
	int _debuff_dodge_rate;	//状态闪避概率
	int _en_gp_gen;
	bool _is_rare; //是否广播(type=bool)
};

class player_title;
class title_manager
{
public:
	~title_manager()
	{
		TITLE_MAP::iterator iter = _title_map.begin();
		TITLE_MAP::iterator iend = _title_map.end();
		
		for(;iter != iend; ++iter)
		{
			delete iter->second;
		}

		_title_map.clear();
		_sub_title_map.clear();
		_super_title_cond_map.clear();
	}
	
	bool InitTitle(itemdataman & dataman);

	const title_essence* GetTitleEssence(TITLE_ID tid)	
	{
		TITLE_MAP::iterator iter = _title_map.find(tid);
		return iter == _title_map.end() ? NULL : iter->second;
	}

	bool TouchSuperTitle(player_title* pt, TITLE_ID tid);

	bool IsVailidTitle(TITLE_ID tid) 
	{ 
		return _title_map.find(tid) != _title_map.end();
	}

	bool IsSubTitle(TITLE_ID tid) 
	{ 
		return _sub_title_map.find(tid) != _sub_title_map.end(); 
	}

private:
	bool CheckSubTitleValid();  // 检查子称号是否存在

private:
	typedef abase::hash_map<TITLE_ID, title_essence*, abase::_hash_function, abase::fast_alloc<> > TITLE_MAP;
	TITLE_MAP _title_map;
	
	typedef abase::vector<TITLE_ID, abase::fast_alloc<> > SUPER_TITLE_LIST;
	typedef abase::hash_map<TITLE_ID, SUPER_TITLE_LIST, abase::_hash_function, abase::fast_alloc<> > SUB_TITLE_MAP;
	SUB_TITLE_MAP _sub_title_map;

	static const int SUB_TITLE_COUNT = 9;
	struct super_title_cond{
		unsigned int sub_titles[SUB_TITLE_COUNT];
	};
	typedef abase::hash_map<TITLE_ID, super_title_cond, abase::_hash_function,abase::fast_alloc<> > SUPER_TITLE_COND_MAP;
	SUPER_TITLE_COND_MAP _super_title_cond_map;
};

#endif

