#ifndef __ONLINEGAME_COMMON_PROTOCOL_H__
#define __ONLINEGAME_COMMON_PROTOCOL_H__

#include "types.h"

#pragma pack(1)

namespace S2C
{
	enum MOVE_MODE
	{
		MOVE_DIRECT = 0,
		MOVE_STAND,
	};

	namespace INFO
	{
		struct player_info_1
		{
			int cid;
			A3DVECTOR pos;
			unsigned short crc;
			unsigned short custom_crc;	//自定义数据的crc值
			unsigned char  dir;		//256的定点数表示度数
			unsigned char  sec_level;	//修真级别
			unsigned int   object_state;	//当前状态，第0位表示是否死亡
		};

		struct player_info_2			//name ,customize data 不常改变
		{
			unsigned char size;
			char *data;
		};

		struct player_info_3			//viewdata of equipments and special effect
		{
			unsigned char size;
			char *data;
		};

		struct player_info_4			//detail
		{
			unsigned short size;
			char *data;
		};
		struct player_info_00			//自己会经常改变的内容
		{
			short lvl;
			unsigned char combat_state;
			unsigned char sec_level;
			int hp;
			int max_hp;
			int mp;
			int max_mp;
		};
		struct self_info_00
		{
			short lvl;
			unsigned char combat_state;
			unsigned char sec_level;
			int hp;
			int max_hp;
			int mp;
			int max_mp;
			int exp;
			int sp;
			int ap;
		};

		struct npc_info
		{
			int nid;			//npc id
			int tid;			//template id
			A3DVECTOR pos;
			unsigned short seed;		// seed of customize data
			unsigned char dir;
			unsigned int  object_state;
		};

		struct npc_info_00
		{
			int hp;
			int max_hp;
		};

		struct matter_info_1
		{
			int mid;
			int tid;
			A3DVECTOR pos;
			unsigned char dir0;
			unsigned char dir1;
			unsigned char rad;
			unsigned char state;
			unsigned char value;
		};
		struct matter_info_2
		{
			int mid;
			unsigned char size;
			unsigned char *data;
		};

		struct self_info_1
		{
			int exp;
			int sp;
			int cid;
			A3DVECTOR pos;
			unsigned short crc;
			unsigned short custom_crc;	//自定义数据的crc值
			unsigned char  dir;		//256的定点数表示度数
			unsigned char  sec_level;	//修真级别
			unsigned int state;
		};

		struct object_invisible
		{
			single_data_header header;
			int id;
			int invisible_degree;
		};

		struct move_info
		{
			int cid;
			A3DVECTOR dest;
			unsigned short use_time;
			unsigned short speed;
			unsigned char  move_mode;
		};
		
		union  market_goods
		{
			struct 
			{
				int type;		//物品类型  如果是0 表示没有内容了
			}empty_item;
			struct 
			{
				int type;		//物品类型
				int count;		//剩余多少个 负数表示是买
				size_t price;		//单价
				unsigned short content_length;
				char *content;
			}item;

			struct 
			{
				int type;		//物品类型
				int count;		//剩余多少个 负数表示是买
				size_t price;		//单价
			}order_item;
		};
		
	}

	enum		//CMD
	{
		PLAYER_INFO_1,
		PLAYER_INFO_2,
		PLAYER_INFO_3,
		PLAYER_INFO_4,
		PLAYER_INFO_1_LIST,

		PLAYER_INFO_2_LIST,			//5
		PLAYER_INFO_3_LIST,
		PLAYER_INFO_23_LIST,
		SELF_INFO_1,
		NPC_INFO_LIST,

		MATTER_INFO_LIST,			//10
		NPC_ENTER_SLICE,
		PLAYER_ENTER_SLICE,
		OBJECT_LEAVE_SLICE,
		OBJECT_NOTIFY_POS,		//这个命令时暂时的？
		
		OBJECT_MOVE,				//15
		NPC_ENTER_WORLD,
		PLAYER_ENTER_WORLD,
		MATTER_ENTER_WORLD,
		PLAYER_LEAVE_WORLD,
		
		NPC_DEAD,				//20
		OBJECT_DISAPPEAR,
		OBJECT_START_ATTACK,			//已经作废 ，完全没有用
		SELF_STOP_ATTACK,			//
		SELF_ATTACK_RESULT,
		
		ERROR_MESSAGE,				//25	
		BE_ATTACKED,
		PLAYER_DEAD,
		BE_KILLED,
		PLAYER_REVIVAL,
		
		PICKUP_MONEY,				//30
		PICKUP_ITEM,
		PLAYER_INFO_00,
		NPC_INFO_00,
		OUT_OF_SIGHT_LIST,
		
		OBJECT_STOP_MOVE,			//35
		RECEIVE_EXP,
		LEVEL_UP,
		SELF_INFO_00,
		UNSELECT,

		SELF_ITEM_INFO,				//40
		SELF_ITEM_EMPTY_INFO,
		SELF_INVENTORY_DATA,
		SELF_INVENTORY_DETAIL_DATA,
		EXCHANGE_INVENTORY_ITEM,

		MOVE_INVENTORY_ITEM,			//45
		PLAYER_DROP_ITEM,
		EXCHANGE_EQUIPMENT_ITEM,
		EQUIP_ITEM,
		MOVE_EQUIPMENT_ITEM,	

		SELF_GET_EXT_PROPERTY,			//50
		SET_STATUS_POINT,
		SELECT_TARGET,
		PLAYER_EXTPROP_BASE,
		PLAYER_EXTPROP_MOVE,

		PLAYER_EXTPROP_ATTACK,			//55
		PLAYER_EXTPROP_DEFENSE,
		TEAM_LEADER_INVITE,
		TEAM_REJECT_INVITE,
		TEAM_JOIN_TEAM,

		TEAM_MEMBER_LEAVE,			//60
		TEAM_LEAVE_PARTY,
		TEAM_NEW_MEMBER,
		TEAM_LEADER_CANCEL_PARTY,
		TEAM_MEMBER_DATA,
							
		TEAMMATE_POS,				//65
		EQUIPMENT_DATA,			//用户的装备数据，影响表现
		EQUIPMENT_INFO_CHANGED,	
		EQUIPMENT_DAMAGED,		//装备损坏
		TEAM_MEMBER_PICKUP,		//队友捡起装备

		NPC_GREETING,				//70
		NPC_SERVICE_CONTENT,
		PURCHASE_ITEM,
		ITEM_TO_MONEY,	
		REPAIR_ALL,

		REPAIR,					//75
		RENEW,
		SPEND_MONEY,
		PICKUP_MONEY_IN_TRADE,
		PICKUP_ITEM_IN_TRADE,

		PICKUP_MONEY_AFTER_TRADE,		//80
		PICKUP_ITEM_AFTER_TRADE,
		GET_OWN_MONEY,
		OBJECT_ATTACK_ONCE,			//已经作废 ，完全没有用
		SELF_START_ATTACK,
	
		OBJECT_CAST_SKILL,			//85
		SKILL_INTERRUPTED,
		SELF_SKILL_INTERRUPTED,
		SKILL_PERFORM,
		OBJECT_BE_ATTACKED,			//已经作废 ，完全没有用

		SKILL_DATA,				//90
		PLAYER_USE_ITEM,
		EMBED_ITEM,
		CLEAR_EMBEDDED_CHIP,
		COST_SKILL_POINT,

		LEARN_SKILL,				//95
		OBJECT_TAKEOFF,
		OBJECT_LANDING,
		FLYSWORD_TIME_CAPACITY,
		OBTAIN_ITEM,

		PRODUCE_START,				//100
		PRODUCE_ONCE,
		PRODUCE_END,
		DECOMPOSE_START,
		DECOMPOSE_END,

		TASK_DATA,				//105
		TASK_VAR_DATA,
		OBJECT_START_USE,
		OBJECT_CANCEL_USE,
		OBJECT_USE_ITEM,

		OBJECT_START_USE_WITH_TARGET,		//110
		OBJECT_SIT_DOWN,
		OBJECT_STAND_UP,
		OBJECT_DO_EMOTE,
		SERVER_TIMESTAMP,

		NOTIFY_ROOT,				//115
		DISPEL_ROOT,
		INVADER_RISE,
		PARIAH_RISE,
		INVADER_FADE,

		OBJECT_ATTACK_RESULT,			//120
		BE_HURT,
		HURT_RESULT,
		SELF_STOP_SKILL,
		UPDATE_VISIBLE_STATE,

		OBJECT_STATE_NOTIFY,			//125
		PLAYER_GATHER_START,
		PLAYER_GATHER_STOP,
		TRASHBOX_PASSWD_CHANGED,
		TRASHBOX_PASSWD_STATE,

		TRASHBOX_OPEN,				//130
		TRASHBOX_CLOSE,	
		TRASHBOX_WEALTH,
		EXCHANGE_TRASHBOX_ITEM,
		MOVE_TRASHBOX_ITEM,
		
		EXCHANGE_TRASHBOX_INVENTORY,		//135
		INVENTORY_ITEM_TO_TRASH,
		TRASH_ITEM_TO_INVENTORY,
		EXCHANGE_TRASH_MONEY,
		ENCHANT_RESULT,

		SELF_NOTIFY_ROOT,			//140
		OBJECT_DO_ACTION,
		SELF_SKILL_ATTACK_RESULT,
		OBJECT_SKILL_ATTACK_RESULT,
		BE_SKILL_ATTACKED,

		PLAYER_SET_ADV_DATA,			//145
		PLAYER_CLR_ADV_DATA,
		PLAYER_IN_TEAM,		
		TEAM_APPLY_REQUEST,
		OBJECT_DO_EMOTE_RESTORE,

		CONCURRENT_EMOTE_REQUEST,		//150
		DO_CONCURRENT_EMOTE,			
		MATTER_PICKUP,
		MAFIA_INFO_NOTIFY,
		MAFIA_TRADE_START,
		
		MAFIA_TRADE_END,			//155
		TASK_DELIVER_ITEM,
		TASK_DELIVER_REPUTATION,
		TASK_DELIVER_EXP,
		TASK_DELIVER_MONEY,

		TASK_DELIVER_LEVEL2,			//160
		PLAYER_REPUTATION,
		IDENTIFY_RESULT,
		PLAYER_CHANGE_SHAPE,
		PLAYER_ENTER_SANCTUARY,

		PLAYER_LEAVE_SANCTUARY,			//165
		PLAYER_OPEN_MARKET,
		SELF_OPEN_MARKET,
		PLAYER_CANCEL_MARKET,
		PLAYER_MARKET_INFO,

		PLAYER_MARKET_TRADE_SUCCESS,		//170
		PLAYER_MARKET_NAME,
		PLAYER_START_TRAVEL,
		SELF_START_TRAVEL,
		PLAYER_COMPLETE_TRAVEL,

		GM_TOGGLE_INVINCIBLE,			//175
		GM_TOGGLE_INVISIBLE,
		SELF_TRACE_CUR_POS,
		OBJECT_CAST_INSTANT_SKILL,	
		ACTIVATE_WAYPOINT,

		PLAYER_WAYPOINT_LIST,			//180
		UNLOCK_INVENTORY_SLOT,
		TEAM_INVITE_PLAYER_TIMEOUT,
		PLAYER_ENABLE_PVP,
		PLAYER_DISABLE_PVP,

		PLAYER_PVP_COOLDOWN,			//185
		COOLDOWN_DATA,
		SKILL_ABILITY_NOTFIY,
		PERSONAL_MARKET_AVAILABLE,
		BREATH_DATA,

		PLAYER_STOP_DIVE,			//190
		TRADE_AWAY_ITEM,
		PLAYER_ENABLE_FASHION_MODE,
		ENABLE_FREE_PVP_MODE,
		OBJECT_IS_INVALID,

		PLAYER_ENABLE_EFFECT,			//195
		PLAYER_DISABLE_EFFECT,
		ENABLE_RESURRECT_STATE,		
		SET_COOLDOWN,
		CHANGE_TEAM_LEADER,		

		KICKOUT_INSTANCE,			//200
		PLAYER_COSMETIC_BEGIN,
		PLAYER_COSMETIC_END,
		COSMETIC_SUCCESS,
		OBJECT_CAST_POS_SKILL,

		CHANGE_MOVE_SEQ,			//205
		SERVER_CONFIG_DATA,
		PLAYER_RUSH_MODE,
		TRASHBOX_CAPACITY_NOTIFY,
		NPC_DEAD_2,

		PRODUCE_NULL,				//210
		ACTIVE_PVP_COMBAT_STATE,
		DOUBLE_EXP_TIME,
		AVAILABLE_DOUBLE_EXP_TIME,
		DUEL_RECV_REQUEST,

		DUEL_REJECT_REQUEST,			//215
		DUEL_PREPARE,
		DUEL_CANCEL,
		DUEL_START,
		DUEL_STOP,
		
		DUEL_RESULT,				//220
		PLAYER_BIND_REQUEST,
		PLAYER_BIND_INVITE,
		PLAYER_BIND_REQUEST_REPLY,
		PLAYER_BIND_INVITE_REPLY,

		PLAYER_BIND_START,			//225
		PLAYER_BIND_STOP,
		PLAYER_MOUNTING,
		PLAYER_EQUIP_DETAIL,
		ELSE_DUEL_START,

		PARIAH_DURATION,			//230
		PLAYER_GAIN_PET,
		PLAYER_FREE_PET,
		PLAYER_SUMMON_PET,
		PLAYER_RECALL_PET,

		PLAYER_START_PET_OP,			//235
		PLAYER_STOP_PET_OP,
		PLAYER_PET_RECV_EXP,
		PLAYER_PET_LEVELUP,
		PLAYER_PET_ROOM,

		PLAYER_PET_ROOM_CAPACITY,		//240
		PLAYER_PET_HONOR_POINT,
		PLAYER_PET_HUNGER_GAUGE,
		ENTER_BATTLEGROUND,
		TURRET_LEADER_NOTIFY,

		BATTLE_RESULT,				//245
		BATTLE_SCORE,
		PET_DEAD,
		PET_REVIVE,
		PET_HP_NOTIFY,

		PET_AI_STATE,				//250
		REFINE_RESULT,
		PET_SET_COOLDOWN,
		PLAYER_CHANGE_SPOUSE,
		PLAYER_WALLOW_INFO,
		
		PLAYER_CAST_RUNE_SKILL,		//255
		PLAYER_CAST_RUNE_INSTANT_SKILL,	
		COMMON_DATA_NOTIFY,
		COMMON_DATA_LIST,
		PLAYER_SET_INVENTORY_SIZE,
		
		PUBLIC_QUEST_INFO,		//260
		PUBLIC_QUEST_RANKS,
		PLAYER_SET_TASK_CONDITION,
		OBJECT_INVISIBLE,
		PLAYER_PVP_MODE,		

		PLAYER_EQUIP_DISABLED,		//265
		PLAYER_DIPLOMACY,	
		FACTION_RELATION_NOTIFY,
		TASK_DELIVER_DIPLOMACY,
		ADDONRUNE_ARRAY_PUNCH_NUM_CHANGE,

		CONGREGATE_REQUEST,		//270
		CONGREGATE_START,		
		REJECT_CONGREGATE,
		CANCEL_CONGREGATE,
		PLAYER_GHOST_COURAGE_POINT,
		
		SELF_ALIGNMENT_NOTIFY,	//275
		PLAYER_ALIGNMENT_CHANGED,
		FORBID_BE_SELECTED,
		SET_PLAYER_LIMIT,
		PLAYER_KNOCKBACK,

		PRODUCE2_ITEM_INFO,	//280
		QUERY_TOUCH_POINT,
		COST_TOUCH_POINT,
		QUERY_ADDUP_MONEY,
		ENCHANT_END,

		ENCHANT_UPGRADE_END, //285
		QUERY_TITLE,
		CHANGE_TITLE,	
		NOTIFY_TITLE_MODIFY,
		CHANGE_BODYSIZE,
		
		MODIFY_COOLDOWN,	//290
		PET_PROPERTY,		
		PLAYER_SUMMON_PLANT_PET,
		PLANT_PET_DISAPPEAR,
		PLANT_PET_HP_NOTIFY,
		
		USE_GIFTCARD_RESULT,//295
		PLAYER_APPLY_TRICK_BATTLE,
		PLAYER_PREPARE_TRICK_BATTLE,
		TRICKBATTLE_PERSONAL_SCORE,
		ENTER_TRICKBATTLE,
	
		TRICKBATTLE_RESULT,	//300
		BATTLE_FACTION_CHANGE,
		TRICKBATTLE_SURVIVOR_POS,
        CALC_NETWORK_DELAY,
        PRAY_DISTANCE_CHANGE,
	};

	enum 
	{
		//0
		ERR_SUCCESS,
		ERR_INVALID_TARGET,
		ERR_OUT_OF_RANGE,
		ERR_FATAL_ERR,
		ERR_COMMAND_IN_ZOMBIE,
		//5
		ERR_ITEM_NOT_IN_INVENTORY,
		ERR_ITEM_CANT_PICKUP,
		ERR_INVENTORY_IS_FULL,
		ERR_ITEM_CANNOT_EQUIP,
		ERR_CANNOT_ATTACK,
		//10
		ERR_TEAM_CANNOT_INVITE,
		ERR_TEAM_JOIN_FAILED,
		ERR_TEAM_ALREADY_INVITE,
		ERR_TEAM_INVITE_TIMEOUT,
		ERR_SERVICE_UNAVILABLE,
		//15
		ERR_SERVICE_ERR_REQUEST,
		ERR_OUT_OF_FUND,
		ERR_CANNOT_LOGOUT,
		ERR_CANNOT_USE_ITEM,
		ERR_TASK_NOT_AVAILABLE,
		//20
		ERR_SKILL_NOT_AVAILABLE,
		ERR_CANNOT_EMBED,
		ERR_CANNOT_LEARN_SKILL,
		ERR_CANNOT_HEAL_IN_COMBAT,
		ERR_CANNOT_RECHARGE,
		//25
		ERR_NOT_ENOUGH_MATERIAL,
		ERR_PRODUCE_FAILED,
		ERR_DECOMPOSE_FAILED,
		ERR_CANNOT_SIT_DOWN,
		ERR_CANNOT_EQUIP_NOW,
		//30
		ERR_MINE_HAS_BEEN_LOCKED,
		ERR_MINE_HAS_INVALID_TOOL,
		ERR_MINE_GATHER_FAILED,
		ERR_OTHER_SESSION_IN_EXECUTE,
		ERR_INVALID_PASSWD_FORMAT,
		//35
		ERR_PASSWD_NOT_MATCH,
		ERR_TRASH_BOX_NOT_OPEN,
		ERR_ENOUGH_MONEY_IN_TRASH_BOX,
		ERR_TEAM_REFUSE_APPLY,
		ERR_CONCURRENT_EMOTE_REFUSED,
		//40
		ERR_EQUIPMENT_IS_LOCKED,
		ERR_CANNOT_OPEN_PLAYER_MARKET,
		ERR_INVALID_ITEM,
		ERR_YOU_HAS_BEEN_BANISHED,
		ERR_CAN_NOT_DROP_ITEM,
		//45
		ERR_INVALID_PRIVILEGE,
		ERR_PLAYER_NOT_EXIST,
		ERR_CAN_NOT_DISABLE_PVP_STATE,
		ERR_CAN_NOT_UNLEARN_SKILL,
		ERR_COMMAND_IN_IDLE,
		//50
		ERR_COMMAND_IN_SEALED,
		ERR_LEVEL_NOT_MATCH,
		ERR_CANNOT_ENTER_INSTANCE,
		ERR_SKILL_IS_COOLING,
		ERR_OBJECT_IS_COOLING,
		//55
		ERR_CANNOT_FLY,
		ERR_CAN_NOT_RESET_INSTANCE,
		ERR_INVENTORY_IS_LOCKED,
		ERR_TOO_MANY_PLAYER_IN_INSTANCE,
		ERR_TOO_MANY_INSTANCE,
		//60
		ERR_FACTION_BASE_NOT_READY,
		ERR_FACTION_BASE_DENIED,
		ERR_CAN_NOT_JUMP_BETWEEN_INSTANCE,
		ERR_NOT_ENOUGH_REST_TIME,
		ERR_CANNOT_DUEL_TWICE,
		//65
		ERR_CREATE_DUEL_FAILED,
		ERR_INVALID_OPERATION_IN_COMBAT,
		ERR_INVALID_GENDER,
		ERR_INVALID_BIND_REQUEST,
		ERR_INVALID_BIND_REPLY,
		//70
		ERR_FORBIDDED_OPERATION,
		ERR_PET_IS_ALEARY_ACTIVE,
		ERR_PET_IS_NOT_EXIST,
		ERR_PET_IS_NOT_ACTIVE,
		ERR_PET_FOOD_TYPE_NOT_MATCH,
		//75
		ERR_BATTLEFIELD_IS_CLOSED,
		ERR_PET_CAN_NOT_BE_HATCHED,
		ERR_PET_CAN_NOT_BE_RESTORED,
		ERR_FACTION_IS_NOT_MATCH,
		ERR_CANNOT_QUERY_ENEMY_EQUIP,
		//80
		ERR_NPC_SERVICE_IS_BUSY,
		ERR_PET_CAN_NOT_MOUNT,
		ERR_CAN_NOT_RESET_PP,
		ERR_BATTLEFIELD_IS_FINISHED,
		ERR_HERE_CAN_NOT_DUEL,
		//85
		ERR_SUMMON_PET_INVALID_POS,
		ERR_CONTROL_TOO_MANY_TURRETS,
		ERR_CANNOT_SUMMON_DEAD_PET,
		ERR_PET_IS_NOT_DEAD,
		ERR_CANNOT_BIND_HERE,
		//90
		ERR_INVALID_PLAYER_CALSS,
		ERR_RUNE_IS_IN_EFFECT,
		ERR_REFINE_CAN_NOT_REFINE,
		ERR_PET_SKILL_IN_COOLDOWN,
		ERR_CAN_NOT_JUMP_TO_SPOUSE,
		//95
		ERR_OPERTION_DENYED_IN_INVISIBLE,
		ERR_DYNSKILL_CAN_NOT_UPGRADE,
		ERR_DYNSKILL_UPGRADE_LEVEL,
		ERR_DYNSKILL_CAN_NOT_TRANSFER,
		ERR_DYNSKILL_TRANSFER_LEVEL,
		//100
		ERR_DYNSKILL_TRANSFER_LEAK,
		ERR_ADDONRUNE_ARRAY_POS_WRONG,	//符文书孔的位置错误
		ERR_ADDONRUNE_ARRAY_EMPTY,	//玩家没有装备符文书
		ERR_ADDONRUNE_ARRAY_USE_ITEM_POS_WRONG,	//符文书使用的物品索引错误
		ERR_ADDONRUNE_ARRAY_USE_ITEM_TYPE_WRONG,	//符文书使用的物品类型错误
		//105
		ERR_ADDONRUNE_ARRAY_PUNCH_WRONG,	//符文书开孔错误
		ERR_ADDONRUNE_ARRAY_INSERT_WRONG,	//符文书镶嵌符文错误
		ERR_ADDONRUNE_ARRAY_POWER_UP_WRONG,	//符文书充能错误
		ERR_ADDONRUNE_ARRAY_CLEAR_WRONG,	//符文书清除符文错误
		ERR_DYNSKILL_TRANSFER_TYPE,
		//110
		ERR_DYNSKILL_CAN_NOT_DECOMPOSE,
		ERR_ENCHANT_CAN_NOT_ENCHANT,
		ERR_ENCHANT_CAN_NOT_UPDATE,
		ERR_GIFTCARD_SIZE_ILLEGAL,
		ERR_MINE_NOT_OWNER,
		//115
		ERR_OPERATE_COOLING
	
	};

	enum
	{
		DROP_TYPE_GM,
		DROP_TYPE_PLAYER,
		DROP_TYPE_TAKEOUT,
		DROP_TYPE_TASK,
		DROP_TYPE_RECHARGE,
		DROP_TYPE_DESTROY,
		DROP_TYPE_DEATH,
		DROP_TYPE_PRODUCE,
		DROP_TYPE_DECOMPOSE,
		DROP_TYPE_TRADEAWAY,
		DROP_TYPE_RESURRECT,
		DROP_TYPE_USE,
		DROP_TYPE_RUNE,
		DROP_TYPE_EXPIRE,
	};

	namespace CMD
	{
		using namespace INFO;

		struct player_enter_slice	//player进入可见区域
		{	
			single_data_header header;
			player_info_1 data;
		};

		struct npc_enter_slice
		{
			single_data_header header;
			npc_info data;
		};

		struct leave_slice	//player离开可见区域
		{	
			single_data_header header;
			int id;
		};

		struct notify_pos		//player更新位置
		{	
			single_data_header header;
			A3DVECTOR pos;
			int tag;
		};

		struct self_info_1
		{
			single_data_header header;
			INFO::self_info_1 info;
		};

		struct	player_info_1_list 		//player list
		{
			multi_data_header header;
			player_info_1 *list;
		};

		struct player_info_2_list 
		{
			multi_data_header header;
			/*
			   struct		//假设的代码，实际上由于info2是变长的结构，所以无法这样组织
			   {
			   int cid;
			   player_info_2 info;
			   }list[];
			 */
			char data[1];
		};

		struct player_info_3_list 
		{
			multi_data_header header;
			/*
			   struct		//假设的代码，实际上由于info3是变长的结构，所以无法这样组织
			   {
			   int cid;
			   player_info_3 info;
			   }list[];
			 */
			char data[1];
		};

		struct player_info_23_list 
		{
			multi_data_header header;
			/*
			   struct		//假设的代码，实际上由于info2/3是变长的结构，所以无法这样组织
			   {
			   int cid;
			   player_info_2 info2;
			   player_info_3 info3;
			   }list[];
			 */
			char data[1];
		};

		struct	npc_info_list 		// npc list
		{
			multi_data_header header;
			npc_info list[1];
		};

		struct matter_info_list
		{
			multi_data_header header;
			matter_info_1 list[1];
		};

		struct matter_enter_world
		{
			single_data_header header;
			matter_info_1 data;
		};

		struct npc_enter_world
		{
			single_data_header header;
			npc_info info;
		};

		struct player_info_00
		{
			single_data_header header;
			int pid;
			INFO::player_info_00 info;
		};

		struct self_info_00
		{
			single_data_header header;
			INFO::self_info_00 info;
			
		};

		struct npc_info_00
		{
			single_data_header header;
			int nid;
			INFO::npc_info_00 info;
		};
		
		struct object_move
		{
			single_data_header header;
			move_info data;
		};
		struct player_enter_world
		{
			single_data_header header;
			player_info_1	info;
		};
		struct player_leave_world
		{
			single_data_header header;
			int	   cid;
		};
		struct player_select_target
		{
			single_data_header header;
			int	id;
		};

		struct npc_dead
		{
			single_data_header header;
			int	   nid;
			int 	   attacker;
		};
		struct object_disappear
		{
			single_data_header header;
			int	   nid;
		};
		struct object_start_attack
		{
			single_data_header header;
			int	oid;
			int	tid;	//target id
			unsigned char	attack_speed;
		};

		struct self_start_attack
		{
			single_data_header header;
			int	tid;	//target id
			unsigned short ammo_remain;
			unsigned char attack_speed;
		};
		struct self_stop_attack
		{	
			single_data_header header;
			int	flag;
		};

		struct self_attack_result 
		{
			single_data_header header;
			int 	target_id;
			int	damage;			//如果是0表示没有击中
			int attack_flag;	//标记该攻击是否有攻击优化符和防御优化符和重击发生
			unsigned char speed;
		};

		struct self_skill_attack_result 
		{
			single_data_header header;
			int 	target_id;
			int 	skill_id;
			int	damage;			//如果是0表示没有击中
			int attack_flag;	//标记该攻击是否有攻击优化符和防御优化符和重击发生
			unsigned char speed;
		};
		
		struct hurt_result //hurt_result
		{
			single_data_header header;
			int 	target_id;
			int	damage;
		};

		struct object_attack_result
		{
			single_data_header header;
			int attacker_id;
			int target_id;
			int damage;
			int attack_flag;	//标记该攻击是否有攻击优化符和防御优化符和重击发生
			char speed;			//攻击速度
			
		};

		struct object_skill_attack_result
		{
			single_data_header header;
			int attacker_id;
			int target_id;
			int skill_id;
			int damage;
			int attack_flag;	//标记该攻击是否有攻击优化符和防御优化符和重击发生
			char speed;			//攻击速度
			
		};

		struct error_msg
		{
			single_data_header header;
			int  msg;
		};

		struct be_attacked
		{
			single_data_header header;
			int 	attacker_id;
			int 	damage;
			unsigned char eq_index; //高位代表这次攻击是不是应该变橙色
			int attack_flag;	//标记该攻击是否有攻击优化符和防御优化符和重击发生
			char speed;			//攻击速度
		};

		struct be_skill_attacked
		{
			single_data_header header;
			int 	attacker_id;
			int 	skill_id;
			int 	damage;
			unsigned char eq_index; //高位代表这次攻击是不是应该变橙色
			int attack_flag;	//标记该攻击是否有攻击优化符和防御优化符和重击发生
			char speed;			//攻击速度
		};


		struct be_hurt
		{
			single_data_header header;
			int 	attacker_id;
			int 	damage;
			unsigned char invader;
		};
		
		struct player_dead
		{
			single_data_header header;
			int  killer;
			int  player;
		};
		struct be_killed
		{
			single_data_header header;
			int  killer;
			A3DVECTOR pos;
		};

		struct player_revival
		{
			single_data_header header;
			int id;
			short type;	//复活的类型 0 回城复活，1 开始复活 2：复活完全完成
			A3DVECTOR pos;
		};
		struct player_pickup_money
		{
			single_data_header header;
			int amount;
		};
		struct player_pickup_item
		{
			single_data_header header;
			int type;
			unsigned short amount;
			unsigned short slot_amount;
			unsigned char where;		//在哪个包裹栏，0 标准，2 任务，1 装备
			unsigned char index;		//最后部分放在哪个位置
		};

		struct player_purchase_item
		{
			single_data_header header;
			size_t cost;
			unsigned char type;		//表示顾客买入还是卖出
			unsigned short item_count;
			struct
			{
				int item_id;
				unsigned short count;
				unsigned short inv_index;
				unsigned char  stall_index;
			} item_list[];
		};
		
		struct OOS_list
		{
			single_data_header header;
			unsigned int count;
			int id_list[1];
		};
		struct object_stop_move
		{
			single_data_header header;
			int id;
			A3DVECTOR pos;
			unsigned short speed;
			unsigned char dir;
			unsigned char move_mode;
		};
		struct receive_exp
		{
			single_data_header header;
			unsigned short exp;
			unsigned short sp;
		};

		struct level_up
		{
			single_data_header header;
			int id;
		};

		struct unselect 
		{
			single_data_header header;
		};
		
		struct self_item_info
		{
			single_data_header header;
			unsigned char where;
			unsigned char index;
			int type;
			int proc_type;
			size_t count;
			//size_t pile_limit;
			//int equip_mask;
			//int guid1;
			//int guid2;
			//int price;
			unsigned short crc;
			unsigned short content_length;
			char *content;
		};
		struct self_item_empty_info
		{
			single_data_header header;
			unsigned char where;
			unsigned char index;
		};
		struct self_inventory_data
		{
			single_data_header header;
			unsigned char where;
			unsigned char inv_size;
			size_t content_length;
			char *content;
		};

		struct self_inventory_detail_data
		{
			single_data_header header;
			unsigned char where;
			unsigned char inv_size;
			size_t content_length;
			char *content;
		};

		struct  exchange_inventory_item
		{
			single_data_header header;
			unsigned char index1;
			unsigned char index2;
		};
		
		struct move_inventory_item
		{
			single_data_header header;
			unsigned char src;
			unsigned char dest;
			unsigned short count;
		};

		struct player_drop_item
		{
			single_data_header header;
			unsigned char where;
			unsigned char index;
			unsigned short count;
			int type;
			unsigned char drop_type;
		};
		struct exchange_equipment_item
		{
			single_data_header header;
			unsigned char index1;
			unsigned char index2;
		};

		struct equip_item
		{
			single_data_header header;
			unsigned char index_inv;
			unsigned char index_equip;
			unsigned short count_inv;
			unsigned short count_equip;
		};

		struct move_equipment_item
		{
			single_data_header header;
			unsigned char index_inv;
			unsigned char index_equip;
			unsigned short amount;
		};

		struct self_get_property
		{
			single_data_header header;
			unsigned int index_inv;
		//	extend_prop prop;		//不想引用头文件，所以注释掉了
			int crit_rate; 
			int penetration;
			int resilience;
			int invisible_degree;
			int anti_invisible_degree;
			int attack_degree;	//攻击等级
			int defend_degree;	//防御等级
			int armor_pierce;	//护甲穿透
			int magic_pierce;	//法术穿透
			int crit_damage_bonus;	//暴击伤害加成
			int hp_gen;			//生命回复速度
			int mp_gen;			//真气回复速度
			int gp_gen;			//魂力回复速度
			int exp_gen;		//经验加成系数
			int sp_gen;			//元神加成系数
			int durability_dec;	//装备损耗降低系数
			int debuff_attack;	//负面状态命中系数
			int debuff_dodge;	//负面状态闪避系数
		};

		struct set_status_point
		{
			single_data_header header;
			size_t vit;
			size_t eng;
			size_t str;
			size_t agi;
			size_t remain_point;
		};

		struct player_extprop_base
		{
			single_data_header header;
			int id;
			int vitality;		//命
			int energy;		//神
			int strength;		//力
			int agility;		//敏
			int max_hp;		//最大hp
			int max_mp;		//最大mp
			int hp_gen;		//hp恢复速度
			int mp_gen;		//mp恢复速度
		};

		struct player_extprop_move
		{
			single_data_header header;
			int id;
			float walk_speed;	//行走速度 单位  m/s
			float run_speed;	//奔跑速度 单位  m/s
			float swim_speed;	//游泳速度 单位  m/s
			float flight_speed;	//飞行速度 单位  m/s
		};

		struct player_extprop_attack
		{
			single_data_header header;
			int id;
			int attack;		//攻击率 attack rate
			int damage_low;		//最低damage
			int damage_high;	//最大物理damage
			int attack_speed;	//攻击时间间隔 以tick为单位
			float attack_range;	//攻击范围
			struct 			//物理攻击附加魔法伤害
			{
				int damage_low;
				int damage_high;
			} addon_damage[5];		
			int damage_magic_low;		//魔法最低攻击力
			int damage_magic_high;		//魔法最高攻击力
		};

		struct player_extprop_defense
		{
			single_data_header header;
			int id;
			int resistance[5];	//魔法抗性
			int defense;		//防御力
			int armor;		//闪躲率（装甲等级）
		};
		
		struct team_leader_invite
		{
			single_data_header header;
			int leader;
			int seq;
			short pickup_flag;
		};

		struct team_reject_invite
		{
			single_data_header header;
			int member;
		};

		struct team_join_team
		{
			single_data_header header;
			int leader;
			short pickup_flag;
		};

		struct  team_member_leave
		{
			single_data_header header;
			int leader;
			int member;
			short type;
		};
		
		//表明自己离开了队伍
		struct team_leave_party
		{
			single_data_header header;
			int leader;
			short type;
		};

		struct team_new_member
		{
			single_data_header header;
			int member;
		};

		struct team_leader_cancel_party
		{
			single_data_header header;
			int leader;
		};

		struct team_member_data
		{
			single_data_header header;
			unsigned char member_count;
			unsigned char data_count;
			int leader;
			struct 
			{
				int id;
				short level;
				unsigned char combat_state;
				unsigned char sec_level;
				char wallow_level;
				int hp;
				int mp;
				int max_hp;
				int max_mp;
			} data[1];
		};

		struct teammate_pos
		{
			single_data_header header;
			int id;
			A3DVECTOR pos;
			int tag;
		};

		struct send_equipment_info
		{
			single_data_header header;
			unsigned short crc;
			int id;		//who
			unsigned int mask;
			struct 
			{
				short item;
				short mask;
			}data[];	//0 ~ 16
		};
		
		struct equipment_info_changed
		{
			single_data_header header;
			unsigned short crc;
			int id;		//who
			unsigned int mask_add;
			unsigned int mask_del;
			struct 
			{
				short item;
				short mask;
			}data_add[];	//0 ~ 16
		};

		struct equipment_damaged
		{
			single_data_header header;
			unsigned char index;
		};

		struct team_member_pickup
		{
			single_data_header header;
			int id;
			int type;
			int count;
		};

		struct npc_greeting
		{
			single_data_header header;
			int id;
		};

		struct npc_service_content
		{
			single_data_header header;
			int id;
			int type;	//服务的类型
			size_t length;
			char *data;
		};

		struct item_to_money
		{
			single_data_header header;
			unsigned short index;		//在包裹栏里的索引号码
			int type;			//物品的类型
			size_t count;
			size_t money;
		};

		struct repair_all
		{
			single_data_header header;
			size_t cost;
		};
		
		struct repair
		{
			single_data_header header;
			unsigned char where;
			unsigned char index;
			size_t cost;
		};

		struct renew
		{
			single_data_header header;
		};

		struct spend_money
		{
			single_data_header header;
			size_t cost;
		};

		struct player_pickup_money_in_trade
		{
			single_data_header header;
			int amount;
		};
		struct player_pickup_item_in_trade
		{
			single_data_header header;
			int type;
			unsigned short amount;
		};

		struct player_pickup_money_after_trade
		{
			single_data_header header;
			size_t amount;
		};
		struct player_pickup_item_after_trade
		{
			single_data_header header;
			int type;
			unsigned short amount;
			unsigned short slot_amount;
			unsigned short index;
		};
		struct get_own_money
		{	
			single_data_header header;
			size_t amount;
			size_t capacity;
		};
		struct object_attack_once
		{
			single_data_header header;
			unsigned char arrow_dec;
		};

		struct object_cast_skill
		{
			single_data_header header;
			int caster;
			int target;
			int skill;
			unsigned short time;
			unsigned char level;
		};

		struct skill_interrupted
		{
			single_data_header header;
			int caster;
		};

		struct self_skill_interrupted
		{
			single_data_header header;
			unsigned char reason;
		};

		struct skill_perform
		{
			single_data_header header;
		};

		struct object_be_attacked
		{
			single_data_header header;
			int id;
		};
		
		struct skill_data
		{
			single_data_header header;
			char *content;
		};

		struct player_use_item
		{
			single_data_header header;
			unsigned char where;
			unsigned char index;
			int item_id;
			unsigned short use_count;
		};

		struct embed_item
		{
			single_data_header header;
			unsigned char chip_idx;
			unsigned char equip_idx;
		};

		struct clear_embedded_chip
		{
			single_data_header header;
			unsigned short equip_idx;
			size_t  cost;
		};

		struct cost_skill_point
		{
			single_data_header header;
			int skill_point;
		};

		struct learn_skill
		{
			single_data_header header;
			int skill_id;
			int skill_level;
		};

		struct object_takeoff
		{
			single_data_header header;
			int object_id;
		};

		struct object_landing
		{
			single_data_header header;
			int object_id;
		};

		struct flysword_time_capacity
		{
			single_data_header header;
			unsigned char where;
			unsigned char index;
			int cur_time;
		};

		struct player_obtain_item
		{
			single_data_header header;
			int type;
			unsigned short amount;
			unsigned short slot_amount;
			unsigned char where;		//在哪个包裹栏，0 标准，2 任务，1 装备
			unsigned char index;		//最后部分放在哪个位置
		};

		struct produce_start
		{
			single_data_header header;
			unsigned short use_time;
			unsigned short count;
			int type;
		};

		struct produce_once
		{
			single_data_header header;
			int type;
			unsigned short amount;
			unsigned short slot_amount;
			unsigned char where;		//在哪个包裹栏，0 标准，2 任务，1 装备
			unsigned char index;		//最后部分放在哪个位置
		};
		
		struct produce_end
		{
			single_data_header header;
		};

		struct decompose_start
		{
			single_data_header header;
			unsigned short use_time;
			int type;
		};

		struct decompose_end
		{
			single_data_header header;
		};

		struct task_data
		{
			single_data_header header;
			size_t active_list_size;
			char active_list[1];
			size_t finished_list_size;
			char finished_list[1];
			size_t finished_time_size;
			char finished_time[1];
		};

		struct task_var_data
		{
			single_data_header header;
			size_t size;
			char data[1];
		};

		struct object_start_use
		{
			single_data_header header;
			int user;
			int item;
			unsigned short time;
		};
		
		struct object_cancel_use
		{
			single_data_header header;
			int user;
		};

		struct object_use_item
		{
			single_data_header header;
			int user;
			int item;
		};
		
		struct object_start_use_with_target
		{
			single_data_header header;
			int user;
			int target;
			int item;
			unsigned short time;
		};

		struct object_sit_down
		{
			single_data_header header;
			int id;
		//		A3DVECTOR pos; $$$$$$$$$$$$$
		};

		struct object_stand_up
		{
			single_data_header header;
			int id;
		};

		struct object_do_emote
		{
			single_data_header header;
			int id;
			unsigned short emotion;
		};

		struct server_timestamp
		{
			single_data_header header;
			int timestamp;
			int lua_version;
		};

		struct notify_root
		{
			single_data_header header;
			int id;
			A3DVECTOR pos;
		};

		struct self_notify_root
		{
			single_data_header header;
			A3DVECTOR pos;
			unsigned char type;
		};

		struct dispel_root
		{
			single_data_header header;
			unsigned char type;
		};

		struct invader_rise
		{
			single_data_header header;
			int id;
		};

		struct pariah_rise
		{
			single_data_header header;
			int id;
			char pariah_state;
		};

		struct invader_fade
		{
			single_data_header header;
			int id;
		};

		struct self_stop_skill
		{
			single_data_header header;
		};

		struct update_visible_state
		{
			single_data_header header;
			int oid;
			unsigned int newstate;
			unsigned int newstate2;
			unsigned int newstate3;
			unsigned int newstate4;
		};

		struct object_state_notify
		{
			single_data_header header;
			int oid;
			unsigned short scount;
			unsigned short *state;
			unsigned short pcount;
			int *param;
		};

		struct player_gather_start
		{
			single_data_header header;
			int pid;		//player id
			int mid;		//mine id
			unsigned char use_time; //use time in sec;
		};

		struct player_gather_stop
		{
			single_data_header header;
			int pid;		//player id
		};

		struct trashbox_passwd_changed
		{
			single_data_header header;
			unsigned char has_passwd;
		};

		struct trashbox_passwd_state
		{
			single_data_header header;
			unsigned char has_passwd;
		};
		
		struct trashbox_open
		{
			single_data_header header;
			unsigned short trashbox_size;
			unsigned short trashbox2_size;
			unsigned short trashbox3_size;
		};

		struct trashbox_close
		{
			single_data_header header;
		};

		struct trashbox_wealth
		{
			single_data_header header;
			size_t money;
		};

		struct exchange_trashbox_item
		{
			single_data_header header;
			unsigned char where;
			unsigned char idx1;
			unsigned char idx2;
		};
		struct move_trashbox_item
		{
			single_data_header header;
			unsigned char where;
			unsigned char src;
			unsigned char dest;
			size_t amount;
		};
		
		struct exchange_trashbox_inventory
		{
			single_data_header header;
			unsigned char where;
			unsigned char idx_tra;
			unsigned char idx_inv;
		};
		
		struct trash_item_to_inventory
		{
			single_data_header header;
			unsigned char where;
			unsigned char src;
			unsigned char dest;
			size_t amount;
		};
		
		struct inventory_item_to_trash
		{
			single_data_header header;
			unsigned char where;
			unsigned char src;
			unsigned char dest;
			size_t amount;
		};
		
		struct exchange_trash_money
		{
			single_data_header header;
			int inv_delta;
			int tra_delta;
		};

		struct enchant_result
		{
			single_data_header header;
			int 	caster;
			int 	target;
			int 	skill;
			char 	level;
			char	orange_name;
			int 	at_state;
		};
		
		struct object_do_action
		{
			single_data_header header;
			int id;
			unsigned char emotion;
		};

		struct player_set_adv_data
		{
			single_data_header header;
			int id;
			int data1;
			int data2;
			
		};

		struct player_clr_adv_data 
		{
			single_data_header header;
			int id;
		};

		struct player_in_team
		{
			single_data_header header;
			int id;
			unsigned char state;	// 0 no team 1, leader, 2 member
		};

		struct team_apply_request
		{
			single_data_header header;
			int id;			//who
		};
		
		struct object_do_emote_restore
		{
			single_data_header header;
			int id;
			unsigned short emotion;
		};

		struct concurrent_emote_request
		{
			single_data_header header;
			int id;
			unsigned short emotion;
		};

		struct do_concurrent_emote 
		{
			single_data_header header;
			int id1;
			int id2;
			unsigned short emotion;
		};

		struct matter_pickup
		{
			single_data_header header;
			int matter_id;
			int who;
		};

		struct mafia_info_notify
		{
			single_data_header header;
			int pid;
			int mafia_id;
			char mafia_rank;
		};

		struct mafia_trade_start
		{
			single_data_header header;
		};

		struct mafia_trade_end
		{
			single_data_header header;
		};
		
		struct task_deliver_item
		{
			single_data_header header;
			int type;
			unsigned short amount;
			unsigned short slot_amount;
			unsigned char where;		//在哪个包裹栏，0 标准，2 任务，1 装备
			unsigned char index;		//最后部分放在哪个位置
		};

		struct task_deliver_reputaion
		{
			single_data_header header;
			int delta;
			int cur_reputaion;
		};

		struct task_deliver_exp
		{
			single_data_header header;
			int exp;
			int sp;
		};

		struct task_deliver_money
		{
			single_data_header header;
			size_t amount;
			size_t cur_money;
		};

		struct task_deliver_level2
		{
			single_data_header header;
			int level2;
		};

		struct task_deliver_diplomacy
		{
			single_data_header header;
			int delta;
			int cur_diplomacy;
		};
		
		struct player_reputation
		{
			single_data_header header;
			int reputation;
		};

		struct identify_result
		{
			single_data_header header;
			char index;
			char result;	//0 	
		};

		struct player_change_shape
		{
			single_data_header header;
			int pid;
			char shape;
		};

		struct player_enter_sanctuary
		{
			single_data_header header;
		};

		struct player_leave_sanctuary
		{
			single_data_header header;
		};

		struct player_open_market
		{
			single_data_header header;
			int pid;
			unsigned char market_crc;
			unsigned char name_len;
			char *name;		//最多28
		};

		struct self_open_market
		{
			single_data_header header;
			unsigned short count;
			struct 
			{
				int type;		//物品类型
				unsigned short index;	//如果是0xFFFF，表示是购买
				unsigned short count;	//卖多少个
				size_t price;		//单价
			} item_list;
			
		};

		struct player_cancel_market
		{
			single_data_header header;
			int pid;
		};

		struct player_market_info
		{
			single_data_header header;
			int pid;
			int market_id;
			size_t count;
			market_goods *item_list;
		};

		struct player_market_trade_success
		{
			single_data_header header;
			int trader;
		};

		struct player_market_name
		{
			single_data_header header;
			int pid;
			unsigned char market_crc;
			unsigned char name_len;
			char *name;	//最多28字节
		};

		struct player_start_travel
		{
			single_data_header header;
			int pid;
			unsigned char vehicle;
		};

		struct self_start_travel
		{
			single_data_header header;
			float speed;
			A3DVECTOR dest;
			int line_no;
			unsigned char vehicle;
		};

		struct player_complete_travel
		{
			single_data_header header;
			int pid;
			unsigned char vehicle;
		};

		struct gm_toggle_invisible
		{
			single_data_header header;
			unsigned char is_visible;
		};

		struct gm_toggle_invincible
		{
			single_data_header header;
			unsigned char is_invincible;
		};

		struct self_trace_cur_pos
		{
			single_data_header header;
			A3DVECTOR pos;
			unsigned short seq;
		};

		struct object_cast_instant_skill
		{
			single_data_header header;
			int id;
			int target;
			int skill;
			unsigned char level;
		};

		struct activate_waypoint
		{
			single_data_header header;
			unsigned short waypoint;
		};

		struct player_waypoint_list
		{
			single_data_header header;
			size_t count;
			unsigned short *list;
		};
		
		struct unlock_inventory_slot
		{
			single_data_header header;
			unsigned char where;
			unsigned short index;
		};

		struct team_invite_timeout
		{
			single_data_header header;
			int who;
		};

		struct player_enable_pvp
		{
			single_data_header header;
			int who;
		};

		struct player_disable_pvp
		{
			single_data_header header;
			int who;
		};

		struct player_pvp_cooldown
		{
			single_data_header header;
			int cooldown_time;
			int max_cooldown_time;
		};

		struct cooldown_data
		{
			single_data_header header;
			unsigned short count;
			struct
			{
				unsigned short idx;
				int cooldown;
			}list[1];
		};

		struct skill_ability_notify
		{
			single_data_header header;
			int skill_id;
			int skill_ability;
		};

		struct personal_market_available
		{
			single_data_header header;
		};

		struct breath_data
		{
			single_data_header header;
			int breath;
			int breath_capacity;
		};

		struct player_stop_dive
		{
			single_data_header header;
		};

		struct trade_away_item
		{
			single_data_header header;
			short inv_index;
			int item_type;
			size_t item_count;
			int buyer;
		};

		struct player_enable_fashion_mode
		{
			single_data_header header;
			int who;
			unsigned char is_enable;
		};

		struct enable_free_pvp_mode
		{
			single_data_header header;
			unsigned char is_enable;
		};

		struct object_is_invalid
		{
			single_data_header header;
			int id;
		};

		struct player_enable_effect
		{
			single_data_header header;
			short effect;
			int id;
		};

		struct player_disable_effect
		{
			single_data_header header;
			short effect;
			int id;
		};
		
		struct enable_resurrect_state
		{
			single_data_header header;
			float exp_reduce;
		};

		struct set_cooldown
		{
			single_data_header header;
			int cooldown_index; 
			int cooldown_time;
		};

		struct change_team_leader
		{
			single_data_header header;
			int old_leader; 
			int new_leader;
		};

		struct kickout_instance
		{
			single_data_header header;
			int instance_tag; 
			char reason;
			int timeout;		//如果是-1表示取消此次踢出
		};

		struct player_cosmetic_begin
		{
			single_data_header header;
			unsigned short index;
		};

		struct player_cosmetic_end
		{
			single_data_header header;
			unsigned short index;
		};

		struct cosmetic_success
		{
			single_data_header header;
			unsigned short crc;
			int id;
		};

		struct object_cast_pos_skill
		{
			single_data_header header;
			int id;
			A3DVECTOR pos;
			int skill;
			unsigned short time;
			unsigned char level;
		};

		struct change_move_seq
		{
			single_data_header header;
			unsigned short seq;
		};

		struct server_config_data
		{
			single_data_header header;
			int world_tag;
			int region_time;
			int precinct_time;
		};

		struct player_rush_mode
		{
			single_data_header header;
			char is_active;
		};

		struct trashbox_capacity_notify
		{
			single_data_header header;
			unsigned char where;
			int capacity;
		};

		struct npc_dead_2
		{
			single_data_header header;
			int nid;
			int attacker;
		};

		struct produce_null
		{
			single_data_header header;
			int recipe_id;
		};

		struct double_exp_time
		{
			single_data_header header;
			int mode;
			int end_time;		//结束时间
		};
		
		struct available_double_exp_time
		{
			single_data_header header;
			int available_time;	//剩余时间
		};

		struct active_pvp_combat_state
		{
			single_data_header header;
			int who;
			char is_active;
		};

		struct duel_recv_request
		{
			single_data_header header;
			int player_id;
		};

		struct duel_reject_request
		{
			single_data_header header;
			int player_id;
			int reason;
		};

		struct duel_prepare
		{
			single_data_header header;
			int player_id;
			int delay;		//sec
		};
		
		struct duel_cancel
		{
			single_data_header header;
			int player_id;
		};

		struct duel_start
		{
			single_data_header header;
			int player_id;
		};
		
		struct duel_stop
		{
			single_data_header header;
			int player_id;
		};
		
		struct duel_result
		{
			single_data_header header;
			int id1;
			int id2;
			char result;	//1 id1 win 2 draw
		};

		struct player_bind_request
		{
			single_data_header header;
			int who;
		};

		struct player_bind_invite
		{
			single_data_header header;
			int who;
		};

		struct player_bind_request_reply
		{
			single_data_header header;
			int who;
			int param;
		};

		struct player_bind_invite_reply
		{
			single_data_header header;
			int who;
			int param;
		};

		struct player_bind_start
		{
			single_data_header header;
			int mule;
			int rider;
		};

		struct player_bind_stop
		{
			single_data_header header;
			int who;
		};

		struct player_mounting
		{
			single_data_header header;
			int id;
			int mount_id;
			char mount_level;
		};

		struct player_equip_detail
		{
			single_data_header header;
			int id;
			size_t content_length;
			char *content;
		};

		struct else_duel_start
		{
			single_data_header header;
			int player_id;
		};

		struct pariah_duration
		{
			single_data_header header;
			int time_left;
		};

		struct player_gain_pet
		{
			single_data_header header;
			int slot_index;
			char *content;	//pet_data
		};

		struct player_free_pet
		{
			single_data_header header;
			int slot_index;
			int pet_id;
		};

		struct player_summon_pet
		{
			single_data_header header;
			int slot_index;
			int pet_tid; 	//宠物的实际id
			int pet_id;	//世界内的 ID 0 代表无 id
			int life_time;	//0永久 >0秒数
		};


		struct player_recall_pet
		{
			single_data_header header;
			int slot_index;
			int pet_id;
		};

		struct player_start_pet_op
		{
			single_data_header header;
			int slot_index;
			int pet_id;
			int delay;	//延迟时间，单位是50ms的tick
			int op;		//操作类型  0:放出 1:召回 2:放生
		};

		struct player_stop_pet_op
		{
			single_data_header header;
		};

		struct player_pet_recv_exp
		{
			single_data_header header;
			int slot_index;
			int pet_id;
			int exp;
		};

		struct player_pet_levelup
		{
			single_data_header header;
			int slot_index;
			int pet_id;
			int level;		//新级别
			int exp;		//当前的经验值

		};

		struct player_pet_room
		{
			single_data_header header;
			unsigned short count;
			int slot_index;
			char *pet_data;
			/*
			//重复 count 次
			   int index;
			   char *pet_data;
			*/
		};

		struct player_pet_room_capacity
		{
			single_data_header header;
			size_t capacity;
		};
		
		struct player_pet_honor_point
		{
			single_data_header header;
			int index;
			int cur_honor_point;
		};

		struct player_pet_hunger_gauge
		{
			single_data_header header;
			int index;
			int cur_hunge_gauge;
		};

		struct enter_battleground
		{
			single_data_header header;
			int role_in_war;	//0 中立/或不在战场  1 攻方 2 守方
			int battle_id;
			int end_time;
		};

		struct turret_leader_notify
		{
			single_data_header header;
			int turret_id;
			int leader_id;
		};

		struct battle_result
		{
			single_data_header header;
			int result;
			
		};

		struct battle_score
		{
			single_data_header header;
			int offense_score;
			int offense_goal;
			int defence_score;
			int defence_goal;
			
		};

		struct pet_dead
		{
			single_data_header header;
			size_t pet_index;
		};

		struct pet_revive
		{
			single_data_header header;
			size_t pet_index;
			float hp_factor;
		};

		struct pet_hp_notify
		{
			single_data_header header;
			size_t pet_index;
			float hp_factor;
			int cur_hp;
		};

		struct pet_ai_state
		{
			single_data_header header;
			char stay_state;
			char aggro_state;
		};

		struct refine_result
		{
			single_data_header header;
			int result;
			int degrade;
		};

		struct pet_set_cooldown
		{
			single_data_header header;
			int pet_index;
			int cooldown_index;
			int cooldown_msec;
		};

		struct player_change_spouse
		{
			single_data_header header;
			int who;
			int spouse_id;
		};

		struct player_wallow_info
		{               
			single_data_header header;
			unsigned char anti_wallow_active;
			unsigned char wallow_level;
			int play_time;
			int light_timestamp;
			int heavy_timestamp;
			int msg;
		};
		
		struct player_cast_rune_skill
		{
			single_data_header header;
			int caster;
			int target;
			int skill;
			unsigned short time;
			unsigned char level;
		};
		
		struct player_cast_rune_instant_skill
		{
			single_data_header header;
			int id;
			int target;
			int skill;
			unsigned char level;
		};
	
		struct player_set_inventory_size
		{
			single_data_header header;
			unsigned int size;
		};
		
		struct common_data_notify
		{
			single_data_header header;	
			/*
			struct 
			{
				int key;
				int value;
			} nodes[];
			*/
		};

		struct common_data_list
		{
			single_data_header header;	
			/*
			struct 
			{
				int key;
				int value;
			} nodes[];
			*/
		};

		struct public_quest_info
		{
			single_data_header header;
			int task_id;
			int child_task_id;
			int score;
			int cls_place;
			int all_place;
		};

		struct public_quest_ranks
		{
			single_data_header header;
			int _task_id;
			int player_count;
			size_t ranks_size[9];
			struct{
				int roleid;
				int race;
				int score;
				int rand;
				int place;
			}ranks_entry[];
		};
		
		struct player_set_task_condition
		{
			single_data_header header;
			bool enable;
			int task_condition;
			int time;
		};
		
		struct player_pvp_mode
		{
			single_data_header header;
			unsigned char pvp_mode;
		};

		struct addonrune_array_punch_num_change
		{
			single_data_header header;
			unsigned char num;
		};

		struct player_equip_disabled
		{
			single_data_header header;
			int id;//roleid
			int equip_mask_disabled;//被屏蔽的装备掩码
		};
		
		struct player_diplomacy
		{
			single_data_header header;
			int diplomacy;
		};
		
		struct faction_relation_notify
		{
			single_data_header header;
			size_t alliance_size;
			int alliance[1];
			size_t hostile_size;
			int hostile[1];
		};

		struct congregate_request
		{
			single_data_header header;
			char type;
			int sponsor;
			int timeout;
		};

		struct congregate_start
		{
			single_data_header header;
			char type;
			int id;
			int time;	//单位毫秒
		};

		struct reject_congregate
		{
			single_data_header header;
			char type;
			int id;
		};

		struct cancel_congregate
		{
			single_data_header header;
			char type;
			int id;
		};
		
		struct player_ghost_courage_point
		{
			single_data_header header;
			int ghost_point;
			int max_ghost;
			int courage_point;
			int max_courage;
		};

		struct self_alignment_notify
		{
			single_data_header header;
			int player_alignment;
		};

		struct player_alignment_changed
		{
			single_data_header header;
			int id;
			int player_alignment;
		};

		struct forbid_be_selected
		{
			single_data_header header;
			int id;
			char forbid;/*1:禁止,0:未禁止*/
		};

		struct set_player_limit
		{
			single_data_header header;
			int index;
			char b;
		};

		struct player_knockback
		{
			single_data_header header;
			int id;
			A3DVECTOR pos;
			int time;		//毫秒
		};

		struct produce2_item_info
		{
			single_data_header header;   
			int stime;
			int type;
			int proc_type;
			size_t count;
			unsigned short crc;
			unsigned short content_length;
			char *content;
		};

		struct query_touch_point 
		{ 
			single_data_header header; 
			int64_t income;   // 点数总数
			int64_t remain;   // 可用点数
			int retcode;
		};

		struct cost_touch_point 
		{  
			single_data_header header; 
			int64_t income; // 点数总数
			int64_t remain; // 可用点数
			unsigned int costval; // 本次花费数
			unsigned int index; // 商品索引
			unsigned int lots; // 批量数
			int retcode; // 0 成功
		};

		struct query_addup_money 
		{ 
			single_data_header header; 
			int64_t addupmoney;   // 点数总数
		};

		struct enchant_end
		{
			single_data_header header;
		};

		struct enchant_upgrade_end
		{
			single_data_header header;
		};
		
		struct query_title
		{
			single_data_header header;
			int roleid;
			int titlescount;  // 称号个数
			int expirecount;
			unsigned short *titles;   // 已获得称号vec
			char *data;    //  pair<unsigned short, int>  vec
		};

		struct change_title
		{
			single_data_header header;
			int roleid;
			unsigned short titleid;
		};

		struct notify_title_modify
		{
			single_data_header header;
			unsigned short titleid;
			int expiretime; //0 代表永久
			char flag;  	//0 rmv | 1 add
		};

		struct change_bodysize
		{
			single_data_header header;
			int roleid;
			bool isChange;
			float ratio;
		};

		struct modify_cooldown
		{
			single_data_header header;
			int type; //0为减少，1为增加，2为清0
			int skill_id;
			int msec;
		};
		
		struct pet_property
		{
			single_data_header header;
			int pet_index;
		};
		
		struct player_summon_plant_pet
		{
			single_data_header header;
			int plant_tid; 	//宠物的实际id
			int plant_id;	//世界内的 ID 0 代表无 id
			int life_time;	//0永久 >0秒数
		};
		
		struct plant_pet_disappear
		{
			single_data_header header;
			int plant_id;	//世界内的 ID 0 代表无 id
			char reason;	//0死亡 1寿命到 2超出范围
		};
		
		struct plant_pet_hp_notify
		{
			single_data_header header;
			int plant_id;	//世界内的 ID 0 代表无 id
			float hp_factor;
			int cur_hp;
		};
		
		struct use_giftcard_result
		{
			single_data_header header;
			int retcode;
		};

		struct player_apply_trick_battle
		{
			single_data_header header;
			int retcode;
		};
		
		struct player_prepare_trick_battle
		{
			single_data_header header;
		};

		struct trickbattle_personal_score
		{
			single_data_header header;
			int count;
			struct{
				int roleid;
				int kill_count;
				int infect_count;
				int state;
			}score_entry[];
		};

		struct enter_trickbattle
		{
			single_data_header header;
			int role_in_war;	//0 中立/或不在战场  1 攻方 2 守方
			int battle_id;
			int end_time;
		};

		struct trickbattle_result
		{
			single_data_header header;
			int result;
		};

		struct battle_faction_change
		{
			single_data_header header;
			int roleid;
			int old_faction;
			int new_faction;
		};

		struct trickbattle_survivor_pos
		{
			single_data_header header;
			unsigned int count;
			struct{
				int roleid;
				A3DVECTOR pos;
			}pos_entry[];
		};

        struct calc_network_delay
        {
            single_data_header header;
            int timestamp;
        };

        struct pray_distance_change
        {
            single_data_header header;
            float pray_distance_plus;
        };

	}
}

namespace C2S
{
	enum MOVE_MODE
	{
		MOVE_MODE_WALK		= 0x00,
		MOVE_MODE_RUN		= 0x01,
		MOVE_MODE_STAND		= 0x02,
		MOVE_MODE_FALL		= 0x03,
		MOVE_MODE_SLIDE		= 0x04,
		MOVE_MODE_KNOCK		= 0x05,
		MOVE_MODE_FLY_FALL 	= 0x06,
		MOVE_MODE_RETURN	= 0x07,
		MOVE_MODE_JUMP		= 0x08,
		MOVE_MASK_DEAD		= 0x20,
		MOVE_MASK_SKY		= 0x40,
		MOVE_MASK_WATER		= 0x80,
		MOVE_MODE_DIRECT	= 0x09,
		MOVE_MODE_PULL		= 0x0A,
	};

	enum FORCE_ATTACK_MASK
	{	
		FORCE_ATTACK		= 0x01,		//强制攻击
		FORCE_ATTACK_NO_MAFIA	= 0x02,		//不攻击帮派成员
		FORCE_ATTACK_NO_WHITE	= 0x04,		//不攻击白名
		FORCE_ATTACK_NO_MAFIA_ALLIANCE	= 0x08,		//不攻击帮派同盟
		FORCE_ATTACK_MASK_ALL = 0x0F,
	};
	
	namespace INFO
	{
		struct move_info
		{
			A3DVECTOR cur_pos;
			A3DVECTOR next_pos;
			unsigned short use_time;	//使用的时间 单位是ms
							//使用的时间对于逻辑服务器来说，只是一个参考值
							//同时用于检测用户的指令是否正确，无论如何，
							//用户的移动都会在固定的0.5秒钟以后进行
			unsigned short speed;
			unsigned char  move_mode;		//walk run swim fly .... walk_back run_back
		};
	}

	enum
	{
		PLAYER_MOVE,
		LOGOUT,
		SELECT_TARGET,
		NORMAL_ATTACK,
		RESURRECT_IN_TOWN,	//城镇复生
//5		
		RESURRECT_BY_ITEM,	//物品复生
		PICKUP,			//检起物品或者金钱
		STOP_MOVE,
		UNSELECT,		//中止当前选定的目标
		GET_ITEM_INFO,		//取得物品特定位置的信息

//10
		GET_INVENTORY,		//取得某个位置上的所有物品列表
		GET_INVENTORY_DETAIL,	//取得某个位置上的所有物品列表，包含详细的物品数据
		EXCHANGE_INVENTORY_ITEM,
		MOVE_INVENTORY_ITEM,
		DROP_INVENTORY_ITEM,

//15		
		DROP_EQUIPMENT_ITEM,
		EXCHANGE_EQUIPMENT_ITEM,
		EQUIP_ITEM,		//装备物品，将物品栏上和装备栏上的两个位置进行调换
		MOVE_ITEM_TO_EQUIPMENT,
		GOTO,

//20		
		DROP_MONEY,		//扔出钱到地上
		SELF_GET_PROPERTY,
		SET_STATUS_POINT,	//设置属性点数
		GET_EXTPROP_BASE,
		GET_EXTPROP_MOVE,

//25
		GET_EXTPROP_ATTACK,
		GET_EXTPROP_DEFENSE,
		TEAM_INVITE,
		TEAM_AGREE_INVITE,
		TEAM_REJECT_INVITE,
//30
		TEAM_LEAVE_PARTY,
		TEAM_KICK_MEMBER,
		TEAM_GET_TEAMMATE_POS,
		GET_OTHERS_EQUIPMENT,
		CHANGE_PICKUP_FLAG,

//35		
		SERVICE_HELLO,
		SERVICE_GET_CONTENT,
		SERVICE_SERVE,
		GET_OWN_WEALTH,
		GET_ALL_DATA,
//40		
		USE_ITEM,
		CAST_SKILL,
		CANCEL_ACTION,
		RECHARGE_EQUIPPED_FLYSWORD,
		RECHARGE_FLYSWORD,
//45		
		USE_ITEM_WITH_TARGET,
		SIT_DOWN,
		STAND_UP,
		EMOTE_ACTION,
		TASK_NOTIFY,
//50
		ASSIST_SELECT,
		CONTINUE_ACTION,
		STOP_FALL,	//终止跌落
		GET_ITEM_INFO_LIST,
		GATHER_MATERIAL,
//55		
		GET_TRASHBOX_INFO,
		EXCHANGE_TRASHBOX_ITEM,
		MOVE_TRASHBOX_ITEM,
		EXHCANGE_TRASHBOX_INVENTORY,
		MOVE_TRASHBOX_ITEM_TO_INVENTORY,
//60		
		MOVE_INVENTORY_ITEM_TO_TRASHBOX,
		EXCHANGE_TRASHBOX_MONEY,
		TRICKS_ACTION,
		SET_ADV_DATA,
		CLR_ADV_DATA,
//65		
		TEAM_LFG_REQUEST,
		TEAM_LFG_REPLY,
		QUERY_PLAYER_INFO_1,
		QUERY_NPC_INFO_1,
		SESSION_EMOTE_ACTION,
//70 	
		CONCURRECT_EMOTE_REQUEST,
		CONCURRECT_EMOTE_REPLY,
		TEAM_CHANGE_LEADER,
		DEAD_MOVE,
		DEAD_STOP_MOVE,

//75
		ENTER_SANCTUARY,
		OPEN_PERSONAL_MARKET,
		CANCEL_PERSONAL_MARKET,
		QUERY_PERSONAL_MARKET_NAME,
		COMPLETE_TRAVEL,

//80
		CAST_INSTANT_SKILL,
		DESTROY_ITEM,
		ENABLE_PVP_STATE,
		DISABLE_PVP_STATE,
		TEST_PERSONAL_MARKET,

//85
		SWITCH_FASHION_MODE,
		REGION_TRANSPORT,
		RESURRECT_AT_ONCE,
		NOTIFY_POS_TO_MEMBER,
		CAST_POS_SKILL,

//90	
		ACTIVE_RUSH_MODE,
		QUERY_DOUBLE_EXP_INFO,
		DUEL_REQUEST,
		DUEL_REPLY,
		BIND_PLAYER_REQUEST,

//95
		BIND_PLAYER_INVITE,
		BIND_PLAYER_REQUEST_REPLY,
		BIND_PLAYER_INVITE_REPLY,
		BIND_PLAYER_CANCEL,
		QUERY_OTHER_EQUIP_DETAIL,

//100
		SUMMON_PET,
		RECALL_PET,
		BANISH_PET,
		PET_CTRL_CMD,
		DEBUG_DELIVERY_CMD,
	
//105
		DEBUG_GS_CMD,
		TEAM_DISMISS_PARTY,
		LEAVE_HOME,				
		HOME_IDIOT_JUMP,
		MULTI_EXCHANGE_ITEM, //包裹整理，cy

//110	
		NOTIFY_FORCE_ATTACK, 
		ADDONRUNE_ARRAY_PUNCH,	//符文书开孔
		ADDONRUNE_ARRAY_INSERT,	//符文镶嵌到符文书
		ADDONRUNE_ARRAY_CLEAR,	//从符文书上清空一个符文
		ADDONRUNE_ARRAY_POWER_UP,	//给符文书充能

//115
		CONGREGATE_REPLY,
		PRODUCE2_CHOOSE,	//带预览的新生产功能，客户端选择新物品还是保留旧物品
		QUERY_TOUCH_POINT,
		COST_TOUCH_POINT,
		QUERY_TITLE,

//120
		CHANGE_TITLE,
		REQUIRE_TRICKBATTLE_SURVIVOR_POS,
        CALC_NETWORK_DELAY,

//200		
		GM_COMMAND_START = 200,
		GMCMD_MOVE_TO_PLAYER,		//201
		GMCMD_RECALL_PLAYER,		//202
		GMCMD_OFFLINE,			//203
		GMCMD_TOGGLE_INVISIBLE,		//204
		GMCMD_TOGGLE_INVINCIBLE,	//205
		GMCMD_DROP_GENERATOR,		//206
		GMCMD_ACTIVE_SPAWNER,		//207
		GMCMD_GENERATE_MOB,             //208

		GMCMD_PLAYER_INC_EXP,		//209
		GMCMD_RESURRECT,		//210
		GMCMD_ENDUE_ITEM,		//211	
		GMCMD_ENDUE_SELL_ITEM,		//212
		GMCMD_REMOVE_ITEM,		//213
		GMCMD_ENDUE_MONEY,		//214
		GMCMD_ENABLE_DEBUG_CMD,		
		GMCMD_RESET_PROP,		
		GMCMD_GET_COMMON_VALUE,	//217
		GM_COMMAND_END,

	};

	namespace CMD
	{
		using namespace INFO;
		struct player_move
		{
			cmd_header header;
			move_info info;
			unsigned short cmd_seq;		//命令序号
		};
		struct player_logout
		{
			cmd_header header;
		};
		struct select_target
		{	
			cmd_header header;
			int id;
		};
		struct normal_attack
		{
			cmd_header header;
			char force_attack;		//强制攻击位 0x01 强制攻击 0x02 不攻击本帮派 0x04不攻击白名
							//技能和物品的的定义与此相同
		};

		struct pickup_matter
		{
			cmd_header header;
			int mid;
			int type;
		};
		
		struct resurrect
		{
			cmd_header header;
		};
		struct player_stop_move
		{
			cmd_header header;
			A3DVECTOR pos;
			unsigned short speed;
			unsigned char dir;
			unsigned char move_mode;		//walk run swim fly .... walk_back run_back
			unsigned short cmd_seq;		//命令序号
			unsigned short use_time;
		};

		struct get_item_info
		{
			cmd_header header;
			unsigned char where;
			unsigned char index;
		};

		struct get_inventory
		{
			cmd_header header;
			unsigned char where;
		};

		struct get_inventory_detail
		{
			cmd_header header;
			unsigned char where;
		};
		
		struct exchange_inventory_item
		{
			cmd_header header;
			unsigned char index1;
			unsigned char index2;
		};

		struct move_inventory_item
		{
			cmd_header header;
			unsigned char src;
			unsigned char dest;
			unsigned short amount;
		};

		struct drop_inventory_item
		{
			cmd_header header;
			unsigned char index;
			unsigned short amount;
		};

		struct drop_equipment_item
		{
			cmd_header header;
			unsigned char index;
		};

		struct exchange_equip_item
		{
			cmd_header header;
			unsigned char idx1;
			unsigned char idx2;
		};

		struct equip_item
		{
			cmd_header header;
			unsigned char idx_inv;
			unsigned char idx_eq;
		};

		struct move_item_to_equipment
		{
			cmd_header header;
			unsigned char idx_inv;  //src
			unsigned char idx_eq;	 //dest
		};

		struct player_goto
		{
			cmd_header header;
			A3DVECTOR pos;
		};

		struct drop_money
		{
			cmd_header header;
			size_t amount; 
		};

		struct self_get_property
		{
			cmd_header header;
		};

		struct set_status_point
		{
			cmd_header header;
			size_t vit;
			size_t eng;
			size_t str;
			size_t agi;
		};

		struct get_extprop_base
		{
			cmd_header header;
		};

		struct get_extprop_move
		{
			cmd_header header;
		};

		struct get_extprop_attack
		{
			cmd_header header;
		};

		struct get_extprop_defense
		{
			cmd_header header;
		};

		struct team_invite
		{
			cmd_header header;
			int id;		//想谁发起邀请
		};

		struct team_agree_invite
		{
			cmd_header header;
			int id;		//谁进行的邀请
			int team_seq;
		};

		struct team_reject_invite
		{
			cmd_header header;
			int id;		//谁进行的邀请
		};

		struct team_leave_party
		{
			cmd_header header;
		};

		struct team_kick_member
		{
			cmd_header header;
			int id;
		};
		
		struct team_get_teammate_pos
		{
			cmd_header header;
			unsigned short count;
			int id[];
		};

		struct get_others_equipment
		{
			cmd_header header;
			unsigned short size;
			int idlist[];
		};


		struct set_pickup_flag
		{
			cmd_header header;
			short pickup_flag;
		};


		struct service_hello
		{
			cmd_header header;
			int id;
		};

		struct service_get_content
		{
			cmd_header header;
			int service_type;
		};

		struct service_serve
		{
			cmd_header header;
			int service_type;
			unsigned int len;
			char content[0];
		};

		struct logout
		{
			cmd_header header;
			int logout_type;
		};

		struct get_own_wealth
		{
			cmd_header header;
			char detail_inv;
			char detail_equip;
			char detail_task;
		};

		struct get_all_data
		{
			cmd_header header;
			char detail_inv;
			char detail_equip;
			char detail_task;
		};

		struct use_item
		{
			cmd_header header;
			unsigned char where;
			unsigned char count;
			unsigned short index;
			int  item_id;
		};


		struct cast_skill
		{
			cmd_header header;
			int skill_id;
			unsigned char force_attack;
			unsigned char target_count;
			int targets[0];
		};

		struct cancel_action
		{
			cmd_header header;
		};

		struct recharge_equipped_flysword
		{	
			cmd_header header;
			unsigned char element_index; 
			int count;
		};
		
		struct recharge_flysword
		{	
			cmd_header header;
			unsigned char element_index; 
			unsigned char flysword_index;
			int count;
			int flysword_id;
		};

		struct use_item_with_target
		{
			cmd_header header;
			unsigned char where;
			unsigned char force_attack; //只对攻击性物品有效
			unsigned short index;
			int  item_id;
		};

		struct sit_down
		{
			cmd_header header;
		};

		struct stand_up
		{
			cmd_header header;
		};
		
		struct emote_action 
		{
			cmd_header header;
			unsigned short action;
		};

		struct task_notify
		{
			cmd_header header;
			unsigned int size;
			char buf[0];
		};

		struct assist_select
		{
			cmd_header header;
			int partner;
		};

		struct continue_action
		{
			cmd_header header;
		};

		struct get_item_info_list
		{
			cmd_header header;
			char  where;
			unsigned char  count;
			// 138命令53：4字节固定头后紧跟count个槽位索引；指针会多算4字节并将索引误作地址。
			unsigned char item_list[0];
		};

		struct gather_material
		{
			cmd_header header;
			int mid;
			short tool_where;
			short tool_index;
			int tool_type;
			int task_id;
		};

		struct get_trashbox_info
		{
			cmd_header header;
			char detail;
		};

		struct exchange_trashbox_item
		{
			cmd_header header;
			unsigned char where;
			unsigned char index1;
			unsigned char index2;
		};

		struct move_trashbox_item
		{
			cmd_header header;
			unsigned char where;
			unsigned char src;
			unsigned char dest;
			unsigned short amount;
		};

		struct exchange_trashbox_inventory
		{
			cmd_header header;
			unsigned char where;
			unsigned char idx_tra;
			unsigned char idx_inv;
		};

		struct move_trashbox_item_to_inventory
		{
			cmd_header header;
			unsigned char where;
			unsigned char idx_tra;
			unsigned char idx_inv;
			unsigned short amount;
		};

		struct move_inventory_item_to_trashbox
		{
			cmd_header header;
			unsigned char where;
			unsigned char idx_inv;
			unsigned char idx_tra;
			unsigned short amount;
		};
		
		struct excnahge_trashbox_money
		{
			cmd_header header;
			unsigned int inv_money;
			unsigned int trashbox_money;
		};

		struct tricks_action 
		{
			cmd_header header;
			unsigned char action;
		};

		struct set_adv_data
		{
			cmd_header header;
			int data1;
			int data2;
		};

		struct clr_adv_data
		{
			cmd_header header;
		};

		struct team_lfg_request
		{
			cmd_header header;
			int id;
		};

		struct team_lfg_reply
		{
			cmd_header header;
			int id;
			bool result;
		};

		struct query_player_info_1
		{
			cmd_header header;
			unsigned short count;
			int id[];
		};

		struct query_npc_info_1
		{
			cmd_header header;
			unsigned short count;
			int id[];
		};

		struct session_emote_action
		{
			cmd_header header;
			//限制为256之内
			unsigned char action;
		};

		struct concurrent_emote_request
		{
			cmd_header header;
			unsigned short action;
			int target;
		};

		struct concurrent_emote_reply
		{
			cmd_header header;
			unsigned short result;
			unsigned short action;
			int target;
		};

		struct team_change_leader
		{
			cmd_header header;
			int new_leader;
		};

		struct dead_move 
		{
			cmd_header header;
			float y;
			unsigned short use_time;	//使用的时间 单位是ms
							//使用的时间对于逻辑服务器来说，只是一个参考值
							//同时用于检测用户的指令是否正确，无论如何，
							//用户的移动都会在固定的0.5秒钟以后进行
			unsigned short speed;
			unsigned char  move_mode;		//walk run swim fly .... walk_back run_back
			unsigned short cmd_seq;
		};
		
		struct dead_stop_move 
		{
			cmd_header header;
			float y;
			unsigned short speed;
			unsigned char dir;
			unsigned char move_mode;		//walk run swim fly .... walk_back run_back
			unsigned short cmd_seq;
		};

		struct enter_sanctuary
		{
			cmd_header header;
		};

		struct open_personal_market
		{
			cmd_header header;
			unsigned short count;
			char name[28];
			struct entry_t
			{
				int type;
				size_t index;
				size_t count;
				size_t price;
			} list[];
		};

		struct cancel_personal_market
		{
			cmd_header header;
		};

		struct query_personal_market_name
		{
			cmd_header header;
			unsigned short count;
			int list[];
		};

		struct complete_travel
		{
			cmd_header header;
		};

		struct cast_instant_skill
		{
			cmd_header header;
			int skill_id;
			unsigned char force_attack;
			unsigned char target_count;
			int targets[0];
		};

		struct destroy_item
		{
			cmd_header header;
			unsigned char where;		//在哪个包裹栏，0 标准，2 任务，1 装备
			unsigned char index;		//索引
			int type;			//是哪种物品
		};

		struct enable_pvp_state
		{
			cmd_header header;
		};

		struct disable_pvp_state
		{
			cmd_header header;
		};

		struct switch_fashion_mode
		{
			cmd_header header;
		};

		struct region_transport
		{
			cmd_header header;
			int region_index;
			int target_tag;
		};

		struct cast_pos_skill
		{
			cmd_header header;
			int skill_id;
			A3DVECTOR pos;
		};

		struct active_rush_mode
		{
			cmd_header header;
			int is_active;
		};

		struct query_double_exp_info
		{
			cmd_header header;
		};

		struct duel_request
		{
			cmd_header header;
			int target;
		};

		struct duel_reply
		{
			cmd_header header;
			int who;
			int param; // 0 同意  1 不同意
		};

		struct bind_player_request
		{
			cmd_header header;
			int who;
		};

		struct bind_player_invite
		{
			cmd_header header;
			int who;
		};

		struct bind_player_request_reply
		{
			cmd_header header;
			int who;
			int param;
		};

		struct bind_player_invite_reply
		{
			cmd_header header;
			int who;
			int param;
		};

		struct query_other_equip_detail
		{
			cmd_header header;
			int target;
		};


		struct summon_pet
		{
			cmd_header header;
			size_t pet_index;
		};

		struct banish_pet
		{
			cmd_header header;
			size_t pet_index;
		};

		struct pet_ctrl_cmd
		{
			cmd_header header;
			int  target;
			int pet_cmd;
			char buf[];
		};

		struct debug_delivery_cmd
		{
			cmd_header header;
			short  type;
			char buf[];
		};

		struct debug_gs_cmd
		{
			cmd_header header;
			char buf[];
		};

		struct mall_shopping
		{       
			cmd_header header;
			unsigned int count;
			struct __entry
			{
				short goods_id;
				short goods_index;
				short goods_slot;
			}list[];
			//.....
		};
		
		struct home_jump
		{
			cmd_header header;
			int tid;
			float x;
			float y;
			float z;
		};
		struct multi_exchange_item
		{
			cmd_header header;
			unsigned char location;
			unsigned char count;
			struct _operation
			{
				unsigned char index1;
				unsigned char index2;
			}operations[];
		};
		struct notify_force_attack
		{
			cmd_header header;
			char force_attack;
		};
		struct addonrune_array_punch
		{
			cmd_header header;
			char socket_pos;	//符文书里孔的位置
		};
		struct addonrune_array_insert
		{
			cmd_header header;
			unsigned char addonrune_pos;	//符文在背包格位置
			unsigned char socket_pos;		//符文书里孔的位置
		};
		struct addonrune_array_clear
		{
			cmd_header header;
			unsigned char hammer_pos;	//销毁符文的锤子在背包的位置
			unsigned char socket_pos;	//符文书里孔的位置
		};
		struct addonrune_array_power_up
		{
			cmd_header header;
			unsigned char power_stone_pos;		//能量石在背包的位置
		};
		
		struct query_title
		{
			cmd_header header;
			int roleid;
		};

		struct change_title
		{
			cmd_header header;
			unsigned short titleid;
		};

/*------------------------------内部GM 命令------------------------------------*/
		struct  gmcmd_move_to_player
		{
			cmd_header header;
			int id;
		};

		struct gmcmd_recall_player
		{
			cmd_header header;
			int id;
		};

		struct gmcmd_player_inc_exp
		{
			cmd_header header;
			int exp;
			int sp;
		};

		struct gmcmd_endue_item
		{
			cmd_header header;
			int item_id;
			size_t count;
		};

		struct gmcmd_endue_sell_item
		{
			cmd_header header;
			int item_id;
			size_t count;
		};

		struct gmcmd_remove_item
		{
			cmd_header header;
			int item_id;
			size_t count;
		};

		struct gmcmd_endue_money
		{
			cmd_header header;
			int money;
		};


		struct gmcmd_offline
		{
			cmd_header header;
		};

		struct gmcmd_resurrect
		{
			cmd_header header;
		};

		struct gmcmd_enable_debug_cmd
		{
			cmd_header header;
		};

		struct gmcmd_drop_generator
		{
			cmd_header header;
			int id;
		};

		struct gmcmd_active_spawner
		{
			cmd_header header;
			bool is_active;
			int sp_id;
		};

		struct gmcmd_generate_mob
		{
			cmd_header header;
			int mob_id;
			int vis_id;
			short count;
			short life;
			size_t name_len;
			char name[];
		};

		struct gmcmd_get_common_value
		{
			cmd_header header;
			int key;
		};

		struct congregate_reply
		{
			cmd_header header;
			char type;
			char agree;
			int sponsor;
		};
		
		struct produce2_choose
		{
			cmd_header header;
			char remain; //是否保留旧装备(0 玩家选择新装备 1 保留旧装备)
		};

		struct query_touch_point 
		{ 
			cmd_header header;
		};

		struct cost_touch_point 
		{ 
			cmd_header header; 
			unsigned int  index;  // 商品索引
			unsigned int  lots;   // 批量数
			unsigned int  itemid; // 以下3个和客户端表中值对应 冗余校检用
			unsigned int  count;
			unsigned int  price;
		};

        struct calc_network_delay
        {
            cmd_header header;
            int timestamp;
        };

	}
}

#pragma pack()
#endif

