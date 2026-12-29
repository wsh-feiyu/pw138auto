#ifndef __GNET_GAMEDBMANAGER_H
#define __GNET_GAMEDBMANAGER_H
/*		this class provide management tools for gamedb, such as:
 *	   	1. initialize tab and data
 *		2. query data
 *		3. show statistic informations
 */

#include <vector>
#include <map>

#include "thread.h"
#include "conv_charset.h"
#include "statistic.h"

#include "groledata"
#include "groleforbid"
#include "grolebase"
#include "grolestatus"
#include "groleinventory"
#include "groledetail"
#include "groledetail2"
#include "roleid"
#include "user"
#include "userid"
#include "userextra"

#include "map.h"
#include <storage.h>

#define MAGIC_CLASS		5
#define ROLELIST_DEFAULT	0x80000000
#define MAX_ROLE_COUNT		16
namespace GNET
{
	struct extend_prop
	{
		/* 基础属性 */
		int vitality;           //命
		int energy;             //神
		int strength;           //力
		int agility;            //敏
		int max_hp;             //最大hp
		int max_mp;             //最大mp
		int hp_gen;             //hp恢复速度
		int mp_gen;             //mp恢复速度 

		/* 运动速度*/ 
		float walk_speed;       //行走速度 单位  m/s
		float run_speed;        //奔跑速度 单位  m/s
		float swim_speed;       //游泳速度 单位  m/s
		float flight_speed;     //飞行速度 单位  m/s

		/* 攻击属性*/
		int attack;             //攻击率 attack rate
		int damage_low;         //最低damage
		int damage_high;        //最大物理damage
		int attack_speed;       //攻击时间间隔 以tick为单位
		float attack_range;     //攻击范围
		struct                  //物理攻击附加魔法伤害
		{       
			int damage_low;
			int damage_high;
		} addon_damage[MAGIC_CLASS];

		/* 魔法相关 */
		int damage_magic_low;           //魔法最低攻击力
		int damage_magic_high;          //魔法最高攻击力
		int resistance[MAGIC_CLASS];    //魔法抗性

		/* 防御属性 */  
		int defense;            //防御力
		int armor;              //闪躲率（装甲等级）
		int max_ap;				//最大怒气值
	};
	struct point_t
	{
		float x;
		float y;
		float z;
		point_t() { }
		point_t(float _x,float _y,float _z) : x(_x),y(_y),z(_z) { }
	};
	struct region_t
	{
		int		id;
		float	left;
		float	right;
		float	top;
		float 	bottom;
		region_t() { }
		region_t(char _id,float _l,float _r,float _t,float _b) : id(_id),left(_l),right(_r),top(_t),bottom(_b) { }	
		bool IsEnclosed(point_t pt) { return (pt.x>left && pt.x<right) && (pt.z>bottom && pt.z<top ); }
	};
	class RoleList
	{
		unsigned int rolelist;
		int count;
		int cur_role;
	public:
		RoleList() : rolelist(0),count(0),cur_role(0) { }
		RoleList(unsigned int r) : rolelist(r),count(0),cur_role(0) { }
		~RoleList() { }
		void operator=(const RoleList& rhs) { rolelist=rhs.rolelist; }
		bool IsRoleListInitialed()
		{
			return (rolelist & ROLELIST_DEFAULT) != 0;
		}
		bool IsRoleExist(int roleid)
		{
			return (rolelist & (1<<(roleid % MAX_ROLE_COUNT))) != 0;
		}
		void InitialRoleList()
		{
			rolelist = ROLELIST_DEFAULT;
		}
		unsigned int GetRoleList() 
		{
			return rolelist;
		}
		int GetRoleCount()
		{
			if (!IsRoleListInitialed()) return -1;  //rolelist is not initialized
			count=0;
			for (int id=0;id<MAX_ROLE_COUNT;id++)
			{
				if (IsRoleExist(id)) count++;
			}
			return count;
		}
		int AddRole()
		{
			if (!IsRoleListInitialed()) { return -1; }
			if (GetRoleCount()==MAX_ROLE_COUNT) { return -1; }
			int id=0;
			for (;id<MAX_ROLE_COUNT && IsRoleExist(id);id++);
			rolelist +=(1<<id);
			return id;	
		}		
		int AddRole(int roleid)
		{
			if (!IsRoleListInitialed()) { return -1; }
			if (IsRoleExist(roleid)) { return roleid; } //the role will be overlayed
			if (GetRoleCount()==MAX_ROLE_COUNT) { return -1; }
			if (roleid<0 || roleid >MAX_ROLE_COUNT-1) { return -1;}
			rolelist +=(1<<roleid);  
			return roleid;
		}
		bool DelRole(int roleid)
		{
			if (!IsRoleListInitialed()) return false;
			if (!IsRoleExist(roleid)) return false;
			return (rolelist -= 1<<(roleid % MAX_ROLE_COUNT)) != 0;
		}
		int GetNextRole()
		{
			while (cur_role<MAX_ROLE_COUNT)
				if (IsRoleExist(cur_role++)) return cur_role-1;
			return -1;
		}
		void SeekToBegin()
		{
			cur_role=0;
		}
	};

	#define	OBJECT_COUNT	1024
	#define	MATERIAL_COUNT	8
	class GameDBManager
	{
		typedef struct object_t {
			unsigned int	id;
			char			name[64];
			char			ename[16];
			int				order;
			bool			used;
		} OBJECT;
		static OBJECT materials[MATERIAL_COUNT];
		OBJECT	objects[OBJECT_COUNT];
		typedef struct rolebrief_t {
			int				money;
			int				moneystore;
			short			inv[MATERIAL_COUNT];
			short			store[MATERIAL_COUNT];
		} ROLEBRIEF;
		typedef gnet_map<unsigned int, ROLEBRIEF>	RoleMap;
		RoleMap		map_roles;
		Thread::Mutex	locker_roles;
		struct sum_t {
			int64_t	money;
			int64_t	moneystore;
			int64_t inv[MATERIAL_COUNT];
			int64_t	store[MATERIAL_COUNT];
		} sum;
		

		double	ma_level;
		uint32_t ma_level_count;
		double	ma_money;
		uint32_t ma_money_count;

		int deleterole_timeout;
		std::vector<region_t> gameserver_region;
		Thread::Mutex	locker_region;
		GameDBManager() : locker_roles("GameDBManager::locker_roles"), locker_region("GameDBManager::locker_region")
		{
			memset( &sum, 0, sizeof(sum) );
			ma_level = 0;
			ma_level_count = 0;
			ma_money = 0;
			ma_money_count = 0;

			deleterole_timeout = 604800;	// a week
			InitObjects();
		}
		void InitObjects();
	public:
		~GameDBManager() { }
		static GameDBManager* GetInstance() { static GameDBManager instance; return &instance;}
		//initialize role base information when they are created
		bool InitGameDB();
		int GetDeleteRole_Timeout() {return deleterole_timeout;}
		//list 
		void ListUser() { }
		void ListUser(const UserID& userid) { }
		void ListRole() { }
		void ListRole(const RoleId& roleid) { }
		//find 
		int FindGameServer(const point_t& pt);
		//rase details
		bool SaveUserDefault( );
		bool SaveClsDetail(unsigned int id, char gender, GRoleDetail &role);
		bool GetClsDetail(unsigned int id, char gender,
					GRoleBase &base, GRoleStatus &status,
					GRoleInventoryVector &inventory, GRoleInventoryVector &equipment,
					GRoleInventoryVector &taskinventory, GRoleStorehouse &storehouse,
					Octets &task, Octets &taskcomplete, Octets &taskfinishtime );
		bool GetClsDetail(unsigned int cls, unsigned char gender,
					GRoleBase &base, GRoleStatus &status,
					GRoleInventoryVector &inventory, GRoleInventoryVector &equipment,
					GRoleStorehouse &storehouse,
					GRoleStorehouse2 &storehouse2,
					StorageEnv::Storage * pbase,
					StorageEnv::Storage * pstatus,
					StorageEnv::Storage * pinventory,
					StorageEnv::Storage * pequipment,
					StorageEnv::Storage * pstorehouse,
					StorageEnv::Transaction& txn);
		bool GetClsPos(unsigned int id, char gender, float &posx, float &posy, float &posz);

		void UpdateLevel( int64_t level )
		{
			STAT_MIN5("Level",level);
			ma_level = (ma_level * ma_level_count + level) / (ma_level_count+1);
			if( ma_level_count < 10000 )	ma_level_count ++;
			STAT_MIN5("LevelMA",(int64_t)ma_level);
		}
		void UpdateMoney( int64_t money )
		{
			STAT_MIN5("Money",money);
			ma_money = (ma_money * ma_money_count + money) / (ma_money_count+1);
			if( ma_money_count < 10000 )	ma_money_count ++;
			STAT_MIN5("MoneyMA",(int64_t)ma_money);
		}
		void UpdateTradeMoney( int money1, int money2 )
		{
			STAT_MIN5("TradeMoney", (int64_t)money1 + money2 );
		}
		void UpdateTradeInventory( GRoleInventoryVector & inv )
		{
			GRoleInventoryVector::iterator it, ie;
			for( it = inv.begin(),ie = inv.end(); it != ie; ++it )
			{
				if( it->id >= 0 && it->id < OBJECT_COUNT && objects[it->id].used )
					Statistic::GetInstance(std::string("Trade")+objects[it->id].ename)->update(it->count);
			}
		}
		void UpdateRole(unsigned int roleid, int money, GRoleInventoryVector & inv,
						char hasstorehouse, int moneystore, GRoleInventoryVector & store )
		{
			int i;
			ROLEBRIEF	rb;
			memset( &rb, 0, sizeof(rb) );
			rb.money = money;
			GRoleInventoryVector::iterator it, ie;
			for( it = inv.begin(),ie = inv.end(); it != ie; ++it )
			{
				if( it->id >= 0 && it->id < OBJECT_COUNT && objects[it->id].used )
					rb.inv[objects[it->id].order] += it->count;
			}
			if( hasstorehouse )
			{
				rb.moneystore = moneystore;
				for( it = store.begin(),ie = store.end(); it != ie; ++it )
				{
					if( it->id >= 0 && it->id < OBJECT_COUNT && objects[it->id].used )
						rb.store[objects[it->id].order] += it->count;
				}
			}

			sum.money += rb.money;
			if( hasstorehouse )	sum.moneystore += rb.moneystore;
			for( i=0; i<MATERIAL_COUNT; i++ )
			{
				sum.inv[i] += rb.inv[i];
				if( hasstorehouse )	sum.store[i] += rb.store[i];
			}

			{
				Thread::Mutex::Scoped lock(locker_roles);
				RoleMap::iterator itr = map_roles.find( roleid );
				if( map_roles.end() == itr )
				{
					map_roles[roleid] = rb;
				}
				else
				{
					sum.money -= (*itr).second.money;
					(*itr).second.money = rb.money;
					if( hasstorehouse )
					{
						sum.moneystore -= (*itr).second.moneystore;
						(*itr).second.moneystore = rb.moneystore;
					}

					for( i=0; i<MATERIAL_COUNT; i++ )
					{
						sum.inv[i] -= (*itr).second.inv[i];
						if( hasstorehouse )	sum.store[i] -= (*itr).second.store[i];
						(*itr).second.inv[i] = rb.inv[i];
						if( hasstorehouse )	(*itr).second.store[i] = rb.store[i];
					}
				}
			}

			STAT_MIN5( "SumMoney", sum.money + sum.moneystore );
			for( i=0; i<MATERIAL_COUNT; i++ )
				Statistic::GetInstance(std::string("Sum")+materials[i].ename)->update(sum.inv[i]+sum.store[i]);
		}
		int CacheRoles();
	};

	// 后期添加的属性对应到GRoleStatus中extraprop的key值；
	enum
	{
		GROLE_STATUS_EXTRAPROP_GHOST_POINT = 0, // 魂力
		GROLE_STATUS_EXTRAPROP_ADDONRUNE_ARRAY_PUNCH_NUM, // 当前剩余符文书开孔次数及其下次刷新时间
		GROLE_STATUS_EXTRAPROP_PLAYER_ALIGNMENT, // 玩家阵营及其过期时间
		GROLE_STATUS_EXTRAPROP_TOUCH_HALF_TRADE,

		GROLE_STATUS_EXTRAPROP_COUNT, // 总数，请放最后
	};

	void GRoleBaseToDetail( const GRoleBase & base, GRoleDetail & detail );
	void GRoleDetailToBase( const GRoleDetail & detail, GRoleBase & base );
	void GRoleStatusToDetail( const GRoleStatus & status, GRoleDetail & detail );
	void GRoleDetailToStatus( const GRoleDetail & detail, GRoleStatus & status );
	void GRoleDetail2ToStatus( const GRoleDetail2 & detail, GRoleStatus & status );
};
#endif

