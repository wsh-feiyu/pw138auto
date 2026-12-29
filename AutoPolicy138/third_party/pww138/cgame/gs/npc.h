#ifndef __ONLINEGAME_GS_NPC_H__
#define __ONLINEGAME_GS_NPC_H__

#include "aggrolist.h"
#include "actobject.h"
#include <common/types.h>
#include <hashmap.h>

struct aggro_param;
struct ai_param;
class world;
class gnpc_dispatcher : public  dispatcher
{
public:
DECLARE_SUBSTANCE(gnpc_dispatcher);

public:
	virtual ~gnpc_dispatcher(){}
	virtual void begin_transfer(){}
	virtual void end_transfer(){}
	virtual void enter_slice(slice * ,const A3DVECTOR &pos);
	virtual void leave_slice(slice * ,const A3DVECTOR &pos);
	virtual void get_base_info() { }	//NPC不会自己取得自己的信息，所以无效
	virtual void enter_world();
	virtual void leave_world() { }		//要告诉其他人自己离开了
	virtual void move(const A3DVECTOR & target, int cost_time,int speed,unsigned char move_mode);
	virtual void stop_move(const A3DVECTOR & target, unsigned short speed,unsigned char dir,unsigned char move_mode);
	virtual void notify_move(const A3DVECTOR &oldpos, const A3DVECTOR & newpos) {}
	virtual void on_death(const XID & ,bool);
	virtual void disappear();
	virtual void notify_root(unsigned char type);
	virtual void dodge_attack(const XID &attacker, int skill_id, const attacker_info_t & ainfo, int at_state,char speed,bool orange);
	virtual void be_damaged(const XID & id, int skill_id, const attacker_info_t & ainfo,int damage,int dura_index,int at_state,char speed, bool orange);
	virtual void be_hurt(const XID & id, const attacker_info_t &,int damage,bool invader);
	virtual void query_info00(const XID & target, int cs_index,int sid);
	virtual void cast_skill(const XID & target, int skill,unsigned short time, unsigned char level);
	virtual void skill_interrupt(char reason);
	virtual void takeoff();
	virtual void landing();
	virtual void query_info_1(int uid,int cs_index, int cs_sid);
	virtual void send_turrent_leader(int id);
	virtual void level_up();
	virtual void appear_to_spec(int invisible_degree);
	virtual void disappear_to_spec(int invisible_degree);
	virtual void on_inc_invisible(int pre_invisible_degree,int cur_invisible_degree);
	virtual void on_dec_invisible(int pre_invisible_degree,int cur_invisible_degree);
	virtual void notify_move_pos(const A3DVECTOR & pos, unsigned char move_mode, int time);
	virtual void change_bodysize(bool isChange,float ratio);	
public:
	virtual bool Save(archive & ar) { return true;}
	virtual bool Load(archive & ar) { return true;}
protected:
};


class gnpc_ai;
class gnpc_imp;
class gnpc_controller : public controller
{
protected:
	friend class gnpc_imp;
	int 		_svr_belong;			//NPC属于哪个服务器，对于自由转移的NPC，这个值是-1
	int 		_extern_svr;			//当前NPC处于哪个外部服务器，在本机的话，值为-1
	gnpc_ai * 	_ai_core;
	int MH_MOVEOUT(world * pPlane, const MSG & msg);
	inline gnpc * GetParent()
	{
		return (gnpc*)_imp->_parent;
	}
public:
	int		_cry_for_help_timestamp;	//用于验证是否发送求救消息的时间戳
	float		_ignore_range;			//超过这个距离，npc就将目标的仇恨消除
	
public:
DECLARE_SUBSTANCE(gnpc_controller);
	gnpc_controller();
	virtual ~gnpc_controller();
	virtual void Init(gobject_imp * imp);
public:
//	virtual int DispatchControllerMessage(world * pPlane, const MSG & msg);
	virtual int MessageHandler(world * pPlane, const MSG & msg);
	virtual int CommandHandler(int cmd_type,const void * buf, size_t size);
	virtual int MoveBetweenSlice(gobject *obj,slice * src, slice * dest);
	virtual void Release(bool free_parent = true);
	virtual void SwitchSvr(int dest,const A3DVECTOR &oldpos,const A3DVECTOR & newpos,const instance_key *switch_key);
	void DoSwitch();
	virtual bool Save(archive & ar);
	virtual bool Load(archive & ar);
	virtual void OnHeartbeat(size_t tick);
	virtual void OnDeath(const XID & attacker);
	virtual void Reborn();
	virtual void NPCSessionStart(int task_id, int session_id);
	virtual void NPCSessionEnd(int task_id,int session_id, int retcode);
	virtual void NPCSessionUpdateChaseInfo(int task_id,const void * buf ,size_t size);

	void CryForHelp(const XID & attacker,int faction_ask_help,float sight_range);
	void TryCryForHelp(const XID & attacker);
	void AddAggro(const XID & who, int rage);
	void RmvAggro(const XID & who);
	void RmvAggro(const XID & who, int rage);
	void RmvAggro(const XID & src, const XID & dest, float ratio);
	void BeTaunted(const XID & who, int rage);
	int GetFactionAskHelp();
	void SetLifeTime(int life);
	//void SetDieWithLeader(bool val);
	void SetDieWithWho(char val);
	
public:
	bool CreateAI(const aggro_param & aggp, const ai_param & aip);
	gnpc_ai * GetAI() { return _ai_core;}
	void ReleaseAI();
	gactive_imp * GetImpl() { return (gactive_imp *) _imp;}
	
	template <typename IDTYPE>
	void RefreshAggroTimer(const IDTYPE & target)
	{
		if(_ai_core) _ai_core->RefreshAggroTimer(target);
	}

	template <typename BOOLTYPE>
	void SetIdleMode(BOOLTYPE isIdle)
	{
		if(_ai_core) _ai_core->SetIdleMode(isIdle);
	}
	
	template <typename INTTYPE>
	void SetSealMode(INTTYPE seal_flag)
	{
		if(_ai_core) _ai_core->SetSealMode(seal_flag);
	}

	bool CanNotMoveStrategy();
	
	void SetFastRegen(bool b);

protected:
	int user_move(const void * buf, size_t size);
	inline void ActiveCombatState(bool state)
	{
		((gactive_imp*)_imp)->ActiveCombatState(state);
	}

};

class gnpc_notify : public abase::ASmallObject 
{
public:
	virtual ~gnpc_notify (){}
	virtual void OnDeath(gnpc_imp * imp){}
	virtual void OnMove(gnpc_imp * imp){}
	virtual void OnHeartbeat(gnpc_imp * impl,size_t tick){}
	virtual void OnDisappear(gnpc_imp * imp){}
	virtual void ForwardFirstAggro(gnpc_imp * imp, const XID & id, int rage) {}
	virtual int MoveOutHeartbeat(gnpc_imp * impl,int tick){ return 0;}
	virtual void OnUpdate(gnpc_imp * impl) {} 
};

class npc_spawner;
class gnpc_imp : public gactive_imp
{
protected:
	struct hurt_entry
	{
		int team_id;
		int team_seq;
		int damage;
		int level;
		int wallow_level;
		hurt_entry():team_id(-1),team_seq(0),damage(0),level(1){}
	};

	friend class gnpc_controller;
	friend class gnpc_dispatcher;
	gnpc_notify *_native_notify;		//通知原生对象的结构
	int _npc_state;				//NPC的状态
	typedef abase::hash_map<XID,hurt_entry,XID_HashFunc, abase::fast_alloc<> > DAMAGE_MAP;
	DAMAGE_MAP _dmg_list;
	XID 	   _first_attacker;		//第一个攻击自己的人

	int 	_home_id;			//从属的家园ID 0为无家园
public:
	A3DVECTOR _birth_place;
	npc_spawner * 	_spawner;
	float _money_scale;
	float _drop_rate;
	int _native_server;			//原生对象的所在地
	XID _leader_id;				//leader的id
	XID _target_id;				//策略中使用的目标，用于该npc跟随对象和死亡跟随
	int _damage_delay;
	char _inhabit_type;			//栖息地
	char _inhabit_mode;			//栖息地模式 
	char _after_death;			//死亡后续
	char _birth_dir;			//出生时的面朝方向
	int  _corpse_delay;			//死亡时延迟时间
	int  _petegg_id;			//如果能驯服，驯服的宠物蛋ID
	char _knocked_back;			//被击退的标志
	char _fast_regen;
	char _regen_spawn;			//用重新生成的方式来进行 reborn
	char _drop_no_protected;		//掉落不保护
	int _no_accept_player_buff;
	int _change_attacker_pk_status;// 改变攻击者PK状态.0（否）、1（攻击变白名）、2（攻击变粉名）、3（攻击变红名）
	int _fixed_direction;	
	bool _collision_actived;
	
	template <int>
	inline char GetMoveModeByInhabitType()
	{
		//临时版
		static char mode[] = { 0,C2S::MOVE_MASK_SKY, C2S::MOVE_MASK_WATER,C2S::MOVE_MODE_RUN, 0,0,0,};
			return mode[(size_t)_inhabit_mode];
	}
	void SetInhabitMode(char inhabit_mode);

	inline bool TestKnockBackFlag()
	{
		return _knocked_back;
	}

	inline void SetHomeID(int id)
	{
		_home_id = id;
	}

	inline int GetHomeID()
	{
		return _home_id;
	}

	void SetFastRegen(bool b);

	void ActiveCollision(bool active);

DECLARE_SUBSTANCE(gnpc_imp);
public:
	enum
	{
		NPC_STATE_NORMAL,
		NPC_STATE_WAITING_SWITCH,
		NPC_STATE_MOVEOUT,		//原生NPC已经转移到外部
		NPC_STATE_SPAWNING,		//在生成器中
	};
	int GetState() { return _npc_state;}
	void ClearDamageList()
	{
		_dmg_list.clear();
		_dmg_list.resize(20);
		_first_attacker.type = -1;
		_first_attacker.id = -1;
	}

public:
	gnpc_imp();
	~gnpc_imp();
	virtual void Init(world * pPlane,gobject*parent);
	virtual int MessageHandler(world * pPlane ,const MSG & msg);
	virtual int ZombieMessageHandler(world * pPlane ,const MSG & msg); 
	virtual int DispatchMessage(world * pPlane ,const MSG & msg);
	virtual int DoAttack(const XID & target,char force_attack);
	

	void ForwardFirstAggro(const XID & id,int rage);
	int GetNPCID() { return ((gnpc*)_parent)->tid; }
//	virtual void SwitchSvr(int dest,const A3DVECTOR &oldpos,const A3DVECTOR & newpos);

//	void SendInfo00(const XID & target);
	//void SetDieWithLeader(bool val) { ((gnpc_controller*)_commander)->SetDieWithLeader(val);}
	void SetDieWithWho(char val) { ((gnpc_controller*)_commander)->SetDieWithWho(val);}

	virtual bool Save(archive & ar);
	virtual bool Load(archive & ar);
	virtual void OnHeartbeat(size_t tick);
	virtual void SendDataToSubscibeList();
	virtual void KnockBack(const XID & target, const A3DVECTOR & source, float distance, int time=0, int stun_time = 0);
    virtual void ComeHere(const XID& performer,const A3DVECTOR & performer_pos,int move,bool sendback);
	virtual void SendTeamDataToSubscibeList();
	virtual void Reborn();
	virtual bool StepMove(const A3DVECTOR &offset);
	virtual bool CanMove();
	virtual void SetIdleMode(bool sleep, bool stun);
	virtual void SetSealMode(bool silent,bool root);
	virtual void SetCombatState();
	virtual void AddNPCAggro(const XID & who, int rage);
	virtual void RmvNPCAggro(const XID & who);
	virtual void RmvNPCAggro(const XID & who, int rage);
	virtual void RmvNPCAggro(const XID & src, const XID & dest, float ratio);
	virtual void BeTaunted(const XID & who, int rage);
	virtual int GetMonsterFaction();
	virtual int GetFactionAskHelp();
	virtual void SetLifeTime(int life);
	virtual void SetHomeTid(int tid) {}
	virtual int  GetHomeTid() { return 0;}
	virtual void PetRelocatePos(bool is_disappear);
	virtual int SummonMonster(int mod_id, int count, const XID& target, int target_distance, int remain_time, char die_withwho, int path_id);	
	virtual int OI_GetPetEggID();
	virtual void OI_TransferPetEgg(const XID & who, int pet_egg);
	virtual void OI_Disappear();
	
	//cy
	virtual void IncAntiInvisibleActive(int val);
	virtual void DecAntiInvisibleActive(int val);
	virtual void SetInvisible(int val);
	virtual void ClearInvisible();
	virtual bool PetGetNearestTeammate(float range, XID & target){ return false; }
	virtual const XID & GetLeaderID(){ return _leader_id; }
protected:
	virtual void DispatchExp(XID & owner, int &team,int &team_seq, int &own_level, XID & task_owner, int & max_wallow_level);
	void DropItem(const XID & owner, int owner_level, int team_id,int team_seq,int wallow_level);
	void DropItemFromData(const XID & owner, int owner_level, int team_id,int team_seq, int wallow_level);
	bool DropItemFromGlobal(const XID & owner, int owner_level, int team_id, int team_seq,int wallow_level);//返回是否继续掉落
	void  AddHurtEntry(const XID & attacker, int damage, int team,int seq,int level,int );
	void  LifeExhaust();
	void AddAggroEntry(const XID & who , int faction, int level, int rage, size_t speed);

	gnpc_imp * TransformMob(int target_id);

private:
	virtual void OnDamage(const XID & attacker,int skill_id, const attacker_info_t&info,int damage,int at_state,char speed,bool orange);
	virtual void OnHurt(const XID & attacker,const attacker_info_t&info,int damage,bool invader);
	
	virtual void OnDeath(const XID & lastattack,bool is_invader,int attacker_mafia_id);
	virtual void OnAttacked(world *pPlane,const MSG & msg, attack_msg * attack, damage_entry & dmg,bool is_hit);

	virtual void AdjustDamage(const MSG & msg, attack_msg * attack,damage_entry &dmg,float & damage_adjust);
	virtual bool CheckInvader(world * pPlane, const XID & source);
	virtual void AdjustCritDamage(const MSG & msg, attack_msg * attack, damage_entry &dmg, int & at_state, float & damage_adjust);

};




#endif

/*
	AI policy
	Aggro Policy

**/

