#ifndef __ONLINEGAME_GS_WORLD_MANANGER_H__
#define __ONLINEGAME_GS_WORLD_MANANGER_H__

#include <string>
#include <hashtab.h>
#include <spinlock.h>
#include <common/types.h>
#include "terrain.h"
#include "template/itemdataman.h"
#include "template/pathman.h"
#include "io/msgio.h"
#include "config.h"
#include "object.h"
#include "player.h"
#include "aiman.h"
#include "playermall.h"
#include "titlemanager.h"
#include "global_controller.h"

struct gnpc;
struct gmatter;
struct gplayer;
struct battle_ground_param;
struct trick_battle_param;

class gplayer_imp;
#include "objmanager.h"

class public_quest_manager;

struct world_pos
{
	int tag;
	A3DVECTOR pos;
};

struct world_limit
{
	bool nofly;
	bool nothrow;
	bool clearap;
	bool allowroot;
	bool savepoint;
	bool nomount;
	bool gmfree;
	bool noduel;
	bool nobind;
	bool ctrlid_open_instance;
	bool height_limit;
	bool lowjump;
	bool common_data_notify;
};

struct world_param
{
	bool double_exp;//实际倍率由_double_exp_factor控制
	bool forbid_trade;
	bool forbid_faction;
	bool forbid_mail;
	bool forbid_auction;
	bool double_money;
	bool double_drop;
	bool double_sp;
	bool forbid_cash_trade;
	bool pve_mode;
};

//双倍打卡时间控制
struct rest_time_ctrl
{
	struct 
	{
		int min;
		int hour;
		int day; 		//day in week
	}clear_time;
	int first_rest_time;		//sec
	int rest_period;		//rest period, hour
	int rest_time_unit;		//sec
	int max_rest_time;		//sec
};

struct MSG;
struct gplayer;
class world;
class gplayer_imp;
class world_manager;
class world_message_handler
{
public:
	world_message_handler() {}
	virtual ~world_message_handler(){}
	virtual int RecvExternMessage(int msg_tag,const MSG & msg) = 0;
	virtual int HandleMessage(world * pPlane,const MSG& msg);
	virtual void OnPlayerComeIn(world * pPlane,gplayer_imp * pImp,int src_tag, const A3DVECTOR & source_pos) {}
};

class world_manager
{
protected:
	static CTerrain _terrain;
	static itemdataman _dataman;
	static path_manager _pathman;
	static int _world_index;
	static XID _server_xid;
	static world_manager * _manager_instance;
	static size_t _player_max_count;
	static size_t _npc_max_count;
	static size_t _matter_max_count;
	static int _world_tag;	//世界的tag， 表示是哪个位面，用于区别多个大世界和副本
	static world_limit _world_limit;
	static int _region_file_tag;		//区域文件的标签
	static int _precinct_file_tag;		//回城文件的标签
	static world_pos _save_point;		//可能存在的存盘点
	static float _max_mob_sight_range;	//区域内最大的视野
	static rest_time_ctrl _rest_ctrl;	//双倍打卡时间的参数控制
	static world_param _world_param;
	static ai_trigger::manager _trigger_man;
	static int _npc_idle_heartbeat;
	static netgame::mall _player_mall;
	static netgame::touchshop _touch_shop;
	static int _lua_data_version;
	static float _height_limit;
	static int _pvp_type;
	static public_quest_manager _public_quest_man;	
	static float _double_exp_factor;
	static title_manager _title_man;
	static GlobalController _global_controller;
protected:
//公开的管理器
	struct Insertor
	{
		static int push_back(std::vector<gnpc*> & list, gnpc * pNPC) 
		{ 
#ifdef __TEST_PERFORMANCE__		
			list.push_back(pNPC);
			return 0;
#else
			if(pNPC->idle_timer > 0)
			{
				list.push_back(pNPC);
				return 0;
			}
			else
			{
				if((--(pNPC->idle_timer_count)) <= 0)
				{
					pNPC->idle_timer_count = pNPC->npc_idle_heartbeat?pNPC->npc_idle_heartbeat:_npc_idle_heartbeat;
					list.push_back(pNPC);
				}
				return 1;
			}
#endif
		}
		template <typename T>
		static int push_back(std::vector<T*> &list, T *obj)
		{
			list.push_back(obj);
			return 0;
		}
	};

	obj_manager<gnpc   ,TICK_PER_SEC      ,Insertor> w_npc_man;
	obj_manager<gmatter,TICK_PER_SEC * MATTER_HEARTBEAT_SEC,Insertor> w_matter_man;
	obj_manager<gplayer,TICK_PER_SEC      ,Insertor> w_player_man;

	abase::hash_map<int, A3DVECTOR> w_service_npc_list;
	abase::hash_map<int, A3DVECTOR> w_normal_mobs_list;
public:
	struct player_cid
	{
		int cid[3];
		player_cid()
		{
			cid[0] = cid[1] = cid[2] = -1;
		}
		bool Init(const char * str);
	};
public:
	static CTerrain & GetTerrain() { return _terrain;}
	static itemdataman & GetDataMan() { return _dataman;}
	static path_manager& GetPathMan() { return _pathman;}
	static int GetWorldIndex() { return _world_index;}
	static const XID & GetServerID() { return _server_xid;}
	static void  SetWorldIndex(int world_index);
	static bool InitQuestSystem(const char * path,const char *path2);
	static bool InitNPCTemplate();
	static world_manager * GetInstance() { return _manager_instance;}
	static size_t GetMaxPlayerCount() { return _player_max_count;}
	static size_t GetMaxNPCCount() { return _npc_max_count;}
	static size_t GetMaxMatterCount() { return _matter_max_count;}
	static int GetWorldTag() { return _world_tag;}
	static const world_limit & GetWorldLimit() { return _world_limit;}
	static int GetRegionTag(){ return _region_file_tag;};
	static int GetPrecinctTag(){ return _precinct_file_tag;};
	static world_param & GetWorldParam() { return _world_param;}

	static std::vector<int> _instance_tag_list;	//包含了所有副本的tag 不包括公共副本
	static bool InitTagList();
	static bool InitWorldLimit(const char * servername);
	static bool InitWallowParam();
	static const world_pos & GetSavePoint() { return _save_point;}
	static float GetMaxMobSightRange() { return _max_mob_sight_range;}
	static void CalcRestTime(int & last_time, int & rest_pool_cur, int &rest_pool_cap,int mafia_id,
				 int & mafia_rest_cap, int & mafia_last_time);
	static ai_trigger::manager & GetTriggerMan() { return _trigger_man;}
	static bool IsRareItem(int item_id);
	static netgame::mall & GetPlayerMall() { return _player_mall;}
	static netgame::touchshop &GetTouchShop() { return _touch_shop;}
	static int GetLuaVersion() {return _lua_data_version;}
	static float GetHeightLimit() { return _height_limit;}
	static int  GetPVPType() { return _pvp_type;}
	static public_quest_manager & GetPublicQuestMan() { return _public_quest_man;}
	static float GetDoubleExpFactor() { return _double_exp_factor; }
	static void SetDoubleExpFactor(float f) { _double_exp_factor = f; }
	static title_manager& GetTitleMan() { return _title_man; }
	static GlobalController & GetGlobalController(){ return _global_controller; }
protected:
	static void LoadRareItemList(const char * file);
	static bool LoadLuaVersion(const char * file);
	static void SetWorldTag(int tag ) {_world_tag = tag;}
	int InitBase(const char * section);
protected:
	typedef abase::hashtab<int,int,abase::_hash_function,abase::fast_alloc<> >	query_map;//用户的查询表
	world_message_handler * _message_handler;
	MsgIOManager 		_ioman;		//和其他逻辑服务器的连接器
	int			_psvr_lock;	//所有玩家的锁
	query_map 		_psvr_map; 	//所有玩家所在的服务器的列表
public:
	static int FirstStepInit();
	bool GetServiceNPCPos(int id, A3DVECTOR & pos)
	{
		abase::hash_map<int, A3DVECTOR>::iterator it = w_service_npc_list.find(id);
		if(it == w_service_npc_list.end())
		{
			return false;
		}
		else
		{
			pos = it->second;
			return true;
		}
	}

	bool GetMobNPCPos(int id, A3DVECTOR & pos)
	{
		abase::hash_map<int, A3DVECTOR>::iterator it = w_normal_mobs_list.find(id);
		if(it == w_normal_mobs_list.end())
		{
			return false;
		}
		else
		{
			pos = it->second;
			return true;
		}
	}
	
	world_manager():_message_handler(0),_psvr_lock(0),_psvr_map(MAX_PLAYER_IN_WORLD)
	{}

	virtual ~world_manager() 
	{
		if(_message_handler) delete _message_handler;
	}

	int PlaneSwitch(gplayer_imp * pImp,const A3DVECTOR & pos,int tag,const instance_key & key, size_t fee);
	bool InitTerrain(std::string base_path, std::string section,const rect & rt);
public:
	inline gnpc 	*AllocNPC()
	{
		return w_npc_man.Alloc();
	}
	inline void 	FreeNPC(gnpc* pNPC)
	{
		w_npc_man.Free(pNPC);
	}

	inline gmatter *AllocMatter()
	{
		return w_matter_man.Alloc();
	}
	inline void 	FreeMatter(gmatter *pMatter)
	{
		return w_matter_man.Free(pMatter);
	}

	inline gplayer *AllocPlayer()
	{
		return w_player_man.Alloc();
	}
	inline void 	FreePlayer(gplayer * pPlayer)
	{
		return w_player_man.Free(pPlayer);
	}

	inline int GetPlayerAlloced()
	{
		return w_player_man.GetAllocedCount();
	}
	inline void InsertPlayerToMan(gplayer *pPlayer) 
	{ 
		w_player_man.Insert(pPlayer);
	}
	inline void RemovePlayerToMan(gplayer *pPlayer) 
	{ 	
		w_player_man.Remove(pPlayer);
	}

	inline void InsertNPCToMan(gnpc * pNPC)
	{
		w_npc_man.Insert(pNPC);
	}

	inline void RemoveNPCFromMan(gnpc * pNPC)
	{
		w_npc_man.Remove(pNPC);
	}

	inline void InsertMatterToMan(gmatter * pMatter)
	{
		w_matter_man.Insert(pMatter);
	}

	inline void RemoveMatterFromMan(gmatter * pMatter)
	{
		w_matter_man.Remove(pMatter);
	}

	inline gmatter * GetMatterPool() const  { return w_matter_man.GetPool();}
	inline gplayer*  GetPlayerPool() const   { return w_player_man.GetPool();}
	inline gnpc* 	 GetNPCPool() const   { return w_npc_man.GetPool();}
	inline gmatter * GetMatterByIndex(size_t index) const  { return w_matter_man.GetByIndex(index);}
	inline gplayer*  GetPlayerByIndex(size_t index) const   {return w_player_man.GetByIndex(index);}
	inline gnpc* 	 GetNPCByIndex(size_t index) const   { return w_npc_man.GetByIndex(index);}
	inline size_t GetPlayerIndex(gplayer *pPlayer)  const  { return w_player_man.GetIndex(pPlayer);}
	inline size_t GetMatterIndex(gmatter *pMatter)  const  { return w_matter_man.GetIndex(pMatter);}
	inline size_t GetNPCIndex(gnpc *pNPC)  const  { return w_npc_man.GetIndex(pNPC);}
	inline bool CheckPlayerDropCondition()
	{
		size_t cap = w_matter_man.GetCapacity();
		size_t count = w_matter_man.GetAllocedCount();
		return (cap - count) >= (cap >> 2);
	}

public:	
	void Init();
	virtual void Heartbeat();	//一秒20次的心跳
	virtual void RestartProcess() = 0;
	virtual void ShutDown();
	virtual bool InitNetIO(const char * servername) = 0;
	virtual void GetPlayerCid(player_cid & cid) = 0;
	virtual bool CompareInsKey(const instance_key & key, const instance_hash_key & hkey) { return true;}
	virtual bool CheckKeyInvalid(const instance_key & key,const instance_hash_key &cur_key) {return true;}
	virtual int GetPlayerLimitPerInstance(){ return 0; }
	virtual int GetEffectPlayerPerInstance(){ return 0; }
	virtual bool IsUniqueWorld() = 0;
	virtual bool TriggerSpawn(int sid) {return false;}
	virtual bool ClearSpawn(int sid) { return false;}
	virtual float GetHeightAt(float x, float z);
	virtual bool InitTerrain(const TERRAINCONFIG & config,float xmin, float zmin, float xmax, float zmax);
	virtual world_message_handler * CreateMessageHandler() = 0;
public:
//世界管理
	virtual gplayer* FindPlayer(int uid, int & world_index) = 0;
	virtual int GetServerNear(const A3DVECTOR & pos) const = 0;	//返回在大世界中符合的服务器(附近)
	virtual int GetServerGlobal(const A3DVECTOR & pos) const = 0;	//返回在大世界中符合的服务器
	virtual world * GetWorldByIndex(size_t index) = 0;
	virtual size_t GetWorldCapacity() = 0;
	virtual int GetOnlineUserNumber() { return 0;}
	virtual void HandleSwitchRequest(int lid,int uid, int sid,int source, const instance_key & key) = 0;
	virtual void PlayerLeaveThisWorld(int plane_index, int useid){}
	virtual void GetLogoutPos(gplayer_imp * pImp, int & world_tag ,A3DVECTOR & pos) = 0;
	virtual void SwitchServerCancel(int link_id,int user_id, int localsid) = 0;
	virtual void UserLogin(int cs_index,int cs_sid,int uid,const void * auth_data, size_t auth_size) = 0;
	virtual void FactionLogin(const instance_hash_key &hkey,const void * buf, size_t size) {}
	virtual bool CreateBattleGround(const battle_ground_param &) { return false;} //收到要求创建战场的协议
	virtual bool GetTownPosition(gplayer_imp *pImp, const A3DVECTOR &opos, A3DVECTOR &pos, int & tag);
	virtual void RecordTownPos(const A3DVECTOR &pos,int faction) {}
	virtual void RecordMob(int type, int tid, const A3DVECTOR &pos,int faction,int cnt); //type: 0标志性建筑 1:npc,2:mob
	virtual void OnDeliveryConnected() {}
	virtual int OnMobDeath(world * pPlane, int faction,  int tid) { return 0;}

	virtual void HomeInitWorld(int hwid, int rows, int cols) {}
	virtual void HomeRecvTerrain(int tid, int hid, const void *buffer, size_t size, bool use_data) {}
	virtual void HomeEditBegin(int hid, int roleid) {}
	virtual void HomeEditEnd(int hid, int roleid, const A3DVECTOR & pos) {}
	virtual bool IsHomeServer() { return false;}
	virtual void AddPlayerAlignmentNode(gplayer *pPlayer,int alignment) {}
	virtual void DelPlayerAlignmentNode(gplayer *pPlayer,int alignment) {}
	virtual void SendPlayerAlignmentChat(int alignment,const void* buf,size_t size,int channel,const void* data,size_t dsize,int id,int level) {}
	virtual bool CreateTrickBattle(const trick_battle_param&) { return false; }
public:
//消息处理
	virtual int  SendRemotePlayerMsg(int uid, const MSG & msg) = 0;
	virtual void SendRemoteMessage(int id, const MSG & msg) = 0;
	virtual int  BroadcastSvrMessage(const rect & rt,const MSG & message,float extend_size) = 0;
	virtual void PostMessage(world * plane, const MSG & msg) = 0;
	virtual void PostMessage(world * plane, const MSG & msg,int latancy) = 0;
	virtual void PostMessage(world * plane, const XID * first, const XID * last, const MSG & msg) = 0;
	virtual void PostPlayerMessage(world * plane, int * player_list, size_t count, const MSG & msg) = 0;
	virtual void PostMultiMessage(world * plane,abase::vector<gobject*,abase::fast_alloc<> > &list, const MSG & msg) = 0;

public:
	inline MsgIOManager & GetIOMan() { return _ioman;}
	inline int ReceiveMessage(int msg_tag,const MSG & message)
	{
		return _message_handler->RecvExternMessage(msg_tag,message);
	}

	inline int HandleWorldMessage(world * pPlane, const MSG & message)
	{
		return _message_handler->HandleMessage(pPlane,message);
	}
	inline int GetPlayerServerIdx(int uid)
	{
		int rst;
		{
			mutex_spinlock(&_psvr_lock);
			int * pTmp = _psvr_map.nGet(uid);
			rst = pTmp?*pTmp:-1;
			mutex_spinunlock(&_psvr_lock);
		}
		return rst;
	}

	inline void SetPlayerServerIdx(int uid, int svr)
	{
		spin_autolock alock(_psvr_lock);
		_psvr_map.find_or_insert(uid,svr) = svr;
	}

	inline void RemovePlayerServerIdx(int uid)
	{
		spin_autolock alock(_psvr_lock);
		_psvr_map.erase(uid);
	}

	inline void BatchSetPlayerServer(int * pdata,size_t size, size_t step)
	{
		spin_autolock alock(_psvr_lock);
		for(size_t i = 0; i < size; i ++,pdata =(int*)(((char*)pdata)+step) )
		{
			_psvr_map.find_or_insert(*pdata,*(pdata+1)) = *(pdata+1);
		}
	}
};

#endif

