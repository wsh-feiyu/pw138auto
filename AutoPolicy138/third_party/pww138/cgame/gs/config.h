#ifndef __ONLINEGAME_GS_CONFIG_H__
#define __ONLINEGAME_GS_CONFIG_H__

#include "dbgprt.h"

#define GL_MAX_MATTER_COUNT 	164000		//不可超过65536*16
#define GL_MAX_NPC_COUNT 	164000		//不可超过65536*16
#define GL_MAX_PLAYER_COUNT 	8192
#define MAX_PLAYER_IN_WORLD	(4096*4)
#define MAX_GS_NUM		1024


//#define MAX_RACE_COUNT		8
#define ITEM_LIST_SIZE		32	
//#define EQUIP_LIST_SIZE		13	//每个槽位的定义看item.h
#define TASKITEM_LIST_SIZE	32
//#define TRASHBOX_LIST_SIZE	48
#define TRASHBOX_BASE_SIZE	16
#define TRASHBOX_MAX_SIZE	200
#define MAX_ITEM_LIST_SIZE	64		//最大的物品栏大小限制
#define GRID_SIGHT_RANGE	60.f		//视野距离

#define PICKUP_DISTANCE		10.f
#define MAGIC_CLASS		5
#define MAX_MAGIC_FACTION	50
#define MAX_MESSAGE_LATENCY	256*20
#define MAX_AGGRO_ENTRY		50
#define MAX_SOCKET_COUNT	4
#define MAX_SPAWN_COUNT		10240
#define MAX_MATTER_SPAWN_COUNT  10240	
#define MAX_PLAYER_SESSION	64
#define NORMAL_COMBAT_TIME	5		//通常战斗时间，使被人攻击后的时间
#define MAX_COMBAT_TIME		15		//最大战斗时间，是攻击别人所产生的时间	
#define MAX_HURT_ENTRY		512		//伤害列表中最多的条目数目
#define LOGOUT_TIME_IN_NORMAL   3		//3秒普通的登出时间
#define LOGOUT_TIME_IN_COMBAT   15		//15秒登出时间
#define LOGOUT_TIME_IN_TRAVEL   30		//30秒旅行登出时间

#define NPC_IDLE_TIMER		20		//20秒进入IDLE状态
#define NPC_IDLE_HEARTBEAT	30		//每60次普通心跳进行一次idle状态的心跳
#define LEAVE_IDLE_MSG_LIMIT	40		//40个tick发送一次，即限制为2秒
#define TICK_PER_SEC		20		//一秒钟有多少个tick，这个值不能随意变动

#define GET_EQUIP_INFO_DIS	200.f		//取得装备信息的限制距离（水平方向）
#define TEAM_INVITE_DIS		100.f		//邀请的限制距离
#define TEAM_EXP_DISTANCE	100.f		//组队经验的限制距离
#define TEAM_ITEM_DISTANCE	100.f		//组队随机分配物品的距离
#define NORMAL_EXP_DISTANCE	100.f		//组队经验的限制距离
#define TEAM_MEMBER_CAPACITY	10		//组队的最大人数
#define TEAM_WAIT_TIMEOUT	5		//5秒，即5个心跳
#define TEAM_INVITE_TIMEOUT	30		//邀请超时时间 30 秒, 邀请的超时
#define TEAM_INVITE_TIMEOUT2	25		//邀请超时时间  被邀请方的超时,应该小于上面的邀请方超时
#define TEAM_LEADER_TIMEOUT	30		//三十秒member没有收到来自队长的消息，即超时
#define TEAM_MEMBER_TIMEOUT	15		//15秒没受到队员的消息，即超时
#define TEAM_LEADER_UPDATE_INTERVAL 20		//每隔20秒leader更新所有数据
#define TEAM_LEADER_NOTIFY_TIME	10		//每隔10秒队长会通知所有队员自己仍在的信息
#define MAX_PROVIDER_PER_NPC	48		//每个NPC最多提供服务的种类
#define MAX_SERVICE_DISTANCE	10.f		//最大的服务距离为 10.f 米
#define DURABILITY_UNIT_COUNT	100		//外部显示的一个耐久度单位对应内部的值
#define DURABILITY_DEC_PER_HIT 	25		//防具每次被击中减少的耐久值
#define DURABILITY_DEC_PER_ATTACK 2		//武器每次攻击减少的耐久值
#define TOSSMATTER_USE_TIME	40		//暗器的使用时间固定是1.5秒
#define MAX_TOWN_REGION		1024
#define LINK_NOTIFY_TIMER	33
#define MAX_EXTEND_OBJECT_STATE 32		//每个对象最多同时存在的扩展属性数目
#define UNARMED_ATTACK_DELAY	12		//空手的攻击延迟时间的是0.3秒
#define HELP_RANGE_FACTOR	1.0f		//求救距离和视野距离的因子
#define DEFAULT_AGGRESSIVE_RANGE 15.f		//标准的最大索敌范围，参数里可以重新设定
#define MAX_INVADER_ENTRY_COUNT 10		//最多纪录多少给橙名对象
#define MAX_PLAYER_ENEMY_COUNT  20		//最大的玩家敌人数目
#define PARIAH_TIME_PER_KILL    7200		//每次杀人变成的红名累计时间
#define PARIAH_TIME_REDUCE	72		//杀一只高级怪所减少pk值
#define MAX_PARIAH_TIME		(PARIAH_TIME_PER_KILL*100)	//最大的PK值
#define LOW_LEVEL_PROTECTED	9		//被保护的低级级别
#define PVP_PROTECT_LEVEL 29		//被保护的非PVP级别
#define MATTER_HEARTBEAT_SEC	11		//物品每多少秒一次心跳
#define GATHER_RANGE_LIMIT	6.f		//采集矿物的距离限制
#define TRASHBOX_MONEY_CAPACITY	2000000000	//仓库里最大金钱数量
#define MONEY_CAPACITY_BASE	1000000000
#define MONEY_CAPACITY_PER_LVL	200000000
#define MAX_ITEM_DROP_COUNT	10		//掉落物品时每次最多掉落的数目
#define MONEY_DROP_RATE		0.7f		//金钱掉落概率
#define MONEY_MATTER_ID		3044		//金钱的掉落物品id
#define REVIVE_SCROLL_ID	3043		//复活卷轴的物品id
#define FLEE_SKILL_ID 		40		//怪物逃跑的技能ID
#define SUICIDE_ATTACK_SKILL_ID	147		//自爆攻击的技能ID
#define STAYIN_BONUS		100		//打坐的加成
#define PLAYER_BODYSIZE		0.3f		//玩家的体型大小
#define MAX_MASTER_MINOR_RANGE	400.f		
#define BASE_REBORN_TIME	15		//至少5秒复生时间
#define NPC_FOLLOW_TARGET_TIME	0.5f		//现在试验一下NPC追击的最小时间
#define NPC_FLEE_TIME		0.5f		//现在试验一下NPC逃跑的最小时间
#define MAX_FLIGHT_SPEED	20.f		//最大飞行速度
#define MAX_RUN_SPEED		15.f		//最大跑动速度
#define MAX_WALK_SPEED		8.f		//最大行走速度
#define MIN_RUN_SPEED		0.1f		//最小跑动速度
#define MIN_WALK_SPEED		0.1f		//最小行走速度
#define MAX_JUMP_SPEED		10.f		//最大跳跃速度
#define NPC_PATROL_TIME		1.0f
#define PLAYER_MARKET_SLOT_CAP	24
#define PLAYER_MAERKET_NAME_LEN 28
#define PVP_DAMAGE_REDUCE	0.25f
#define MAX_PLAYER_LEVEL	150		//物理最大级别，不要随意调整
#define MAX_WAYPOINT_COUNT	1024		//最大的路点数目
#define NPC_REBORN_PASSIVE_TIME 5		//怪物重生后进入主动的等待时间
#define PVP_STATE_COOLDOWN	(10*3600)
#define WATER_BREATH_MARK	3.0f		//水深两米以下才启动呼吸
#define MAX_PLAYER_EFFECT_COUNT 32
#define PLAYER_REBORN_PROTECT	5		//玩家复活后获得几秒钟的放逐时间(不能操作，不能治疗，不能运动)
#define CRIT_DAMAGE_BONUS	2.0f		//重击产生的伤害加成
#define PLAYER_HP_GEN_FACTOR	5		//玩家回血的因子
#define PLAYER_MP_GEN_FACTOR	10		//玩家回魔的因子
#define MAX_USERNAME_LENGTH	20		//玩家名字的最大长度
#define PVP_COMBAT_HIGH_TH	300		//PVP格斗时间的设置
#define PVP_COMBAT_LOW_TH	150		//PVP格斗时间小于一定值才会进行反馈刷新
#define MAX_DOUBLE_EXP_TIME	(50*3600)	//最大积累双倍时间
#define MIN_TEAM_DISEXP_LEVEL	20		//进行经验分配时的 最小组队等效级别
#define TASK_CHAT_MESSAGE_ID 	24		//任务喊话的系统格式化广播
#define TITLE_RARE_CHAT_MSG_ID	102		//稀有称号获得喊话系统格式化广播 
#define ANTI_INVISIBLE_CONSTANT 0	//人物的反隐等级常数
#define SUPERCRY_ITEM_ID 23613 //万里传音道具，目前用幻仙石代替
#define ITEM_POPPET_DUMMY_ID 22820 //替身娃娃道具
#define CONGREGATE_REQUEST_TIMEOUT 120 //集结请求120秒超时

#define ADDONRUNE_ARRAY_ROW	4 //符文书的行数
#define ADDONRUNE_ARRAY_COLUMNS 7 //符文书的列数
#define ADDONRUNE_ARRAY_POWER_MAX 100 //符文书的能量上限
#define ADDONRUNE_ARRAY_HAMMER	24047 //符文书清除符文的锤子id

#define MAX_GHOSTPOINT	9999 //魂魄值上限
#define MAX_COURAGEPOINT	100 // 怒魄值上限
#define NO_ALIGNMENT	0  //无阵营

#define ALIGNMENT_WOLF		1  //嚎月部落

#define ALIGNMENT_SHEEP		2  //天行者

#define PVP_ALIGNMENT	1 //地图配置，是分阵营的PVP地图

#define PRODUCE2_CHOOSE_ITEM_TIME       30	//继承生产供客户端预览的时间

#define RUNE_TRASHBOX_SIZE 80 //符文包裹大小

#define MAX_UPGRADE_ENCHANT_LEVEL  100

#define TOUCH_SHOP_CONFIG_ID	860

#define DOUBLE_EXP_FACTOR 2.f

#define TRICKBATTLE_LEVEL_REQUIRED 100

#define ZOMBIE_ESS_TYPE 1104
#define HUMAN_ESS_TYPE 1105

#define KILL_BONUS 16
#endif

