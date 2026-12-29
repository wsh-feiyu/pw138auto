#ifndef __ONLINEGAME_GS_PLAYER_IMP_H__
#define __ONLINEGAME_GS_PLAYER_IMP_H__

#include "player.h"
#include "actobject.h"
#include "item_list.h"
#include "playerteam.h"
#include "playerinvade.h"
#include "playertrashbox.h"
#include <db_if.h>
#include <gsp_if.h>
#include "playerstall.h"
#include "cooldown.h"
#include "breath_ctrl.h"
#include "petman.h"
#include "playerduel.h"
#include "playerbind.h"
#include "playermisc.h"
#include "playerlimit.h"
#include "touchtrade.h"
#include "playertitle.h"

struct MSG;
struct attack_msg;
struct enchant_msg;
struct pet_leader_prop;

class gplayer_dispatcher : public  dispatcher
{
protected:
	packet_wrapper _mw;
	packet_wrapper _nw;
	packet_wrapper _pw;
	packet_wrapper _self;
	packet_wrapper _tbuf;
	link_sid       _header;
	abase::vector<int,abase::fast_alloc<> > _leave_list;		//保存离开时不再看到的对象ID
public:
	DECLARE_SUBSTANCE(gplayer_dispatcher);
public:
	bool Save(archive & ar)
	{
		ar << _header;
		return true;
	}
	bool Load(archive & ar)
	{
		ar >> _header;
		return true;
	}
	gplayer_dispatcher()
	{}
	virtual void init(gobject_imp * imp)
	{
		dispatcher::init(imp);
		gplayer * pPlayer = (gplayer*)imp->_parent;
		make_link_sid(pPlayer,_header);
	}
	virtual ~gplayer_dispatcher(){}
	virtual void begin_transfer();
	virtual void end_transfer();
	virtual void enter_slice(slice * ,const A3DVECTOR &pos);
	virtual void leave_slice(slice * ,const A3DVECTOR &pos);
	virtual void notify_pos(const A3DVECTOR & pos);
	virtual void get_base_info();
	virtual void enter_world();	//cache
	virtual void leave_world();
	virtual void appear();
	virtual void move(const A3DVECTOR & target, int cost_time,int speed,unsigned char move_mode);
	virtual void stop_move(const A3DVECTOR & target, unsigned short speed,unsigned char dir,unsigned char move_mmode);
	virtual void notify_move(const A3DVECTOR &oldpos, const A3DVECTOR & newpos);
	virtual void be_damaged(const XID & id,int skill_id, const attacker_info_t &,int damage,int dura_index,int at_state,char speed,bool orange);
	virtual void dodge_attack(const XID &attacker, int skill_id, const attacker_info_t & , int at_state,char speed,bool orange);
	virtual void be_hurt(const XID & id, const attacker_info_t & ,int damage,bool invader);

	virtual void equipment_damaged(int index);
	virtual void start_attack(const XID &);
	virtual void attack_once(unsigned char dec_amount);
	virtual void stop_attack(int flag);
	virtual void on_death(const XID &,bool);
	virtual void error_message(int msg);
	virtual void resurrect(int);
	virtual void disappear();
	virtual void pickup_money(int);
	virtual void pickup_item(int type, int amount,int slot_amount, int where,int index);
	virtual void purchase_item(int type, size_t money, int amount,int slot_amount, int where,int index);
	virtual	void query_info00(const XID & target, int cs_index,int sid);
	virtual void query_info00();
	virtual void receive_exp(int exp,int sp);
	virtual void level_up();
	virtual void unselect();
	virtual void self_item_empty_info(int where,int index);
	virtual void self_item_info(int where,int index,item_data & data,unsigned short crc);
	virtual void self_inventory_data(int where,unsigned char inv_size,const void * data, size_t len);
	virtual void self_inventory_detail_data(int where,unsigned char inv_size,const void * data, size_t len);
	virtual void exchange_inventory_item(size_t idx1,size_t idx2);
	virtual void move_inventory_item(size_t src,size_t dest,size_t count);
	virtual void player_drop_item(size_t where, size_t index,int type,size_t count, unsigned char drop_type);
	virtual void exchange_equipment_item(size_t index1,size_t index2);
	virtual void equip_item(size_t index_inv,size_t index_equip,int count_inv,int count_equip);
	virtual void move_equipment_item(size_t index_inv,size_t index_equip, size_t count);
	virtual void self_get_property(size_t status_point, const extend_prop & prop,int crit_rate,int penetration,int resilience,int invisible_degree,int anti_invisible_degree, int attack_level, int defense_level, int armor_pierce, int magic_pierce, int crit_damage_percent, int hp_gen, int mp_gen, int gp_gen, int exp_gen, int sp_gen, int durability_dec, int debuff_attack, int debuff_dodge);
	virtual void set_status_point(size_t vit, size_t eng, size_t str, size_t agi, size_t remain);
	virtual void player_select_target(int id);
	virtual void get_extprop_base();
	virtual void get_extprop_move();
	virtual void get_extprop_attack();
	virtual void get_extprop_defense();
	virtual void player_reject_invite(const XID & member);
	virtual void leader_invite(const XID & leader,int seq,int pickup_flag);
	virtual void join_team(const XID & leader,int pickup_flag);
	virtual void member_leave(const XID & leader, const XID& member,int type);
	virtual void leave_party(const XID & leader, int type);
	virtual void new_member(const XID & member);
	virtual void leader_cancel_party(const XID & leader);
	virtual void teammate_get_pos(const XID & target,const A3DVECTOR & pos, int tag);
	virtual void send_equipment_info(const XID & target, int cs_index, int sid);
	virtual void equipment_info_changed(unsigned int madd,unsigned int mdel,const void * buf, size_t size);
	virtual void team_member_pickup(const XID & target,int type, int count);
	virtual void npc_greeting(const XID & provider);
	virtual void repair_all(size_t cost);
	virtual void repair(int where,int index,size_t cost);
	virtual void renew();
	virtual void spend_money(size_t cost);
	virtual void get_player_money(size_t amount,size_t capacity);
	virtual void cast_skill(const XID & target, int skill,unsigned short time, unsigned char level);
	virtual void cast_rune_skill(const XID & target, int skill,unsigned short time, unsigned char level);
	virtual void skill_interrupt(char reason);
	virtual void skill_perform();
	virtual void stop_skill();
	virtual void get_skill_data();
	virtual void clear_embedded_chip(unsigned short equip_idx,size_t use_money);
	virtual void cost_skill_point(int sp);
	virtual void learn_skill(int skill, int level);
	virtual void takeoff();
	virtual void landing();
	virtual void flysword_time_capacity(unsigned char where, unsigned char index, int cur_time);
	virtual void obtain_item(int type, int amount,int slot_amount, int where,int index);
	virtual void produce_start(int type, int use_time ,int count);
	virtual void produce_once(int type, int amount,int slot_amount, int where,int index);
	virtual void produce_end();
	virtual void decompose_start(int use_time,int type);
	virtual void decompose_end();
	virtual void get_task_data();
	virtual void send_task_var_data(const void * buf, size_t size);
	virtual void start_use_item(int item_type, int use_time);
	virtual void cancel_use_item();
	virtual void use_item(char where, unsigned char index , int item_type , unsigned short count); //给自己
	virtual void use_item(int item_type); //给他人
	virtual void start_use_item_with_target(int item_type, int use_time,const XID & target);
	virtual void sit_down();
	virtual void stand_up();
	virtual void do_emote(unsigned short emotion);
	virtual void do_emote_restore(unsigned short emotion);
	virtual void do_action(unsigned char action);
	virtual void send_timestamp();
	virtual void notify_root(unsigned char type);
	virtual void dispel_root(unsigned char type);
	virtual void invader_rise();
	virtual void pariah_rise();
	virtual void invader_fade();
	virtual void gather_start(int mine,unsigned char t);
	virtual void gather_stop();
	virtual void trashbox_passwd_changed(bool has_passwd);
	virtual void trashbox_passwd_state(bool has_passwd);
	virtual void trashbox_open();
	virtual void trashbox_close();
	virtual void trashbox_wealth(size_t money);
	virtual void exchange_trashbox_item(int where,size_t idx1, size_t idx2);
	virtual void move_trashbox_item(int where,size_t src, size_t dest, size_t delta);
	virtual void exchange_trashbox_inventory(int where,size_t idx_tra,size_t idx_inv);
	virtual void trash_item_to_inventory(int where,size_t idx_tra, size_t idx_inv, size_t delta);
	virtual void inventory_item_to_trash(int where,size_t idx_inv, size_t idx_tra, size_t delta);
	virtual void exchange_trash_money(int inv_money, int tra_money);
	virtual void set_adv_data(int data1,int data2);
	virtual void clear_adv_data();
	virtual void player_in_team(unsigned char state);
	virtual void send_party_apply(int id);
	virtual void query_info_1(int uid,int cs_index, int cs_sid);
	virtual void concurrent_emote_request(int id, unsigned short action);
	virtual void do_concurrent_emote(int id, unsigned short action);
	virtual void mafia_info_notify();
	virtual void task_deliver_reputaion(int offset,int cur_reputaion);
	virtual void task_deliver_exp(int exp, int sp);
	virtual void task_deliver_money(size_t amount,size_t cur_money);
	virtual void task_deliver_item(int type, int amount,int slot_amount, int where,int index);
	virtual void task_deliver_level2(int level2);
	virtual void task_deliver_diplomacy(int offset,int cur_diplomacy);
	virtual void get_reputation(int reputation);
	virtual void identify_result(char index, char result);
	virtual void change_shape(char shape);
	virtual void enter_sanctuary();
	virtual void leave_sanctuary();
	virtual void begin_personal_market(int market_id,const char *name, size_t len);
	virtual void cancel_personal_market();
	virtual void market_trade_success(int trader);
	virtual void send_market_name(const XID & target, int cs_index, int sid,const char * name ,size_t len);
	virtual void player_start_travel(int  line_no,const A3DVECTOR & dest_pos,float speed,int vehicle);
	virtual void player_complete_travel(int vehicle);
	virtual void gm_toggle_invisible(char tmp);
	virtual void toggle_invincible(char tmp);
	virtual void trace_cur_pos(unsigned short seq);
	virtual void cast_instant_skill(const XID & target, int skill,unsigned char level);
	virtual void cast_rune_instant_skill(const XID & target, int skill,unsigned char level);
	virtual void activate_waypoint(unsigned short waypoint);
	virtual void player_waypoint_list(const unsigned short * buf, size_t count);
	virtual void unlock_inventory_slot(unsigned char where, unsigned short index);
	virtual void team_invite_timeout(int who);
	virtual void enable_pvp_state();
	virtual void disable_pvp_state();
	virtual void player_pvp_cooldown(int cooldown);
	virtual void send_cooldown_data();
	virtual void skill_ability_notify(int id, int ability);
	virtual void personal_market_available();
	virtual void breath_data(int breath, int breath_capacity);
	virtual void stop_dive();
	virtual void trade_away_item(int buyer,short inv_idx,int type, size_t count);
	virtual void player_enable_fashion_mode(char is_enable);
	virtual void player_enable_free_pvp(char is_enable);
	virtual void player_enable_effect(short effect);
	virtual void player_disable_effect(short effect);
	virtual void enable_resurrect_state(float exp_reduce);
	virtual void set_cooldown(int idx, int cooldown);
	virtual void change_team_leader(const XID & old_leader, const XID & new_leader);
	virtual void kickout_instance(char reason, int timeout);
	virtual void begin_cosmetic(unsigned short inv_index);
	virtual void end_cosmetic(unsigned short inv_index);
	virtual void cosmetic_success(unsigned short crc);
	virtual void cast_pos_skill(const A3DVECTOR & pos, int skill,unsigned short time,unsigned char level);
	virtual void change_move_seq(unsigned short seq);
	virtual void server_config_data();
	virtual void active_rush_mode(char is_active);
	virtual void produce_null(int recipe_id);
	virtual void enable_double_exp_time(int mode, int end_time);
	virtual void available_double_exp_time();
	virtual void active_pvp_combat_state(bool is_active);
	virtual void duel_recv_request(const XID &target);
	virtual void duel_reject_request(const XID &target,int reason);
	virtual void duel_prepare(const XID & target, int delay);
	virtual void duel_cancel(const XID & target);
	virtual void duel_start(const XID & who);
	virtual void duel_stop();
	virtual void duel_result(const XID & target, bool is_failed);
	virtual void player_bind_request(const XID & target);
	virtual void player_bind_invite(const XID & target);
	virtual void player_bind_request_reply(const XID & target, int param);
	virtual void player_bind_invite_reply(const XID & target, int param); 
	virtual void player_bind_start(const XID & target);
	virtual void player_bind_stop();
	virtual void player_mounting(int mount_id, char mount_level);
	virtual void send_equip_detail(int cs_indx, int cs_sid, int target, const void * data, size_t size);
	virtual void pariah_duration(int remain_time);

	virtual void gain_pet(int index, const void * buf, size_t size);
	virtual void free_pet(int index, int pet_id);
	virtual void summon_pet(int index, int pet_tid, int pet_id,int life_time);
	virtual void start_pet_operation(int index, int pet_id,int delay,int operation);
	virtual void end_pet_operation();
	virtual void recall_pet(int index, int pet_id);
	virtual void pet_recv_exp(int index, int pet_id, int exp);
	virtual void pet_level_up(int index, int pet_id, int level, int cur_exp);
	virtual void pet_room_capacity(int cap);
	virtual void notify_pet_honor(int index,int honor);
	virtual void notify_pet_hunger(int index, int hunger);
	virtual void enter_battleground(int role,int battle_id, int end_time);
	virtual void battle_result(int result);
	virtual void battle_score(int oscore, int ogoal, int dscore, int dgoal);
	virtual void pet_dead(int index);
	virtual void pet_revive(int index,float hp_factor);
	virtual void pet_hp_notify(int index, float hp_factor, int cur_hp);
	virtual void pet_ai_state(char aggro_state, char stay_state);
	virtual void refine_result(int rst, int degrade);
	virtual void pet_set_cooldown(int index, int cd_index, int msec);
	virtual void player_set_inventory_size(unsigned long size);	
	virtual void player_set_task_condition(bool enable,int task_condition,int time);
	virtual void player_pvp_mode();
	virtual void player_equip_disabled(int mask);
	virtual void get_diplomacy(int dp);
	virtual void faction_relation_notify();
	virtual void get_ghost_courage_point(int gp,int cp);
	virtual void self_alignment_notify(int pa);	
	virtual void player_alignment_changed(int pa);	
	void mafia_trade_start();
	void mafia_trade_end();
	//下面函数是player专属的组队信息传递函数,其他对象暂时没有 所以暂时不是虚函数
	void send_team_data(const XID & leader,size_t team_count,size_t data_count, const player_team::member_entry ** list);
	void send_team_data(const XID & leader,size_t team_count,const player_team::member_entry * list);

	void item_to_money(size_t index, int type,size_t count , size_t price);
	void pickup_money_in_trade(size_t);
	void pickup_item_in_trade(int type, int amount);
	void receive_money_after_trade(size_t);
	void receive_item_after_trade(int type, int amount, int slot_amount, int index);
	void embed_item(size_t chip_idx, size_t equip_idx);
	void object_is_invalid(int id);
	void trashbox_capacity_notify(int where,int cap);
	void send_pet_room(pet_data **,size_t start, size_t end);
	virtual void player_change_spouse(int id);
	virtual void player_wallow_info(int level, int ptime, int light_t, int heavy_t,int msg); 
	virtual void appear_to_spec(int invisible_degree);
	virtual void disappear_to_spec(int invisible_degree);
	virtual void on_inc_invisible(int pre_invisible_degree,int cur_invisible_degree);
	virtual void on_dec_invisible(int pre_invisible_degree,int cur_invisible_degree);
	virtual void on_inc_anti_invisible(int pre_anti_invisible_degree,int cur_anti_invisible_degree);
	virtual void on_dec_anti_invisible(int pre_anti_invisible_degree,int cur_anti_invisible_degree);
	virtual void notify_move_pos(const A3DVECTOR & pos, unsigned char move_mode, int time);
	//通知客户端符文书每日打孔次数变化
	virtual void addonrune_array_punch_num_change();
	virtual void congregate_start(char type, int time);
	virtual void cancel_congregate(char type);
	virtual void reject_congregate(char type, int id);
	virtual void congregate_request(char type, int sponsor, int timeout);
	virtual void forbid_be_selected(bool forbid);
	virtual void set_player_limit(int index, char b);
	virtual void player_knockback(const A3DVECTOR & pos, int time);
	virtual void produce2_item_info(int stime, item_data & data, unsigned short crc); //发送客户端新继承生产产生的物品信息
	virtual void notify_touch_query(int64_t income,int64_t remain,int retcode);
	virtual void notify_touch_cost(int64_t income,int64_t remain,unsigned int cost,unsigned int index,unsigned int lots,int retcode);
	virtual void notify_addup_money(int64_t addupmoney);
	virtual void enchant_end();
	virtual void enchant_upgrade_end();
	virtual void change_bodysize(bool isChange,float ratio);	
	virtual void modify_cooldown(int type,int skill_id,int msec);
	virtual void pet_property(int index, const extend_prop & prop);
	virtual void player_summon_plant_pet(int plant_tid/*模板ID*/, int plant_id/*世界ID*/, int life_time);
	virtual void plant_pet_disappear(int id, char reason);
	virtual void plant_pet_hp_notify(int id, float hp_factor, int cur_hp, float mp_factor, int cur_mp);
	virtual void query_title(int roleid,int count,int ecount, const void * data, size_t data_size, const void *edata, size_t edata_size);
	virtual void notify_curr_title_change(int roleid,unsigned short titleid);
	virtual void notify_title_modify(unsigned short titleid,int expiretime,char flag);
	virtual void use_giftcard_result(int retcode);
	virtual void player_apply_trick_battle(int retcode);
	virtual void player_prepare_trick_battle();
	virtual void enter_trickbattle(int role, int battle_id,int end_time);
	virtual void trickbattle_result(int battle_result);
	virtual void battle_faction_change(int roleid,int old_faction,int new_faction);
    virtual void calc_network_delay(int timestamp);
    virtual void player_pray_distance_change(float pd);
public:
	friend class gplayer_imp;
	virtual void LoadFrom(gplayer_dispatcher * rhs)		//从原有的dispatcher中取得数据
	{
		memcpy(&_header , &rhs->_header,sizeof(_header));
	}
protected:
	void enter_region();
};

class gplayer_controller : public controller
{
protected:
	XID  _cur_target;
	A3DVECTOR _last_pos;
	int  _load_stats;
	short _peep_counter;		//定时发送仇恨广播的定时器
	short _select_counter;		//定期进行查询对象是否存在的计数器
	bool  _debug_command_enable;	//特殊命令是否激活
	char  _banish_counter;
	unsigned short _move_cmd_seq;
	short  _deny_cmd_list[CMD_MAX];
	short  _pickup_counter;
	int    _pickup_timestamp;
	GNET::Privilege * _gm_auth;
	enum 
	{
		MAX_PICKUP_PER_SECOND = 5, //最快每秒捡起五次
		STD_PICKUP_PER_SECOND = 2, //平均每秒捡起二次
	};
private:
	//放在这里禁止子类调用的目的是 禁止子类添加独特的需要保存的数据结构，使得各种结构保存均一致
	virtual bool Save(archive & ar);
	virtual bool Load(archive & ar);


	inline bool CheckBanish()
	{
		_load_stats ++;
		if(_banish_counter >0)
		{
			_load_stats += (_banish_counter >> 2) + 2;
			return false;
		}
		return true;
	}
	
	inline void IncreaseLoadStat(int offset)
	{
		_load_stats += offset;
	}

	inline bool CheckDeny(size_t  type)
	{
		return _deny_cmd_list[type];
	}
public:
	inline const XID & GetCurTarget() { return _cur_target;}
	void SetPrivilege(const void * data, size_t size);
	inline void SetDebugMode(bool is_debug)
	{
		_debug_command_enable = is_debug;
	}
	
	inline bool GetDebugMode()
	{
		return _debug_command_enable;
	}
	virtual bool HasGMPrivilege();
public:
	DECLARE_SUBSTANCE(gplayer_controller);

	gplayer_controller();
	~gplayer_controller();

	virtual void Init(gobject_imp * imp);
	virtual void ReInit();
	
	virtual int GetCurMoveSeq() 
	{ 
		return _move_cmd_seq;
	}

	virtual int GetNextMoveSeq() 
	{ 
		_move_cmd_seq = (_move_cmd_seq + 1 ) & 0xFFFF;
		return _move_cmd_seq;
	}

	virtual void SetNextMoveSeq(int seq) 
	{ 
		_move_cmd_seq = seq;
	}

	virtual int MessageHandler(world * pPlane, const MSG & msg);

	virtual int DebugCommandHandler(int cmd_type,const void * buf, size_t size);
	virtual int GMCommandHandler(int cmd_type,const void * buf, size_t size);
	//各种状态下的命令处理函数
	virtual int UnLockInventoryHandler(int cmd_type,const void * buf, size_t size);
	virtual int CommandHandler(int cmd_type,const void * buf, size_t size);
	virtual int ZombieCommandHandler(int cmd_type,const void * buf, size_t size);
	virtual int SealedCommandHandler(int cmd_type,const void * buf, size_t size);
	virtual int StayInCommandHandler(int cmd_type,const void * buf, size_t size);
	virtual int MarketCommandHandler(int cmd_type,const void * buf, size_t size);
	virtual int TravelCommandHandler(int cmd_type,const void * buf, size_t size);
	virtual int CosmeticCommandHandler(int cmd_type, const void * buf, size_t size);
	virtual int BoundCommandHandler(int cmd_type, const void * buf, size_t size);

	virtual int MoveBetweenSlice(gobject * obj,slice * src, slice * dest);
	virtual void SwitchSvr(int dest, const A3DVECTOR & oldpos,const A3DVECTOR &newpos,const instance_key *switch_key);
	virtual void Release(bool free_parent);	//这个函数会忽视free_parent
	virtual	void OnHeartbeat(size_t tick);
	virtual void DenyCmd(size_t cmd_type);
	virtual void AllowCmd(size_t cmd_type);

	void ResurrectByItem(float exp_reduce);
	void ResurrectInTown(float exp_reduce);
public:
	void OnResurrect();
protected:
	void TryPeepMobs();
	void error_cmd(int msg);
	int cmd_user_move(const void * buf, size_t size);
	int cmd_user_stop_move(const void * buf, size_t size);
	friend class gplayer_imp;
	
public:
	virtual	void LoadFrom(gplayer_controller * rhs)		//从原有的controller中取得数据
	{
		_cur_target = rhs->_cur_target;
		_last_pos = rhs->_last_pos;
		_peep_counter = rhs->_peep_counter;
		_select_counter = rhs->_select_counter;
		_load_stats = rhs->_load_stats;
		_debug_command_enable = rhs->_debug_command_enable;
		_banish_counter = rhs->_banish_counter;
		_move_cmd_seq = rhs->_move_cmd_seq;
		
		memcpy(_deny_cmd_list,rhs->_deny_cmd_list,sizeof(_deny_cmd_list));

		ASSERT(!_gm_auth);
		_gm_auth = rhs->_gm_auth;
		rhs->_gm_auth = NULL;
	}
	
	//内部调用的函数
	template < typename T>
	inline void TrySelect(const T & attacker)
	{
		if(_cur_target.type == -1)
		{
			SelectTarget(attacker.id);
		}
	}

	void UnSelect();
	void SelectTarget(int id,bool force=false);
	void SubscibeConfirm(const XID & who);
};


class player_trade;
class player_stall;
class gplayer_imp : public gactive_imp 
{
protected:
	typedef abase::static_multimap<int, int, abase::fast_alloc<> >  ENEMY_LIST;
	instance_key	_instance_switch_key;	//进行副本转移时使用的key
	item_list 	_inventory;		//物品栏
	item_list	_equipment;		//装备栏
	item_list	_task_inventory;	//任务物品栏
	size_t 		_player_money;		//钱数
	size_t		_money_capacity;	//钱数上限	
	int		_player_state;		//玩家的基本状态
	int		_combat_timer;		//计算最近一次格斗的时间
	int		_reputation;		//声望
	player_team	_team;			//队伍数据
	player_duel	_duel;			//决斗数据
	player_bind	_bind_player;		//玩家间绑定
	player_invade	_invade_ctrl;		//红名粉名控制数据（包含状态的副本）
	player_trade  * _trade_obj;		//交易对象，只有交易状态下生效
	player_stall  * _stall_obj;		//摆摊对象，只有摆摊的时候才生效
	int		_stall_trade_id;	//摆摊次数，用于校验摆摊的正确性
	int		_stall_trade_timer;	//记录上次摆摊的时间戳，必须有差额才能摆摊 不需要再切换中保存
	int		_last_move_mode;	//上一次的移动模式
	ENEMY_LIST _enemy_list;			//敌人列表，即自己处于那些怪物的仇恨度列表头部
	int		_pvp_cooldown;		//pvp冷却时间
	int		_ap_per_hit;		//一次攻击增长的怒气值
	breath_ctrl	_breath;
	phase_control _ph_control;	//检查玩家移动的合法性，解决飞天挂连续跳问题
	struct
	{
		unsigned int mask;
		abase::octets data;
	} _equip_info;				//装备信息 即需要其他人知道的装备类型，供发给客户端显示用

	struct
	{
		XID  id;
		A3DVECTOR pos;			//这个坐标也用于临时保存旅行时的目标点
		int id_mafia;
	} _provider;				//当前给自己提供服务的商人的坐标和id  


	unsigned char _inv_level;		//包裹栏的等级，是变化量 ,这个值决定了包裹栏的数量和金钱的最大上限 
	bool	_is_moved;			//给gnpc_controller使用的_is_moved
	bool	_trash_box_open_flag;		//物品箱打开标志
	bool	_pvp_enable_flag;		//是否开启了PVP标志
	unsigned char _write_counter;		//在本次服务器上写入的次数 目前没什么用
	bool	_kill_by_player;		//是否被玩家杀死的
	bool	_free_pvp_mode;			//是否在竞技场模式  这个在切换服务器时不保存
	bool    _no_cooldown_mode;		//是否无cooldown模式  不存盘 不切换
	unsigned short _eq_change_counter;	//装备更改标志，每次更改装备这个值会加一，如果为0则表示已经写入
	unsigned short _tb_change_counter;	//物品箱写入标志，每次打开箱子会加一，如果为0则表示已经写入

	float	_resurrect_exp_reduce;		//原地复活时减少的exp数目
	int _resurrect_hmp_recover;
	int 	_con_emote_target;		//邀请协同做动作的对象
	int	_pvp_combat_timer;		//是否出于pvp中 以及pvp中的剩余时间(秒)
	unsigned short _con_emote_id;		//邀请协同动作的动作id

	bool	_resurrect_state;		//是否可以原地复活的标志
	unsigned char _logout_pos_flag;		//是否使用特殊坐标登出
	A3DVECTOR _logout_pos;			//登出时使用的坐标
	int	  _logout_tag;			//登出时使用的tag

	A3DVECTOR _last_instance_pos;		//最后一次进入副本后的坐标位置 无需保存
	int	  _last_instance_tag;		//最后一次进入副本后的世界ID   无需保存
	int 	  _last_instance_timestamp;	//最后一次进入副本的时间戳     无需保存
	A3DVECTOR _last_source_instance_pos;	//最后一次进入副本后的坐标位置 无需保存
	int	  _last_source_instance_tag;	//最后一次进入副本后的世界ID   无需保存
	int	  _db_save_error;		//数据存盘错误计数
	int	  _db_timestamp;		//数据库存盘计数，这个很重要
	char	  _username[MAX_USERNAME_LENGTH];	//玩家的名字，最大10个unicode字符
	size_t	  _username_len;		//玩家名字的长度，以字节为单位
	
	int	  _double_exp_timeout;		//双倍经验时间到期时间 最多不能超过多少小时
	int	  _double_exp_mode;		//双倍时间的类型 0 无，1 大卡 2 物品 3 其他
	int	  _rest_counter_time;		//上次计算双倍时间的计时点
	int 	  _rest_time_used;		//本计时周期内已经使用的计时点
	int	  _rest_time_capacity;		//目前可用多少双倍时间
	int	  _mafia_rest_time;		//帮派奖励的双倍时间 这个时间和上面的时间和起来是最终可用的双倍时间
	int	  _mafia_rest_counter_time;	//上次计算帮派奖励的时间点
	int	  _login_timestamp;		//登录时的时间戳
	int	  _played_time;			//本角色已经进行游戏的时间
	int	  _spec_task_reward;		//数据库发奖
	int	  _spec_task_reward_param;	//数据库发奖的参数
	int	  _spec_task_reward_mask;	//新的数据库发奖，是一个mask
	float	  _speed_ctrl_factor;		//限制速度的统计因子，意义是当前最近用过的最大合法速度此值无需存盘
	int	  _duel_target;			//决斗时的目标，传送给宠物使用的
	char _force_attack;			//客户端需告知服务器的玩家PK状态
	int	 _last_login_timestamp; //上次登录的时间戳
	int _addonrune_array_punch_num;	//当天的剩余开孔次数
	int _addonrune_array_next_refresh_time;	//开孔次数下次重置时间
	int _diplomacy_point; //外交值 
	int _ghost_point; // 魂力(用于释放动态技能)
	int _courage_point; //怒魄(用于释放特殊动态技能)
	int _alignment_expire_time;//阵营过期时间
	bool _equip_refresh_flag; //装备需要刷新的标志，用于心跳时调用RefreshEquipment的检测
	abase::vector<unsigned short, abase::fast_alloc<> > _waypoint_list;	//已激活路点的列表
	abase::vector<int, abase::fast_alloc<> > _equip_disabled_list;		//装备被屏蔽次数
	cd_manager _cooldown;
	pet_manager _petman;			//宠物管理
	plant_pet_manager _plantpetman;	//植物管理,因植物切换服务器消失，所以不需保存
	player_limit _player_limit;		//玩家部分操作被限制
	int _min_item_expire_date; 		//物品最小到期时间
	touch_trade _touch_order;       //Touch交易 
	player_title _player_title;    // 角色称号

	friend class gplayer_controller;
	friend class gplayer_dispatcher;
public:
/*
	Player 状态
*/
	enum
	{
		PLAYER_STATE_NORMAL,		//通常状态
		PLAYER_WAITING_TRADE,		//交易状态 
		PLAYER_TRADE,			//交易状态 
		PLAYER_WAIT_TRADE_COMPLETE,	//交易状态 
		PLAYER_WAIT_TRADE_READ,		//交易状态
		PLAYER_WAITING_FACTION_TRADE,	//交易状态 
		PLAYER_WAIT_LOGOUT,		//玩家正在等待登出
		PLAYER_DISCONNECT,		//player 已经断线，但是在等待退出的时间
		PLAYER_WAIT_SWITCH,		//player 在等待切换服务器操作
		PLAYER_SIT_DOWN,		//player 处于坐下的状态
		PLAYER_STATE_MARKET,		//player 处于摆摊的状态
		PLAYER_STATE_TRAVEL,		//player 处于旅行的状态
		PLAYER_STATE_COSMETIC,		//player 处于整容的状态 
		PLAYER_STATE_BIND,		//player 处于连接状态
		PLAYER_WAIT_FACTION_TRADE_READ, //player 处于帮派交易超时并试图读取数据的等待状态
		PLAYER_STATE_HOME_EDIT,		//player 处于家园编辑状态
	};

	DECLARE_SUBSTANCE(gplayer_imp);
	int 	_disconnect_timeout;	//断线时的超时设置
	int 	_offline_type;		//断线的类型，登出，断线或者踢出
	int	_write_timer;		//写盘使用的计时器
	int	_link_notify_timer;	//给link server发送心跳的定时器
	int 	_general_timeout;	//通用的超时器，目前只有交易时使用
	float 	_fall_counter;
	int 	  _wallow_level;			//沉迷等级

	struct 
	{
		int error_counter;
	} move_checker;
	
	int DecMoveCheckerError(int offset)
	{
		if((move_checker.error_counter -= offset) < 0)
		{
			move_checker.error_counter = 0;
		}
		return 	move_checker.error_counter;
	}

	int IncMoveCheckerError(int offset)
	{
		return 	(move_checker.error_counter += offset);
	}

	void ClrMoveCheckerError()
	{
		move_checker.error_counter  = 0;
	}

	//任务相关的内容
	unsigned long _task_mask;
	abase::vector<char> _active_task_list;
	abase::vector<char> _finished_task_list;
	abase::vector<char> _finished_time_task_list;

	//副本key相关的内容
	abase::static_multimap<int ,abase::pair<int,int> ,abase::default_alloc>  _cur_ins_key_list;
	abase::static_multimap<int ,abase::pair<int,int> ,abase::default_alloc>  _team_ins_key_list;
	abase::vector<abase::pair<int,int> >  _cur_tag_counter;
	abase::vector<abase::pair<int,int> >  _ins_key_timer;		//记录副本key的使用时间，避免刷副本

	//仓库结构
	player_trashbox  _trashbox;
	
	abase::hash_map<int/*factionid*/,int> _faction_alliance; 	//帮派同盟
	abase::hash_map<int/*factionid*/,int> _faction_hostile;		//帮派敌对

	//玩家的下线类型，这决定了给link发送何种协议
	enum
	{
		PLAYER_OFF_LOGOUT,
		PLAYER_OFF_OFFLINE,
		PLAYER_OFF_KICKOUT,
		PLAYER_OFF_LPG_DISCONNECT,
	};

	//物品列表的定义，主要用于和客户端的联系
	enum
	{
		IL_INVENTORY,
		IL_EQUIPMENT,
		IL_TASK_INVENTORY,
		IL_TRASH_BOX,		//这个在GetInventroy中无法取得
		IL_TRASH_BOX2,		//符文仓库
		IL_TRASH_BOX3,		//天界仓库

	};

	//集结类型:组队和帮派
	enum
	{
		CONGREGATE_TYPE_TEAM,
		CONGREGATE_TYPE_FACTION,
	};
	struct congregate_req
	{
		char type;
		int sponsor;
		int timeout;
		int world_tag;
		A3DVECTOR pos;
	};
	abase::vector<congregate_req> _congregate_req_list;

public:
	gplayer_imp();
	~gplayer_imp();
public:
	inline gplayer * GetParent() { return (gplayer*)_parent; }
	inline int GetPlayerClass() { return ((gplayer*)_parent)->base_info.race  & 0x7FFFFFFF;}
	virtual int GetObjectClass() { return GetPlayerClass();}			//取得对象的职业
	inline bool IsPlayerFemale() { return ((gplayer*)_parent)->base_info.race < 0;}
	inline void SetPlayerClass(int cls, bool gender) 
	{ 
		gplayer * pPlayer = GetParent();
		if(gender)
		{
			pPlayer->base_info.race  = cls | 0x80000000;
		}
		else
		{
			pPlayer->base_info.race  = cls;
		}
	}

	inline void GetPlayerClass(int & cls,bool & gender)
	{
		int race = ((gplayer*)_parent)->base_info.race;
		cls = race & 0x7FFFFFFF;
		gender = race & 0x80000000;
	}

	inline void SetPlayerName(const void  * name, size_t size)
	{
		if(size > MAX_USERNAME_LENGTH) size = MAX_USERNAME_LENGTH;
		memcpy(_username,name,size);
		_username_len = size;
	}

	inline const void  * GetPlayerName(size_t & len)
	{
		len = _username_len;
		return _username;
	}
	

	inline void GetBasicData(int &level,int & sec_level,int &exp,int &sp,int &hp,int &mp, int & pp,int &money)
	{
		level = _basic.level;
		sec_level = _basic.sec_level;
		exp = _basic.exp;
		sp = _basic.skill_point;
		hp = _basic.hp;
		mp = _basic.mp;
		pp = _basic.status_point;

		money =_player_money;
	}

	inline void SetBasicData(int level,int sec_level,int exp,int sp,int hp,int mp,int pp,int money)
	{
		_basic.level = level;
		_basic.sec_level = sec_level;
		_basic.exp = exp;
		_basic.skill_point = sp;
		_basic.hp = hp;
		_basic.mp = mp;
		_basic.status_point = pp;

		_player_money = money;
	}
	
	//覆盖原有的函数
	//目前该状态设置只在player内部使用
	inline void ActiveCombatState(bool state) 
	{
		if(state != _combat_state) 
		{
			SetRefreshState();
		}
		_combat_state = state;
	} 
	
	inline bool IsDeliverLegal()
	{
		return _player_state == PLAYER_STATE_NORMAL || _player_state == PLAYER_SIT_DOWN;
	}

	inline int GetPlayerState()
	{
		return _player_state;
	}

	inline item_list & GetInventory(){ return _inventory;}
	inline item_list & GetEquipInventory(){ return _equipment;}
	inline item_list & GetTaskInventory(){ return _task_inventory;}
	inline item_list & GetTrashBoxInventory(){ return _trashbox.GetBackpack();}
	inline player_trashbox & GetTrashBox() { return _trashbox;}
	inline item_list & GetInventory(int where)
	{
		switch(where)
		{
			case IL_INVENTORY:
			default:
				return _inventory;
			case IL_EQUIPMENT:
				return _equipment;
			case IL_TASK_INVENTORY:
				return _task_inventory;
		}
	}

	inline item_list & GetTrashInventory(int where)
	{
		switch(where)
		{
			case IL_TRASH_BOX:
			default:
				return _trashbox.GetBackpack();
			case IL_TRASH_BOX2:
				return _trashbox.GetBackpack2();
			case IL_TRASH_BOX3:
				return _trashbox.GetBackpack3();
		}
	}
	
	inline void RemoveItems(int type, size_t num, int drop_type)
	{
		int rst = 0;
		while(num && (rst = _inventory.Find(rst,type)) >= 0)
		{
			size_t count = num;
			if(_inventory[rst].count < count) count = _inventory[rst].count;
			_inventory.DecAmount(rst,count);
			_runner->player_drop_item(IL_INVENTORY, rst, type, count, drop_type);
			num -= count;
			rst++;
		}
	}
	
	inline bool InventoryIsFull(int item_type) { return _inventory.HasSlot(item_type);} 
	inline bool InventoryHasSlot(size_t count) { return count <= _inventory.GetEmptySlotCount();} 
	inline bool IsItemExist(size_t inv_index, int type, size_t count) { return _inventory.IsItemExist(inv_index,type,count); }
	inline bool IsItemExist(int where, size_t index, int type, size_t count)
	{
		switch(where)
		{
			case IL_INVENTORY:
				return _inventory.IsItemExist(index,type,count);
			case IL_EQUIPMENT:
				return _equipment.IsItemExist(index,type,count);
			case IL_TASK_INVENTORY:
				return _task_inventory.IsItemExist(index,type,count);
		}
		return false;
	}
	
	inline bool IsItemExist(int type)
	{
		if(type == 0 || type == -1) return false;
		return _inventory.Find(0,type) >= 0;
	}
	
	inline bool IsItemCanSell(size_t inv_index, int type, size_t count)
	{
		return _inventory.IsItemExist(inv_index,type,count) && 
			!(_inventory[inv_index].proc_type & item::ITEM_PROC_TYPE_NOSELL);
	}

	inline bool IsItemNeedRepair(int where, size_t index, int type)
	{
		ASSERT(type != -1);
		item_list & inv = GetInventory(where);
		if(!inv.IsItemExist(index,type,1)) return false;
		int d,md;
		inv[index].GetDurability(d,md);
		return (md >0 && md > d);
	}


	inline int GetPKCount()
	{
		return _invade_ctrl._kill_count;
	}

	inline int GetPVPCoolDown()
	{
		return _pvp_cooldown;
	}

	inline bool GetPVPFlag()
	{
		return _pvp_enable_flag;
	}

	inline char GetDeadFlag()
	{
		if(!_parent->IsZombie())  return false;
		return _kill_by_player?player_var_data::KILLED_BY_PLAYER:player_var_data::KILLED_BY_NPC;
	}

	inline void SetDeadFlag(char d)
	{
		if(d)
		{
			_parent->b_zombie = true;
			if(d == player_var_data::KILLED_BY_PLAYER) 
				_kill_by_player = true;
			else 
				_kill_by_player = false;
		}
	}

	inline bool GetResurrectState(float & exp_reduce)
	{
		if(!_parent->IsZombie()) return false;
		exp_reduce = _resurrect_exp_reduce;
		return _resurrect_state;
	}
	
	inline bool GetResurrectState(float &exp_reduce, int &ratio)
	{
		if(!_parent->IsZombie()) return false;
		exp_reduce = _resurrect_exp_reduce;
		ratio = _resurrect_hmp_recover;
		return _resurrect_state;
	}
	inline void SetResurrectState(bool state, float  exp_reduce)
	{
		if(!_parent->IsZombie()) return;
		if(exp_reduce <0.f) exp_reduce = 0.f;
		if(exp_reduce >1.0f) exp_reduce = 1.0f;
		_resurrect_state = state;
		_resurrect_exp_reduce = exp_reduce;
	}

	inline void SetResurrectState(bool state, float exp_reduce, int ratio)
	{
		if(!_parent->IsZombie()) return;
		if(exp_reduce < 0.f) exp_reduce = 0.f;
		if(exp_reduce > 1.0f) exp_reduce = 1.0f;
		_resurrect_state =state;
		_resurrect_exp_reduce = exp_reduce;
		_resurrect_hmp_recover = ratio;
	}
		
	inline void SetPVPState(int pkcount, int pvp_cooldown, bool pvp_flag)
	{
		_invade_ctrl._kill_count = pkcount;
		_pvp_cooldown = pvp_cooldown;
		//如果是红粉名，则强制开启PK开关
		if(_invader_state != INVADER_LVL_0) pvp_flag = true;
		_pvp_enable_flag = pvp_flag;
		if(pvp_flag)
		{
			GetParent()->object_state |= gactive_object::STATE_PVPMODE;
		}
	}

	inline void GetInvadeState(int &invader_state, int &invader_time, int &pariah_time)
	{
		ASSERT(_invader_state == _invade_ctrl._invader_state);
		invader_state = _invade_ctrl._invader_state;
		invader_time = _invade_ctrl._invader_time;
		pariah_time  = _invade_ctrl._pariah_time;
	}

	inline void SetInvadeState(int invader_state, int invader_time, int pariah_time) 
	{
		_invader_state = invader_state & 0x03;
		_invade_ctrl.SetState(_invader_state,invader_time,pariah_time);
		_invade_ctrl.SetParentState<0>(_invader_state);
	}

	inline size_t GetMoney()
	{
		return _player_money;
	}


/*
	inline void IncMoney(size_t inc)
	{
		size_t newmoney = _money + inc;
		ASSERT((int)_money >= 0);
		if((int)newmoney < (int)_money || newmoney > _money_capacity)
		{
			//这里溢出了
			newmoney = (size_t)-1;
			size_t delta = _money_capacity - _money;
			inc -= delta;
			_money = _money_capacity; 
			DropMoneyItem(_plane,_parent->pos,inc,_parent->ID,0,0);
		}
		else
		{
			_money = newmoney;
		}
	}

	inline void DecMoney(size_t offset)
	{
		ASSERT(offset <= _money);
		_money -= offset;
	}
*/
	inline bool CanUseService()
	{
		return _provider.id.id != -1 && 
			_provider.pos.squared_distance(_parent->pos) < MAX_SERVICE_DISTANCE*MAX_SERVICE_DISTANCE
			&& (!_provider.id_mafia || _provider.id_mafia == GetParent()->id_mafia);
	}


	inline void ClearTrahsBoxWriteFlag()
	{
		_tb_change_counter = 0;
	}

	inline bool IsTrashBoxChanged()
	{
		return _tb_change_counter;
	}

	inline void IncTrashBoxChangeCounter()
	{
		_tb_change_counter ++;
		if(_tb_change_counter == 0) _tb_change_counter = 1;
	}

	inline void IncEquipChangeFlag()
	{
		_eq_change_counter ++;
		if(_eq_change_counter == 0)
		{
			_eq_change_counter = 1;
		}
	}


	inline bool IsBled()
	{
		//以后要加入特殊状态的检验
		return _basic.hp < _cur_prop.max_hp ||_basic.mp < _cur_prop.max_mp;
	}

	inline void Renew()
	{
		_basic.hp = _cur_prop.max_hp;
		_basic.mp = _cur_prop.max_mp;
		SetRefreshState();
		_filters.ClearSpecFilter(filter::FILTER_MASK_DEBUFF);
		_runner->renew();
	}

	inline void EnterStayInState()
	{
		ASSERT(_player_state == PLAYER_STATE_NORMAL);
		_player_state = PLAYER_SIT_DOWN;
		//修正player的血量回复状态

		ObjectSitDown();
		//要发送坐下的消息给所有人
		_runner->sit_down();
	}

	inline void LeaveStayInState()
	{
		ASSERT(_player_state == PLAYER_SIT_DOWN);
		_player_state = PLAYER_STATE_NORMAL;
		//修正player的血量回复状态

		ObjectStandUp();
		_runner->stand_up();

		//清除坐下的filter
		_filters.RemoveFilter(FILTER_INDEX_SITDOWN);
	}
	
	inline player_team & GetTeamCtrl() { return _team;}
	inline bool IsTeamLeader() { return _team.IsLeader();}
	inline bool IsMember(const XID & member) { return _team.IsMember(member);}
	inline bool IsInTeam() { return _team.IsInTeam();}
	inline const XID & GetTeamLeader() { return _team.GetLeader();}
	inline int GetTeamMemberNum() { return _team.GetMemberNum(); }
	inline int GetTeamID()
	{
		if(IsInTeam()) 
			return _team.GetLeader().id;
		else
			return 0;
	}
	inline int GetTeamSeq() 
	{ 
		if(IsInTeam()) 
			return _team.GetTeamSeq();
		else
			return -1;
	}
	inline const player_team::member_entry & GetTeamMember(int index) {return _team.GetMember(index);}
	inline void TeamChangeLeader(int id) { return _team.CliChangeLeader(XID(GM_TYPE_PLAYER,id));}
	inline int GetMemberList(XID * list) { return _team.GetMemberList(list);}
    inline bool GetMemberPos(const XID& member, A3DVECTOR& pos, int& tag) { return _team.GetMemberPos(member, pos, tag); }
	inline void SendTeamData(const XID & leader,size_t team_count,size_t data_count, 
			const player_team::member_entry ** list)
	{
		((gplayer_dispatcher*)_runner)->send_team_data(leader,team_count,data_count,list);
	}

	inline void SendTeamData(const XID & leader,size_t team_count,
			const player_team::member_entry * list)
	{
		((gplayer_dispatcher*)_runner)->send_team_data(leader,team_count,list);
	}
	
	inline void ReceiveTaskExp(int exp,int sp) 		//任务加经验操作
	{
		if(exp < 0) exp = 0;
		if(sp  < 0) sp = 0;
		IncExp(exp,sp);
		_runner->task_deliver_exp(exp,sp);
	}
	
	inline void SendTeamChat(char channel, const void * buf, size_t len,const void * aux_data,size_t dsize)
	{
		if(IsInTeam())
		{
			_team.TeamChat(channel,buf,len,aux_data,dsize);
		}
	}

	inline void SetConcurrentEmote(int target, unsigned char emote)
	{
		_con_emote_target = target;
		_con_emote_id = emote;
	}

	inline void ClearConcurrentEmote()
	{
		_con_emote_target = 0;
		_con_emote_id = 0;
	}

	inline void SetReputation(int rep)
	{
		_reputation = rep;
	}

	inline int GetReputation()
	{
		return _reputation;
	}

	inline void SetWaypointList(const void * buf, size_t size)
	{
		if((size & 0x01) || size > MAX_WAYPOINT_COUNT*sizeof(unsigned short)) 
		{
			ASSERT(false);
			return ;
		}
		size_t count = size / 2;
		if(!count) return;
		_waypoint_list.reserve(count);
		unsigned short * list = (unsigned short*)buf;
		for(size_t i = 0; i < count; i ++)
		{
			_waypoint_list.push_back(list[i]);
		}
	}

	inline bool IsWaypointActived(unsigned short wp )
	{
		for(size_t i = 0; i < _waypoint_list.size(); i ++)
		{
			if(wp == _waypoint_list[i]) return true;
		}
		return false;
	}

	inline void ActivateWaypoint(unsigned short wp)
	{
		for(size_t i = 0; i < _waypoint_list.size(); i ++)
		{
			if(wp == _waypoint_list[i]) return ;
		}
		_waypoint_list.push_back(wp);
		_runner->activate_waypoint(wp);
		return ;
	}
	inline const void * GetWaypointBuffer(size_t & size)
	{
		size = _waypoint_list.size() * sizeof(unsigned short);
		return _waypoint_list.begin();
	}

	inline void ClearExpiredCoolDown()
	{
		_cooldown.ClearExpiredCoolDown();
	}

	//只取得自己的副本KEY
	inline void GetSelfInstanceKey(int world_tag, instance_key & key)
	{
		key.essence.key_level1 = _parent->ID.id;
		key.essence.key_level3 = ((gplayer*)_parent)->id_mafia;
		key.essence.key_level4 = 0;

		abase::static_multimap<int ,abase::pair<int,int> ,abase::default_alloc>::iterator it;
		it = _cur_ins_key_list.find(world_tag);
		if(it == _cur_ins_key_list.end())
		{
			//只有大世界和公共副本才会这样  所以都进一个副本
			key.essence.key_level2.first = key.essence.key_level2.second = 0;
		}
		else
		{
			key.essence.key_level2.first = it->second.first;
			key.essence.key_level2.second = it->second.second;
		}
	}

	inline void GetInstanceKey(int world_tag, instance_key & key)
	{
		key.essence.key_level1 = _parent->ID.id;
		key.essence.key_level3 = ((gplayer*)_parent)->id_mafia;

		abase::static_multimap<int ,abase::pair<int,int> ,abase::default_alloc>::iterator it;
		abase::static_multimap<int ,abase::pair<int,int> ,abase::default_alloc> * pMap;
		if(_team.IsInTeam())
		{
			pMap = &_team_ins_key_list; 
			it = _team_ins_key_list.find(world_tag);
		}
		else
		{
			pMap = &_cur_ins_key_list; 
			it = _cur_ins_key_list.find(world_tag);
		}

		if(it == pMap->end())
		{
			//只有大世界和公共副本才会这样  所以都进一个副本
			key.essence.key_level2.first = key.essence.key_level2.second = 0;
		}
		else
		{
			key.essence.key_level2.first = it->second.first;
			key.essence.key_level2.second = it->second.second;
		}
	}

	inline void SetLastInstancePos(int tag, const A3DVECTOR &pos, int timestamp)
	{
		_last_instance_pos = pos;
		_last_instance_tag = tag;
		_last_instance_timestamp = timestamp;
	}

	inline void SetLastInstanceSourcePos(int tag, const A3DVECTOR &pos)
	{
		_last_source_instance_pos = pos;
		_last_source_instance_tag = tag;
	}

	inline void GetLastInstancePos(int &tag, A3DVECTOR &pos, int & timestamp)
	{
		pos = _last_instance_pos;
		tag = _last_instance_tag;
		timestamp = _last_instance_timestamp;
	}

	inline void GetLastInstanceSourcePos(int &tag, A3DVECTOR &pos)
	{
		pos = _last_source_instance_pos;
		tag = _last_source_instance_tag;
	}

	inline void SetPVPCombatState()
	{
		if(!_pvp_combat_timer)
		{
			_runner->active_pvp_combat_state(true);
			GetParent()->object_state |= gactive_object::STATE_IN_PVP_COMBAT;
		}
		_pvp_combat_timer = PVP_COMBAT_HIGH_TH;
	}

	inline void PVPCombatHeartbeat()
	{
		if(!_pvp_combat_timer) return;
		if((--_pvp_combat_timer) <= 0)
		{
			_runner->active_pvp_combat_state(false);
			GetParent()->object_state &= ~gactive_object::STATE_IN_PVP_COMBAT;
			_pvp_combat_timer = 0;
		}
	}

	inline bool IsInPVPCombatStateHigh()
	{
		return _pvp_combat_timer > PVP_COMBAT_LOW_TH;
	}

	inline bool IsInPVPCombatState()
	{
		return _pvp_combat_timer;
	}

	inline int GetPVPCombatTimer()
	{
		return _pvp_combat_timer;
	}

	inline void CalcRestTime()
	{
		world_manager::CalcRestTime(_rest_counter_time,_rest_time_used,_rest_time_capacity,
				GetParent()->id_mafia, _mafia_rest_time, _mafia_rest_counter_time);
	}

	inline bool TestRestTime(int t)
	{
		return _rest_time_used + t <= _rest_time_capacity + _mafia_rest_time;
		
	}

	inline void SetRestTimeParam(int dbl_timeout,int  dbl_mode,int  rest_counter_time,int rest_time_used,int rest_time_cap)
	{
		_double_exp_timeout	= dbl_timeout;
		_double_exp_mode	= dbl_mode;
		_rest_counter_time	= rest_counter_time;
		_rest_time_used		= rest_time_used;
		_rest_time_capacity	= rest_time_cap;
		if(_double_exp_mode)
		{
			int t = g_timer.get_systime();
			if(t >= _double_exp_timeout) 
			{
				_double_exp_mode = 0;
			}
		}
		
	}
	
	void SetExtRestParam(const void * buf, size_t size);
	void GetExtRestParam(archive & ar);
	
	inline int GetDoubleExpTime()
	{
		if(_double_exp_mode)
		{
			return _double_exp_timeout - g_timer.get_systime();
		}
		else
		{
			return 0;
		}
	}

	inline int GetDoubleExpAvailTime()
	{
		return _mafia_rest_time + _rest_time_capacity - _rest_time_used;
	}

	inline void GetRestTimeParam(int &dbl_timeout,int  &dbl_mode,int  &rest_counter_time,int &rest_time_used,int &rest_time_cap)
	{
		dbl_timeout 		=_double_exp_timeout;
		dbl_mode 		=_double_exp_mode;
		rest_counter_time 	=_rest_counter_time;
		rest_time_used 		=_rest_time_used;
		rest_time_cap 		=_rest_time_capacity;
	}

	inline void SetPlayEd(int timestamp, int playtime)
	{
		_login_timestamp = timestamp;
		_played_time = playtime;
	}
	
	inline int GetPlayEd()
	{
		return _played_time + (g_timer.get_systime() - _login_timestamp);
	}

	inline void GetSpecailTaskAward(unsigned long & id,unsigned long &param,unsigned long& mask )
	{
		id = _spec_task_reward;
		param = _spec_task_reward_param;
		mask = _spec_task_reward_mask;
	}
	
	inline void SetSpecailTaskAward(int id,int param,int rewardmask)
	{
		_spec_task_reward = id;
		_spec_task_reward_param = param;
		_spec_task_reward_mask = rewardmask;
	}
	inline bool IsUnderWater(float off = 0.0f)
	{
		return _breath.IsUnderWater(off);
	}
	int TransformChatData(const void * data,size_t dsize, void * out_buffer, size_t len);
	int PhaseControl(const A3DVECTOR & target, float terrain_height, int mode, int use_time);
	
	inline void SetSecLevel(unsigned long per)
	{
		_basic.sec_level = per & 0xFFFF;
		SetRefreshState();
		GetParent()->sec_level = _basic.sec_level;
		_runner->task_deliver_level2(_basic.sec_level);
	}

	inline void SetDBTimeStamp(int db_timestamp)
	{
		_db_timestamp = db_timestamp;
	}

	inline void SetCombatTimer(int new_timer)
	{
		if(_combat_timer < new_timer)
		{
			_combat_timer = new_timer;
		}
	}
	inline void GetDBTouchTrade(int64_t &sn,char &state,unsigned int& cost,unsigned int &type,unsigned int &count,unsigned int &lots )
	{
		_touch_order.GetData(sn,state,cost,type,count,lots);
	}

	inline void SetDBTouchTrade(int64_t sn,char state,unsigned int cost,unsigned int type,unsigned int count,unsigned int lots )
	{
		_touch_order.InitData(sn,state,cost,type,count,lots,_parent->ID.id);
	}
	
	inline void GetDBTitleData(archive & ar)
	{
		_player_title.SaveToDB(ar);
	}

	inline void InitDBTitleData(archive & ar)
	{
		_player_title.InitFromDB(ar);
	}

	inline void InitDBTitleEnhance()
	{
		_player_title.CalcCurTitleEnhance(false);
	}

	inline player_title& GetPlayerTitle() { return _player_title;}

	inline bool IsMarried()
	{
		return GetParent()->spouse_id != 0;
	}

	inline int GetSpouse()
	{
		return GetParent()->spouse_id;
	}

	inline void SetSpouse(int id)
	{
		//这个操作不负责发送广播
		gplayer * pPlayer = GetParent();
		if(id == 0)
		{       
			pPlayer->object_state &= ~gactive_object::STATE_SPOUSE;
			pPlayer->spouse_id = 0;
		}
		else
		{
			pPlayer->spouse_id = id;
			pPlayer->object_state |= gactive_object::STATE_SPOUSE;
		}
	}
	
	inline void SetLastLoginTime(int lastlogin_time)
	{
		_last_login_timestamp = lastlogin_time;
	}

	inline int GetLastLoginTime()
	{
		return _last_login_timestamp;
	}

	inline void ExternSaveDB()
	{
		if(_player_state == PLAYER_STATE_NORMAL)
		{
			AutoSaveData();
		}
		else
		{
			//能这样村的外面必须检查
			ASSERT(false);
		}
	}

	inline float GetCurSpeed()
	{
		float speed[]={_cur_prop.run_speed,_cur_prop.flight_speed,_cur_prop.swim_speed,_cur_prop.run_speed}; 
		int index = _layer_ctrl.GetLayer(); 
		if(index == 2 && !IsUnderWater(2.0f)) return speed[0]; //在深水中才是游泳速度
		return speed[index];
	}

	inline void EnablePVPFlag()
	{
		if(!_pvp_enable_flag)
		{
			GetParent()->object_state |= gactive_object::STATE_PVPMODE;
			_pvp_enable_flag = true;
			_pvp_cooldown = PVP_STATE_COOLDOWN;
			_runner->enable_pvp_state();
			_runner->player_pvp_cooldown(_pvp_cooldown);
		}
	}
	
	inline int GetDiplomacy()
	{
		return _diplomacy_point;
	}

	inline void SetDiplomacy(int dip)
	{
		_diplomacy_point = dip;
	}
	
	inline int GetCouragePoint()
	{
		return _courage_point;
	}

	inline void SetCouragePoint(int cp)
	{
		if(cp > MAX_COURAGEPOINT)
			cp = MAX_COURAGEPOINT;
		_courage_point = cp;
	}

	inline int GetPlayerAlignment()
	{
		return ((gplayer*)_parent)->player_alignment;
	}

	inline int GetAlignmentExpireTime()
	{
		return _alignment_expire_time;
	}

	inline int GetGhostPoint()
	{
		return _ghost_point;
	}

	inline void SetGhostPoint(int gp)
	{
		if(gp > MAX_GHOSTPOINT)
			gp = MAX_GHOSTPOINT;
		_ghost_point = gp;
	}
	
	inline void SetAlignmentData(int pa,int aet)
	{
		gplayer * pPlayer = (gplayer*)_parent;
		if(pa && g_timer.get_systime() < aet)
		{
			pPlayer->player_alignment = pa;
			_alignment_expire_time = aet;
			pPlayer->object_state |=  gactive_object::STATE_ALIGNMENT;
		}
	}
	
	inline void SetPlayerAlignment(int pa,int aet)
	{
		gplayer * pPlayer = (gplayer*)_parent;
		pPlayer->player_alignment = pa;
		if(pa)
		{
			_alignment_expire_time = aet;
			pPlayer->object_state |=  gactive_object::STATE_ALIGNMENT;
		}
		else
		{
			_alignment_expire_time = 0;
			pPlayer->object_state &= ~gactive_object::STATE_ALIGNMENT;
		}
		_runner->player_alignment_changed(pPlayer->player_alignment);
	}

	bool CheckEquipRefineLevel(int count ,int level)
	{
		int equip_refine_level[item::EQUIP_INVENTORY_COUNT];//身上装备的精炼等级 
		memset(equip_refine_level, 0, sizeof(equip_refine_level));
		for(size_t i = 0; i < item::EQUIP_INVENTORY_COUNT; ++i)
		{
			item& it = _equipment[i];
			if(it.type <= 0 || it.body == NULL || !it.body->IsActive()) continue;
			int material_need;
			int refine_addon = world_manager::GetDataMan().get_item_refine_addon(it.type, material_need);
			if(material_need <= 0 || refine_addon <= 0) continue;
			equip_refine_level[i] = it.body->GetRefineLevel(refine_addon);			
			ASSERT(equip_refine_level[i] >= 0 && equip_refine_level[i] <= 12);
		}

		for(size_t i=0; i < item::EQUIP_INVENTORY_COUNT; ++i)
		{
			if(equip_refine_level[i] >= level)
			{
				if(--count <= 0) return true;
			}
		}
	
		return false;
	}

protected:
	template <typename MESSAGE,typename ENCHANT_MSG>
	inline bool TestHelpfulEnchant(const MESSAGE & msg, ENCHANT_MSG & emsg)
	{
		//蓝名有益法术无法对PK状态打开的玩家使用 如果攻击者是蓝名的话
		//红名和粉名都可以接受蓝名的有益法术
		XID attacker = emsg.ainfo.attacker;
		if(attacker == GetParent()->ID) return true;
		if(attacker.IsPlayerClass())
		{
			if(!(emsg.attacker_mode & attack_msg::PVP_ENABLE)
					&& (IsInPVPCombatState() ) )
			{
				return false;
			}
		}
		emsg.is_invader = IsInPVPCombatState() && (_invader_state != INVADER_LVL_0) && (emsg.attacker_mode & attack_msg::PVP_ENABLE);

		//如果对方并非PVP状态，并且自己处于PVP状态，则发一个消息让对方成为PVP状态
		if(!(emsg.attacker_mode & attack_msg::PVP_DURATION) && IsInPVPCombatState())
		{
			SendTo<0>(GM_MSG_ENABLE_PVP_DURATION,emsg.ainfo.attacker,0);
		}
		return true;
	}

	template <typename MESSAGE,typename ENCHANT_MSG>
	inline bool TestHarmfulEnchant(const MESSAGE & msg, ENCHANT_MSG & emsg)
	{
		//有害法术的攻击判定和攻击判定完全一样 
		//由于变量名也一致，所以可以直接调用攻击判定的函数
		return TestAttackMsg(msg, emsg);
	}

	template <typename MESSAGE,typename ATTACK_MSG>
	inline bool TestAttackMsg(const MESSAGE & msg, ATTACK_MSG & amsg)
	{
		//攻击的攻击判定
		//不能攻击自己和队友
		bool IsInvader = false;
		if(amsg.attacker_mode & attack_msg::PVP_DUEL)
		{
			amsg.target_faction = 0xFFFFFFFF;
		}
		else
		{
			XID attacker = amsg.ainfo.attacker;
			if( attacker.IsPlayerClass())
			{
				//如果自己未开PK开关不会被玩家攻击
				if(!_pvp_enable_flag) return false;

				//如果不是强制攻击则不允许攻击
				if(!amsg.force_attack) return false;

				//队友和自己不会被攻击
				if(attacker.id == _parent->ID.id || (IsInTeam() && IsMember(attacker))) return false;

				//如果对方未开PK开关也不会被攻击
				if(!(amsg.attacker_mode & attack_msg::PVP_ENABLE))
				{
					return false;
				}

				//如果受攻击者是白名并且攻击消息是保护白名那么不会被攻击到
				if(_invader_state == INVADER_LVL_0 && (amsg.force_attack & C2S::FORCE_ATTACK_NO_WHITE))
				{
					return false;
				}

				//如果开启了帮派保护，并且攻击者和被攻击者的帮派相同，则不会被攻击到
				if(amsg.ainfo.mafia_id)
				{
					if(amsg.force_attack & C2S::FORCE_ATTACK_NO_MAFIA && amsg.ainfo.mafia_id == ((gplayer*)_parent)->id_mafia) 
						return false;
					if(amsg.force_attack & C2S::FORCE_ATTACK_NO_MAFIA_ALLIANCE && OI_IsFactionAlliance(amsg.ainfo.mafia_id)) 
						return false;
				}

				//如果对方并非PVP状态，则回传消息让玩家处于PVP
				if(!(amsg.attacker_mode & attack_msg::PVP_DURATION))
				{
					SendTo<0>(GM_MSG_ENABLE_PVP_DURATION,attacker,0);
				}

				//如果被攻击者不是红名则定为非法攻击
				//IsInvader = (_invader_state != INVADER_LVL_2);
				//现在改成一律非法攻击，白名攻击红名也是非法攻击
				if(OI_IsFactionHostile(amsg.ainfo.mafia_id))
				{
					IsInvader = false;
				}
				else
				{
					IsInvader = true;
				}
			}
		}
		amsg.is_invader = IsInvader;
		return true;
	}


public:
//各种状态下的消息处理函数
	int GeneralTradeMessageHandler(world * pPlane, const MSG & msg);
	int TradeMessageHandler(world * pPlane ,const MSG & msg);
	int WaitingTradeMessageHandler(world * pPlane ,const MSG & msg);
	int WaitingTradeCompleteHandler(world * pPlane ,const MSG & msg);
	int WaitingTradeReadHandler(world * pPlane ,const MSG & msg);
	int WatingFactionTradeReadHandler(world * pPlane ,const MSG & msg);
	int WaitingFactionTradeTradeHandler(world * pPlane ,const MSG & msg);
	int DisconnectMessageHandler(world * pPlane ,const MSG & msg);
	int WaitingSwitchServer(world * pPlane, const MSG & msg);
	int StayInHandler(world * pPlane, const MSG & msg);
	int MarketHandler(world * pPlane, const MSG & msg);
	int TravelMessageHandler(world * pPlane, const MSG & msg);
	virtual int ZombieMessageHandler(world * pPlane ,const MSG & msg);
	virtual int MessageHandler(world * pPlane ,const MSG & msg);
	virtual int DispatchMessage(world * pPlane ,const MSG & msg);

	
	void FromTradeToNormal(int type = 0);		//从交易状态回归到正常状态
	void FromFactionTradeToNormal(int type = 0);	//从帮派交易状态回归到正常状态

	void GetPlayerCharMode(archive & ar);		//保存数据库时，将玩家当前的一些状态进行保存
	void SetPlayerCharMode(const void * buf, size_t size);
	void PlaneEnterNotify(bool is_enter);
	void GetCommonDataList(bool send_content);
	

private:
	//放在这里禁止子类调用的目的是 禁止子类添加独特的需要保存的数据结构，使得各种结构保存均一致
	virtual bool Save(archive & ar);
	virtual bool Load(archive & ar);

protected:
	static bool __GetPetAttackHook(gactive_imp * __this, const MSG & , attack_msg & );
	static bool __GetPetEnchantHook(gactive_imp * __this, const MSG & ,enchant_msg & );
	static void __GetPetAttackFill(gactive_imp * __this, attack_msg & attack);
	static void __GetPetEnchantFill(gactive_imp * __this, enchant_msg & enchant);

public:
//虚函数群 包含了npc和玩家统一的操作和以后可能扩展的操作
	virtual void PlayerEnterServer();		//玩家进入服务器，用于切换服务器
	virtual void PlayerEnterWorld();		//玩家进入世界
	virtual void PlayerLeaveServer();		//玩家离开服务器，用于切换服务器
	virtual void PlayerLeaveWorld();		//玩家离开世界
	virtual void Init(world * pPlane,gobject*parent);
	virtual void SwitchSvr(int dest, const A3DVECTOR & oldpos, const A3DVECTOR &newpos,const instance_key *switch_key);
	virtual int DoAttack(const XID & target, char force_attack);
	virtual void AdjustDamage(const MSG & msg, attack_msg * attack,damage_entry & dmg,float & damage_adjust);
	virtual void OnDamage(const XID & attacker,int skill_id,const attacker_info_t&info,int damage,int at_state,char speed,bool orange);
	virtual void OnHurt(const XID & attacker,const attacker_info_t&info,int damage,bool invader);
	virtual void OnHeal(const XID & healer, int life);
	virtual bool CanTrade(const XID & target);
	virtual void StartTrade(int trade_id,const XID & target);
	virtual bool StartFactionTrade(int trade_id,int get_mask, int put_mask,bool no_response = false);
	virtual void TradeComplete(int trade_id,int reason,bool need_read);
	virtual void FactionTradeTimeout();
	virtual void FactionTradeComplete(int trade_id,const GNET::syncdata_t & data);
	virtual void SyncTradeComplete(int trade_id, size_t money, const GDB::itemlist & item_change,bool writetrashbox);
	virtual void WaitingTradeWriteBack(int trade_id, bool bSuccess);
	virtual void WaitingTradeReadBack(int trade_id,const GDB::itemlist * inventory,int money);
	virtual void WaitingFactionTradeReadBack(const GDB::itemlist * inventory,int money,int timestamp,int mask);
	virtual bool CanAttack(const XID & target,bool checkweapon=true);
	virtual bool CheckLevitate();
	virtual int GetAmmoCount();
	virtual int TakeOutItem(int item_id);
	virtual bool CheckItemExist(int item_id, size_t count);
	virtual bool CheckItemExist(int inv_index,int item_id, size_t count);
	virtual int CheckItemPrice(int inv_index, int item_id);
	virtual size_t GetMoneyAmount() { return _player_money;}
	virtual void DecMoneyAmount(size_t money) { SpendMoney(money);_runner->spend_money(money);}
	virtual int DispatchCommand(int cmd_type, const void * buf,size_t size);
	virtual bool StepMove(const A3DVECTOR &offset);
	virtual void SendDataToSubscibeList();
	virtual void SendTeamDataToSubscibeList();
	virtual void SendTeamDataToMembers();
	virtual	void OnHeartbeat(size_t tick);
	virtual void SetCombatState();
	virtual bool CheckInvaderAttack(const XID & who);
	virtual void FillAttackMsg(const XID & target, attack_msg & attack,int dec_arrow);
	virtual void FillEnchantMsg(const XID & target,enchant_msg & enchant);
	virtual void SendAttackMsg(const XID & target, attack_msg & attack);
	virtual int  GetCSIndex() { return GetParent()->cs_index;}
	virtual int  GetCSSid() { return GetParent()->cs_sid;}
	virtual void SendEnchantMsg(int message,const XID & target, enchant_msg & attack);
	virtual void SendMsgToTeam(const MSG & msg, float range, bool exclude_self);
	virtual bool OI_IsMember(const XID & member) { return IsMember(member);}
	virtual bool OI_IsInTeam() { return IsInTeam();}
	virtual bool OI_IsTeamLeader() { return IsTeamLeader();}
    virtual int OI_GetMemberList(XID* list) { return GetMemberList(list); }
    virtual bool OI_GetMemberPos(const XID& member, A3DVECTOR& pos, int& tag) { return GetMemberPos(member, pos, tag); }
	virtual int SpendFlyTime(int tick);
	virtual int GetFlyTime();
	virtual void KnockBack(const XID & target, const A3DVECTOR & source, float distance, int time=0, int stun_time = 0);
    virtual void PullOver(const XID& target, const A3DVECTOR& source, float distance, int time);
	virtual void AddAggroToEnemy(const XID & who,int rage);
	virtual bool DrainMana(int mana);
	virtual void SetIdleMode(bool sleep, bool stun);
	virtual void SetSealMode(bool silent,bool root);
	virtual bool Resurrect(float exp_reduce); //给技能用的接口
	virtual void OnDuelStart(const XID & target);
	virtual void OnDuelStop();
	virtual void Die(const XID & attacker, bool is_pariah, char attacker_mode, int attacker_mafia_id);
	virtual void OnDeath(const XID & lastattack,bool is_pariah,int attacker_mafia_id);
	virtual void OnPickupMoney(size_t money,int drop_id);
	virtual void OnPickupItem(const A3DVECTOR & pos,const void * data, size_t size,bool isTeam,int drop_id);
	virtual void OnAttacked(world *pPlane, 	const MSG & msg, attack_msg * attack, damage_entry & dmg,bool hit); 
	virtual bool UseProjectile(int count);
	virtual void CancelSwitch();
	virtual void PlayerForceOffline();
	virtual void ServerShutDown();
	virtual void UpdateMafiaInfo(int id, char rank);	//更新帮派信息
	virtual void UpdateFactionRelation(int * alliance, size_t asize, int * hostile, size_t hsize, bool notify_client);//更新帮派同盟信息
	virtual const A3DVECTOR & GetLogoutPos(int & world_tag);//取得登出时应该使用的坐标，可以被覆盖
	virtual bool CheckCoolDown(int idx);
	virtual void SetCoolDown(int idx, int msec);
	virtual void ReduceCoolDown(int idx,int msec);
	virtual void GetCoolDownData(archive & ar);
	virtual void GetCoolDownDataForClient(archive & ar);
	virtual int GetMonsterFaction() { return PLAYER_MONSTER_TYPE;}
	virtual int GetFactionAskHelp() { return PLAYER_MONSTER_TYPE;}
	virtual void EnhanceBreathCapacity(int value);
	virtual void ImpairBreathCapacity(int value);
	virtual void InjectBreath(int value);
	virtual void EnableEndlessBreath(bool bRst);
	virtual void AdjustBreathDecPoint(int offset);
	virtual void EnableFreePVP(bool bVal);
	virtual void ObjReturnToTown();
	virtual void AddEffectData(short effect);
	virtual void RemoveEffectData(short effect);
	virtual void EnterCosmeticMode(unsigned short inv_index,int cos_id);
	virtual void LeaveCosmeticMode(unsigned short inv_index);
	virtual void SetPerHitAP(int ap_per_hit);
	void ModifyPerHitAP(int delta);
	virtual bool IsPlayerClass() { return true;}
	virtual bool IsEquipWing();
	virtual void OnUseAttackRune();
	virtual int GetLinkIndex();
	virtual int GetLinkSID();
	virtual int SummonMonster(int mod_id, int count, const XID& target, int target_distance, int remain_time, char die_with_who, int path_id);
	virtual int SummonNPC(int npc_id, int count, const XID& target, int target_distance, int remain_time);
	virtual int SummonMine(int mine_id, int count, const XID& target, int target_distance, int remain_time);
	virtual size_t OI_GetInventorySize();
	virtual int OI_GetInventoryDetail(GDB::itemdata * list, size_t size);
	virtual int OI_GetEquipmentDetail(GDB::itemdata * list, size_t size);
	virtual size_t OI_GetEquipmentSize();
	virtual int TradeLockPlayer(int get_mask, int put_mask);
	virtual int TradeUnLockPlayer();
	virtual void ActiveMountState(int mount_id, int mount_lvl);
	virtual void DeactiveMountState();
	virtual bool AddPetToSlot(void * data);
	virtual bool FeedPet(int food_mask, int honor);
	virtual bool OI_IsMafiaMember();
	virtual int OI_GetMafiaID();
	virtual int OI_GetMafiaRank();
	virtual bool OI_IsFactionAlliance(int fid);
	virtual bool OI_IsFactionHostile(int fid);
	virtual bool CheckGMPrivilege();
	virtual size_t OI_GetTrashBoxCapacity(int where);
	virtual int OI_GetTrashBoxDetail(int where,GDB::itemdata * list, size_t size);
	virtual bool OI_IsTrashBoxModified();
	virtual bool OI_IsEquipmentModified();
	virtual size_t OI_GetTrashBoxMoney();
	virtual void EnterBattleground(int world_tag, int battle_id);
	virtual int OI_GetDBTimeStamp();
	virtual int OI_InceaseDBTimeStamp();
	virtual int  Resurrect(const A3DVECTOR & pos,bool nomove,float exp_reduce,int target_tag);
	virtual int Resurrect(const A3DVECTOR & pos,bool nomove,float exp_reduce,int ratio,int target_tag);
	virtual bool CheckWaypoint(int point_index, int & point_domain);
	virtual void ReturnWaypoint(int point);
	virtual attack_judge GetPetAttackHook();
	virtual enchant_judge GetPetEnchantHook();
	virtual attack_fill GetPetAttackFill();
	virtual enchant_fill GetPetEnchantFill();
	virtual bool OI_IsPVPEnable() { return _pvp_enable_flag;}
	virtual bool OI_IsInPVPCombatState() { return IsInPVPCombatState();}
	virtual int CheckUseTurretScroll();
	virtual bool OI_IsInventoryFull() { return _inventory.IsFull();} 
	virtual void OI_ResurrectPet();
	virtual void Notify_StartAttack(const XID & target,char force_attack);
	virtual void HomeEditBegin();
	virtual void HomeEditEnd(const A3DVECTOR &pos);
	virtual bool OI_TestTrashboxPasswd(const char * data, size_t size);
	virtual bool CanTeamRelation();

	//cy
	virtual void SetGMInvisible();
	virtual void ClearGMInvisible();
	virtual void AdjustCritDamage(const MSG & msg, attack_msg *attack, damage_entry &dmg, int & at_state, float & damage_adjust);
	virtual void IncAntiInvisiblePassive(int val);
	virtual void DecAntiInvisiblePassive(int val);
	virtual void IncAntiInvisibleActive(int val);
	virtual void DecAntiInvisibleActive(int val);
	virtual void IncInvisiblePassive(int val);
	virtual void DecInvisiblePassive(int val);
	virtual void IncInvisibleActive(int val);
	virtual void DecInvisibleActive(int val);
	virtual void SetInvisible(int invisible_degree);
	virtual void ClearInvisible();
	virtual void ClearAggroToEnemy();
	virtual void SendDisappearToTeam();	//当玩家处于隐身状态下,离队前要向队友发送消失信息
	virtual void SendDisappearToTeamMember(int id,int cs_index,int cs_sid);//当玩家处于隐身状态下,队友离队了要向其发送消失信息
	virtual void SendAppearToTeam();	//当玩家处于隐身状态下,入队后要向队友发送出现信息
	virtual void SendAppearToTeamMember(int id,int cs_index,int cs_sid);//当玩家处于隐身状态下,队友入队了要向其发送出现消息
	virtual bool CanSeeMe(int player_id);	//根据反隐等级判断对方是否可以看到自己,不考虑组队情况
	virtual const XID & GetCurTarget();
	virtual void LongJumpToSpouse();
	virtual void ComeHere(const XID& performer,const A3DVECTOR & performer_pos,int move,bool sendback);
	virtual int GetMoveTargetPos(const A3DVECTOR & target_pos,A3DVECTOR& back_pos);
	virtual void PhaseControlInit();
	virtual void ForceTrans(const A3DVECTOR &pos); 				//空间跳转
	virtual void ForceOffMount();
	virtual char OI_GetForceAttack() { return _force_attack;}	
	virtual void LeaveAbnormalState();		//试图离开非正常状态
	virtual void EquipDisabled(int equip_mask, bool disable);
	virtual bool DecGp(int gp);
	virtual bool DecCp(int cp);
	virtual void ModifyCp(int cp);
	virtual int GetAddonRuneArrayPunchNum()
	{
		return _addonrune_array_punch_num;
	}
	virtual void SetAddonRuneArrayPunchNum(int num)
	{
		_addonrune_array_punch_num = num;
	}
	virtual int GetAddonRuneArrayNextRefreshTime()
	{
		return _addonrune_array_next_refresh_time;
	}
	virtual void SetAddonRuneArrayNextRefreshTime(int time)
	{
		_addonrune_array_next_refresh_time = time;
	}
	virtual void ForceSelectTarget(const XID & target)
	{
		((gplayer_controller*)_commander)->SelectTarget(target.id, true);
	}
	virtual void SetPlayerLimit(int index, bool b)
	{
		if(_player_limit.SetLimit(index, b))
			_runner->set_player_limit(index, b?1:0);
	}
	virtual bool GetPlayerLimit(int index)
	{
		return _player_limit.GetLimit(index);
	}
	virtual void UpdateMinItemExpireDate(int expire_date)
	{
		if(_min_item_expire_date <= 0)
			_min_item_expire_date = expire_date;
		else if(_min_item_expire_date > expire_date)
			_min_item_expire_date = expire_date;
	}
	
	virtual void DenyAttackCmd() { _commander->DenyCmd(controller::CMD_ATTACK);}
	virtual void AllowAttackCmd() { _commander->AllowCmd(controller::CMD_ATTACK);}
	virtual void DenyUseItemCmd(){_commander->DenyCmd(controller::CMD_USE_ITEM);}
	virtual void AllowUseItemCmd(){_commander->AllowCmd(controller::CMD_USE_ITEM);}
	virtual void DenyNormalAttackCmd(){_commander->DenyCmd(controller::CMD_NORMAL_ATTACK);}
	virtual void AllowNormalAttackCmd(){_commander->AllowCmd(controller::CMD_NORMAL_ATTACK);}
	virtual void DenyPetCmd(){_commander->DenyCmd(controller::CMD_PET);}
	virtual void AllowPetCmd(){_commander->AllowCmd(controller::CMD_PET);}
	
	virtual void KnockUp(float distance,int time);
	virtual bool SummonPet2(int pet_egg_id, int skill_level, int life_time);
	virtual bool SummonPlantPet(int pet_egg_id, int skill_level, int life_time, const XID & target, char force_attack);
	virtual bool CalcPetEnhance(int skill_level, extend_prop& prop, int& attack_degree, int& defend_degree);
	virtual bool PetSacrifice();
	virtual bool PlantSuicide(float distance, const XID & target, char force_attack);
	virtual void ExchangeHP(const XID& performer,int hp_ratio,int max_ratio);
	virtual bool TrickBattleTransform(int type) { return false;}
	virtual bool CanResurrect();
	virtual bool PlayerGetTrickBattleSurvivorPos() { return false;} 
public:
//逻辑操作函数群
	void CalcEquipmentInfo();		//计算装备代表的数据内容
	bool ObtainItem(int where, item_data * pData, bool isTask = false);//返回false表示这个data被使用了，不要释放
	void DropItemOnDeath(size_t drop_count_inv,size_t drop_count_equip);
	void ThrowDeadDropItem();
	bool ReturnToTown();
	bool SitDown();
	bool CanSitDown();
	void StandUp();
	void PurchaseItem(abase::pair<const item_data *, int> *pItem,size_t size,size_t money);
	bool ItemToMoney(size_t inv_index, int type, size_t count);
	inline bool UseItem(item_list & inv, int inv_index, int where, int item_type, size_t count)
	{
		bool bRst = inv[inv_index].IsBroadcastUseMsg();
		int rst = inv.UseItem(inv_index,this,count);
		if(rst >= 0)
		{
			ASSERT(rst == item_type);
			_runner->use_item(where,inv_index, item_type,count);
			if(bRst) _runner->use_item(item_type);
			return true;
		}
		return false;
	}
	
	inline bool UseItemWithTarget(item_list & inv, int inv_index, int where, int item_type,const XID& target, char force_attack )
	{
		bool bRst = inv[inv_index].IsBroadcastUseMsg();
		int count = 0;
		int rst = inv.UseItemWithTarget(inv_index,this,target, force_attack,count);
		if(rst >= 0)
		{
			ASSERT(rst == item_type);
			_runner->use_item(where,inv_index, item_type,count);
			if(bRst) _runner->use_item(item_type);
			return true;
		}
		return false;
	}
	
	inline bool UseItemWithTarget(int where,size_t inv_index,int item_type,const XID & target,char force_attack) //内部调用
	{
		ASSERT(where == IL_INVENTORY || where == IL_EQUIPMENT);
		item_list & inv = GetInventory(where);
		ASSERT(inv_index < inv.Size());
		if(inv[inv_index].type != item_type) return false;
		return UseItemWithTarget(inv,inv_index,where, item_type, target,force_attack);
	}

	inline bool UseItem(int where, size_t inv_index, int item_type,size_t count) //内部调用
	{
		ASSERT(where == IL_INVENTORY || where == IL_EQUIPMENT);
		item_list & inv = GetInventory(where);
		ASSERT(inv_index < inv.Size());
		if(inv[inv_index].type != item_type) return false;
		return UseItem(inv,inv_index,where,item_type, count);
	}
	int ThrowDart(const XID & target,int damage,float throw_range,char force_attack = false);
	void MakeDartAttack(int damage, float throw_range,attack_msg &attack,char force_attack);
	void RepairAllEquipment();
	void RepairEquipment(int where, size_t index);
	bool EmbedChipToEquipment(size_t chip,size_t equip);
	bool RechargeEquippedFlySword(size_t index, size_t count);
	bool RechargeFlySword(size_t element_index, size_t count,size_t fw_index,int fw_id);
	void LongJump(const A3DVECTOR &pos); 				//空间跳转
	bool LongJump(const A3DVECTOR &pos,int target_tag,int ctrl_id = 0); //穿越位面跳转
	void Swap(gplayer_imp * rhs);		//交换玩家数据，以更改玩家逻辑
	void IdentifyItemAddon(size_t index, size_t fee);
	bool RefineItemAddon(size_t index, int item_type, int rt_index);
	bool UpgradeDynSkill(size_t index, int item_type);
	bool TransferDynSkillLevel(size_t src_index,int src_type,size_t dst_index,int dst_type);	
	bool DecomposeDynskillEquip(size_t index, int item_type); 
	bool StartTravelSession(size_t min_time,size_t max_time, const A3DVECTOR & dest_pos,float speed,int vehicle);
	bool CompleteTravel(int vehicle,const A3DVECTOR & target);
	bool TestSanctuary();			//检查是否出于安全区
	int CheckPlayerMove(const A3DVECTOR & offset, int mode, int use_time);
	void SetCoolDownData(const void * buf, size_t size);
	bool CheckAndSetCoolDown(int idx, int msec);
	void SwitchFashionMode();
	bool RegionTransport(int rindex, int tag);
	void EnterResurrectReadyState(float exp_reduce);
	void EnterResurrectReadyState(float exp_reduce,int ratio);
	void RebuildAllInstanceData(int create_time);	  //重建所有的数据
	void RebuildInstanceKey();			  //重建所有的key
	bool GetInstanceKeyBuf(char * buf, size_t size);  //取得Instance Key buf
	bool SetInstanceKeyBuf(const void * buf, size_t size); //设置所有的instance key 
	int  CheckInstanceTimer(int tag);		  //检查是否可以进行副本重置，如果可以设置当前的timer
	void SetInstanceTimer(int tag);			  //设置进入副本的时间，用来限定是否可以进行副本重置的 
	void SaveInstanceKey(archive & ar);		  //保存副本key数据进入数据库
	void InitInstanceKey(int create_time, const void * buf , size_t size);	//从数据库初始化副本数据，只有在buf和size为0的时候create_time才有用
	void CosmeticSuccess(int ticket_inv_idx, int ticket_id, int result, unsigned int crc);
	void Say(const char * msg, int channel = GMSV::CHAT_CHANNEL_LOCAL);
	void GainMoneyWithDrop(size_t inc, bool log = true);
	void GainMoney(size_t inc);		//no drop
	void SpendMoney(size_t delta,bool log = true);
	bool CheckIncMoney(size_t inc);
	bool CheckDecMoney(size_t delta);
	void LeaveDoubleExpMode();
	int EnterDoubleExpMode(int time_mode, int timeout);	//返回当前可用的双倍时间
	void ActiveDoubleExpTime(int time);
	void TrashBoxOpen();
	void TrashBoxClose();
	void TryClearTBChangeCounter();

	bool CheckPlayerBindRequest();
	bool CheckPlayerBindInvite();
	bool EnterBindMoveState(const XID & target);
	bool EnterBindFollowState(const XID & target);
	void ReturnBindNormalState();
	void TestUnderWater();
	void UpdatePlayerLayer();

	bool TestCreatePet(size_t index);
	bool SummonPet(size_t index);
	bool BanishPet(size_t index);
	bool RecallPet();
	void SetPetSlotCapacity(size_t new_size, bool notify = true);
	size_t GetPetSlotCapacity();
	void DBSetPetData(size_t index, const void * data, size_t size);
	pet_data * GetPetData(size_t index);
	int ServiceConvertPetToEgg(size_t index);
	void SendPetCommand(int cur_target,int cmd,const void * buf, size_t size);
	void SetPetLeaderData(pet_leader_prop & data);
	void SayHelloToNPC(const XID & target);
	int ConvertPetToEgg(size_t slot_index);
	int ConvertPetDataToEggData(void * data, size_t size, pet_data * pData, const void * src_temp);
	int RegroupPropPoint(int str, int agi, int vit,int eng);	//洗点
	void SendFarCryChat(char channgel, const void * msg, size_t size,const void* data,size_t dsize);
	bool ResurrectPet(size_t index);
	void NotifyMasterInfoToPet(bool at_once = false);
	void FirstAcquireItem(int item);
	bool ChangePetName(size_t index,const char name[] , size_t name_len);
	bool ForgetPetSkill(int skill_id);
	int LearnPetSkill(int skill_id);
	void LeaveHome();
	bool EnterHome(int tag, int tid, const A3DVECTOR & pos);
	void HomeJump(int tid, const A3DVECTOR & pos);
	void DoTeamRelationTask(int reason);
	void WallowControl(int level, int p_time, int l_time, int h_time, int msg);
	void TaskSendMessage(int task_id, int channel, int param);
	void SetInventorySize(unsigned long size);
	int GetTaskCondition();
	void AddTaskFilter(int value,int time);
	void RemoveTaskFilter();
	void GetAUMailTask(int level,char ex_reward);
	void FactionWarBonusTask(int bonus);
	void TaskSetAlignment(int alignment);
	bool Produce2(const recipe_template * rt, int equip_id, int equip_inv_idx, unsigned short & crc, void **pItem);
	void SendAlignmentChat(char channgel, const void * msg, size_t size,const void* data,size_t dsize);
	void RemoveAllExpireItems();
	void SetItemExpireTime(item_data *pData);	
	inline int GetDisabledEquipMask() {return ((gplayer*)_parent)->disabled_equip_mask;}
	bool EnchantItem(size_t index, int item_type,int et_index);	
	bool UpgradeEnchantItem(size_t index,int item_type,int enchant_id);
	void OnTouchPointQuery(int64_t income,int64_t remain);
	void OnTouchPointCost(int64_t orderid,unsigned int cost,int64_t income,int64_t remain,int retcode);
	void OnAuAddupMoneyQuery(int64_t addupmoney);
	void UpdateDisplayTitle(TITLE_ID titleid);
	void OnObtainRareTitle(TITLE_ID titleid);
	void GetGiftCardTask(int retcode,int type); 
	
	bool PrepareTrickBattle();
	void EnterTrickBattle(int world_tag,int battle_id);
public:

//玩家操作函数群
//这些函数都是player的操作，所以参数可能是错误的
	int  PlayerGetItemInfo(int where, int index);
	int  PlayerGetItemInfoList(int where, size_t count , unsigned char *list);
	void PlayerGetInventory(int where);
	void PlayerGetInventoryDetail(int where);
	void PlayerGetTrashBoxInfo(bool detail);
	void PlayerExchangeInvItem(size_t idx1,size_t idx2);
	void PlayerMoveInvItem(size_t src,size_t dest,size_t count);
	void PlayerExchangeTrashItem(int where,size_t idx1,size_t idx2);
	void PlayerMoveTrashItem(int where,size_t src,size_t dest,size_t count);
	void PlayerTrashItemToInv(int where,size_t idx_tra, size_t idx_inv, size_t count);
	void PlayerInvItemToTrash(int where,size_t idx_inv, size_t idx_tra, size_t count);
	void PlayerExchangeTrashInv(int where,size_t idx_tra, size_t idx_inv);
	void PlayerExchangeTrashMoney(size_t inv_money, size_t tra_money);
	void PlayerDropInvItem(size_t index,size_t count,bool isProtected);
	void PlayerDropEquipItem(size_t index,bool isProtected);
	void PlayerExchangeEquipItem(size_t index1,size_t index2);
	void PlayerEquipItem(size_t index_inv, size_t index_equip);
	void PlayerMoveEquipItem(size_t index_inv, size_t index_equip);
	void PlayerGoto(const A3DVECTOR &pos);
	void PlayerDropMoney(size_t amount,bool isProtected);
	void PlayerGetProperty();
	void PlayerSetStatusPoint(size_t vit, size_t eng, size_t str, size_t agi);
	bool PlayerSitDown();
	bool PlayerStandUp();
	void PlayerRestartSession();
	void PlayerAssistSelect(const XID & cur_target);
	bool PlayerUseItem(int where, size_t inv_index, int item_type,size_t count);
	bool PlayerSitDownUseItem(int where, size_t inv_index, int item_type,size_t count);
	bool PlayerUseItemWithTarget(int where,size_t inv_index,int item_type,char force_attack);
	bool PlayerOpenPersonalMarket(size_t count, const char name[PLAYER_MAERKET_NAME_LEN], int * entry_list);
	bool PlayerTestPersonalMarket();
	bool PlayerDestroyItem(int where, size_t index, int item_type);
	void PlayerEnablePVPState();
	void PlayerDisablePVPState();
	void PlayerRegionTransport(int rindex, int tag);
	void PlayerLogout(int type);
	void PlayerDuelRequest(const XID & target);
	void PlayerDuelReply(const XID & target,int param);
	void PlayerBindRequest(const XID & target);
	void PlayerBindInvite(const XID & target);
	void PlayerBindRequestReply(const XID & target, int param);
	void PlayerBindInviteReply(const XID & target, int param);
	void PlayerBindCancel();
	int PlayerSummonPet(size_t index);
	int PlayerRecallPet();
	int PlayerBanishPet(size_t index);
	bool PlayerDoShopping(size_t item_count,const short * order);
	void PlayerNotifyForceAttack(char force_attack);
	void PlayerAddonRuneArrayPunch(unsigned char socket_pos);
   	void PlayerAddonRuneArrayInsert(unsigned char addonrune_pos, unsigned char socket_pos);
	void PlayerAddonRuneArrayClear(unsigned char hammer_pos, unsigned char socket_pos);	
	void PlayerAddonRuneArrayPowerUp(unsigned char power_stone_pos);
	bool TeamCongregateRequest(int reply_level_req, int reply_sec_level_req);
	bool FactionCongregateRequest(int reply_level_req, int reply_sec_level_req);
	void RecvCongregateRequest(char type, int sponsor, int world_tag, const A3DVECTOR& pos, int level_req, int sec_level_req);
	void PlayerCongregateReply(char type, char agree, int sponsor);
	void PlayerProduce2Choose(bool remain);
	bool Produce2ChooseExec(const recipe_template * rt, int equip_id, int equip_inv_idx, unsigned short crc, void **pItem);

	void PlayerTouchPointQuery();
	void PlayerTouchPointCost(unsigned int index,unsigned int type,unsigned int count,unsigned int price,unsigned int lots);
	void PlayerQueryTitle(int roleid);
	void PlayerChangeTitle(TITLE_ID titleid);
	
	int PlayerTrickBattleApply();
public:
//断线操作函数
	void LostConnection(int offline_type = PLAYER_OFF_OFFLINE);
	void KickOut() { LostConnection(PLAYER_OFF_KICKOUT); }
	void SendLogoutRequest(int type);

protected:
//私有的函数逻辑
	static int DoPlayerMarketTrade(const XID & trader,const XID & customer ,gplayer * pTrade, gplayer *pBuyer, const void * order, size_t length);		//向商店购买
	static int DoPlayerMarketPurchase(const XID & trader,const XID & customer,gplayer * pTrade, gplayer *pBuyer, const void * order, size_t length);		//向商店卖出
	void DoPlayerMarketTrade(player_stall::trade_request & req, gplayer_imp * pImp, size_t need_money);
	bool CheckMarketTradeRequest(player_stall::trade_request & req, size_t &need_money);
	bool CheckMarketTradeRequire(player_stall::trade_request & req, size_t need_money);
	bool CancelPersonalMarket();

	bool CheckMarketPurchaseRequest(player_stall::trade_request & req,size_t & total_price);
	bool CheckMarketPurchaseRequire(player_stall::trade_request & req,size_t total_price);
	void DoPlayerMarketPurchase(player_stall::trade_request & req, gplayer_imp * pImp, size_t total_price);

	int Repair(item & it,int where,int index);
	void RefreshEquipment();		//重新计算装备数据
	int SelectRandomArmor();		//选择出对哪个装备进行减少耐久度的选择
	bool EquipItem(size_t index_inv,size_t index_equip);	//装备物品
	void Logout(int type);			//登出操作

	void QueryOtherPlayerInfo1(size_t count, int id[]);
	void QueryNPCInfo1(size_t count, int id[]);

	inline int DispatchNormalMessage(world * pPlane, const MSG & msg)
	{
		if(!(gplayer*)_parent->IsZombie())
		{
			return MessageHandler(pPlane,msg);
		}
		else
		{
			return ZombieMessageHandler(pPlane,msg);
		}
	}
	void PutItemAfterTrade(item_list & backpack);
	void DropAllAfterTrade(item_list & backpack,size_t money);
	void AutoSaveData();
	int DoSwitch(const MSG & msg);
	void IncExp(int& exp,int& sp,float double_exp_sp_factor=1.0f, bool double_sp = false);	//直接加经验，不进行任何修正 其他函数都会到这里
	void ReceiveExp(int exp,int sp);			//直接加经验，不进行级别惩罚，但进行经验加成
	void ReceiveExp(const msg_exp_t & entry);		//会进行经验惩罚
	void ReceiveGroupExp(const A3DVECTOR &pos,int total_damage,int exp,int sp,int level,size_t count,int npcid, int npctag, float r, const msg_grpexp_t * list);
	void LevelUp();
	void PickupMoneyInTrade(size_t money);
	void PickupItemInTrade(const A3DVECTOR & pos,const void * data, size_t size,bool isTeam, int drop_id);
	void SendServiceRequest(int service_type, const void * buf, size_t length);
	void QueryServiceContent(int service_type);
	void ThrowInvItem(size_t index, size_t count, bool isProtected, unsigned char drop_type);
	void ThrowEquipItem(size_t index, bool isProtected,unsigned char drop_type);
	void ThrowMoney(size_t amount, bool isProtected);
	void ReduceSaveTimer(int counter) { _write_timer -= counter;}
	void AddonRuneArrayCheckPunchNum(int nowtime);
	
	template <int foo>
	inline void DoWeaponOperation()
	{
		bool is_update = false;
		_equipment[item::EQUIP_INDEX_WEAPON].AfterAttack(_equipment,_durability_expend_reduce,&is_update);
		if(is_update)
		{
			RefreshEquipment();
		}
	}
};

void TrySwapPlayerData(world * pPlane,const int cid[3],gplayer * pPlayer);

#endif

