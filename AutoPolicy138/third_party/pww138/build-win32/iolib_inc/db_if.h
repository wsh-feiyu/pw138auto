#ifndef __GAMEDB_IF_H__
#define __GAMEDB_IF_H__

#include <localmacro.h>
namespace GNET
{
	class GRoleDetail;
	class GRoleInventory;
	template <class T> class RpcDataVector;
	//class RpcDataVector<GRoleInventory>;
//	typedef RpcDataVector<GRoleInventory>	GRoleInventoryVector;
};

namespace GDB
{
struct base_info
{
	unsigned int 	id;
	int 		race;		//种族
	int 		cls;		//职业
	bool 		gender;		//性别
	bool		trashbox_active;
	int 		level;
	int		sec_level;
	int 		exp;
	int 		sp;
	int		pp;
	int 		hp;
	int		mp;
	float 		posx;
	float 		posy;
	float 		posz;
	int		worldtag;
	int		money;
	int 		custom_crc;
	int 		invader_state;
	int 		invader_time;
	int 		pariah_time;
	unsigned int 	factionid;
	int 		factionrole;
	int 		reputation;
	int			dbltime_expire;
	int			dbltime_mode;
	int			dbltime_begin;
	int			dbltime_used;
	int			dbltime_max;
	int			time_used;
	size_t		trash_money;
	int		create_time;
	short		storesize;
	int			storesize2;
	int			storesize3;
	int		    timestamp;
	unsigned int    spouse;
	unsigned int inventory_size;
	int lastlogin_time;
	int diplomacy_point;
	int ghost_point; // 魂力
	int addonrune_array_punch_num;
	int addonrune_array_next_refresh_time;
	int player_alignment; // 玩家阵营
	int alignment_expire_time; // 玩家阵营过期时间
	int64_t 	touchtrade_sn;
	char        touchtrade_state;
	unsigned int touchtrade_cost;
	unsigned int touchtrade_lots;
	unsigned int touchtrade_itemtype;
	unsigned int touchtrade_itemcount;
};

struct ivec
{
	const void * data;
	unsigned int size;
};

struct itemdata
{
	unsigned int id;
	int index;
	int count;
	int max_count;
	int guid1;
	int guid2;
	int mask;
	int proctype;
	const void * data;
	unsigned int size;
};


struct  itemlist
{
	itemdata * list;
	size_t count;
};

struct  pet
{
	size_t index;
	ivec data;
};

struct  petcorral
{
	size_t capacity;
	size_t count;
	pet * list;
};

struct faction_relation_data
{
	size_t alliance_count;
	int * alliance_list;
	size_t hostile_count;
	int * hostile_list;
};

struct vecdata
{
	ivec user_name;		//这个数据不会存盘
	ivec custom_status;
	ivec filter_data;
	ivec charactermode;
	ivec instancekeylist;
	ivec property;
	itemlist inventory;
	itemlist equipment;
	itemlist task_inventory;
	itemlist trash_box;
	itemlist trash_box2;
	itemlist trash_box3;
	ivec skill_data;
	ivec task_data;
	ivec finished_task_data;
	ivec task_finishtime;
	ivec var_data;
	ivec trashbox_passwd;
	ivec waypoint_list;
	ivec coolingtime;
	petcorral pets;
	ivec dbltime_data;		
	faction_relation_data faction_relation;
	ivec title_data;
};


class Result
{
public:
	virtual void OnTimeOut() = 0;
	virtual void OnFailed() = 0;
	virtual void OnGetRole(int id,const base_info * pInfo, const vecdata * data,const GNET::GRoleDetail * pRole){}
	virtual void OnPutRole(int retcode){}
	virtual void OnPutMoneyInventory(int retcode) {}
	virtual void OnGetMoneyInventory(size_t money, const itemlist & list, int timestamp, int getmask) {}
	virtual ~Result(){}
};

class FBaseResult
{
public:
	virtual void OnTimeOut() = 0;
	virtual void OnFailed() = 0;
	virtual void OnGetData() = 0;
	virtual ~FBaseResult(){}
};

bool init_gamedb();
//$$$超时60秒
bool put_role(int id,const base_info* pInfo,const vecdata* data,Result *callback=NULL,int priority=0,int mask=PUTROLE_ALL);
bool get_role(int id, Result * callback);

bool put_money_inventory(int id, size_t money, itemlist & list,Result * callback);
bool get_money_inventory(int id, Result * callback, int getmask=GETPOCKET_ALL);

bool get_faction_base(int faction_id, FBaseResult * callback);

//size_t convert_item(const GRoleInventoryVector & ivec, itemdata * list , size_t size);
size_t convert_item(const GNET::RpcDataVector<GNET::GRoleInventory> & ivec,  itemdata * list , size_t size);
bool set_couple(int id1, int id2, int op);
};


#endif


