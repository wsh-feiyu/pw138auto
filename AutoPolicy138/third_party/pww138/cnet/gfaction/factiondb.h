#ifndef __GNET_FACTIONDB_H
#define __GNET_FACTIONDB_H

#include <vector>
#include <map>

#include "thread.h"
#include "ids.hxx"
#include "operwrapper.h"
#include "gfactioninfo"
#include "guserfaction"
#include "fmemberinfo"
#include "gfactiondetail"
#include "updatefactionarg"
#include "userfactionres"
#include "settings.h"
#include "localmacro.h"

#define FACTIONDB_UPDATE_INTERVAL	1000000	//60s update 一次, 不要低于rpc timeout
#define DISAGREE_HOSTILE_FEE	10000000
#define DISAGREE_HOSTILE_DP		10000	
#define REMOVE_RELATION_FEE		15000000
#define REMOVE_RELATION_DP		15000
#define OP_COOLDOWN_TIME		60
#define APPLY_TIMEOUT			300
#define LEVEL_CAN_HOSTILE		80
#define MEMBER_NUM_CAN_HOSTILE 	50
#define WARFREE_FEE				50000000
#define WARFREE_DP				50000
#define WARFREE_TIME			86400
enum
{
	CMSG_FACTION_BECAME_ALLIANCE	= 25,	//建立帮派同盟
	CMSG_FACTION_REMOVE_ALLIANCE	= 26,	//解除帮派同盟
	CMSG_FACTION_BECAME_HOSTILE		= 27,	//建立帮派敌对
	CMSG_FACTION_REMOVE_HOSTILE		= 28,	//解除帮派敌对
};

enum
{
	BONUS_KILL = 0,
	BONUS_DEATH,
	BONUS_PROFIT,
};

namespace GNET
{
	class FactionBriefInfo
	{
	public:
        unsigned int fid;
        Octets name;
        char level;
        int mem_num;

    public:
        FactionBriefInfo (unsigned int _fid = 0,const Octets& _name = Octets(0),char _level = 0 ,int _mems = 0)
            : fid(_fid),name(_name),level(_level),mem_num(_mems)
        {
        }
	};
	struct FactionWarScore
	{
		int kills;
		int deaths;
		int combo_kills;
	};
	typedef std::map<int/*roleid*/,FactionWarScore> FactionWarMap;
	
	class FactionDetailInfo
	{
	public:
		GFactionDetail info;
		char           version;
		char           status;   // 1, data ready
		IntVector      online;
		int            maxbonus;
		time_t         updatetime;
		FactionWarMap  warmap;	
	};

	class Factiondb : public IntervalTimer::Observer
	{
	public:
		struct faction_pair
		{
			int min_fid;
			int max_fid;
			faction_pair(int fid1, int fid2)
			{
				if(fid1 <= fid2)
				{
					min_fid = fid1;
					max_fid = fid2;
				}
				else
				{
					min_fid = fid2;
					max_fid = fid1;
				}
			}
			bool operator < (const faction_pair & rhs) const
			{
				return min_fid < rhs.min_fid || min_fid == rhs.min_fid && max_fid < rhs.max_fid;	
			}
			bool operator == (const faction_pair & rhs) const
			{
				return (min_fid == rhs.min_fid && max_fid == rhs.max_fid);
			}
		};
		
		struct faction_relation
		{
			int type;
			int end_time;
			int fid1;
			int fid2;
			faction_relation(){}
			faction_relation(int _type, int _end_time, int _fid1, int _fid2):type(_type),end_time(_end_time),fid1(_fid1),fid2(_fid2){}
		};
	
	private:
		Thread::RWLock locker;
		typedef std::map<unsigned int,FactionDetailInfo*>  Map;
		Map factions;
		typedef std::map<faction_pair,faction_relation> RelationMap;
		RelationMap relation_map;				//此map用于factiond对已加载帮派的外交进行超时判定
		
		Factiondb() : locker("Factiondb::locker_faction") {}  
		std::set<int> rpc_locker;
		inline int GetRelationType(int fid1, int fid2)	//只能获取已加载的帮派的关系 
		{
			RelationMap::iterator it = relation_map.find(faction_pair(fid1,fid2));
			if(it == relation_map.end())
				return NONE_RELATION; 
			else
				return it->second.type; 
		}
		inline int GetApplyNum(int fid, int type)
		{
			Map::iterator it = factions.find(fid);
			GFactionRelationApplyVector::iterator fr_it = it->second->info.apply.begin(); 
			int count = 0;
			for(;fr_it != it->second->info.apply.end();++fr_it)
			{
				if(fr_it->type == type)
				{
					count++;
				}
			}
			return count;
		}
		
		inline int GetAboveLevelNum(int fid,int level)
		{
			Map::iterator it = factions.find(fid);
			FMemberInfoVector::iterator mi_it = it->second->info.member.begin();
			int count = 0;
			for(;mi_it != it->second->info.member.end();++mi_it)
			{
				if(mi_it->level >= level)
				{
					count++;
				}
			}
			return count;
		}
		
	public:
		~Factiondb() 
		{ 
			for(Map::iterator it=factions.begin(),ie=factions.end();it!=ie;++it)
			{
				delete it->second;
			}
			factions.clear();
		}

		inline bool IsRpcLocked(int fid)
		{
			return rpc_locker.find(fid) != rpc_locker.end();
		}
		
		inline void LockRpc(int fid)
		{
			rpc_locker.insert(fid);
		}
		
		inline void UnLockRpc(int fid)
		{
			std::set<int>::iterator it = rpc_locker.find(fid);
			if(it!=rpc_locker.end())
				rpc_locker.erase(it);
		}
		static Factiondb* GetInstance() { static Factiondb instance; return &instance;}
		bool InitFactiondb();
		bool Update();

		// 建立帮派
		int CreateFaction(unsigned int fid,Octets& name, unsigned int rid, OperWrapper::wref_t oper);
		// 删除帮派
		int RemoveFaction(unsigned int fid, OperWrapper::wref_t oper);
		// 接收成员
		int AcceptJoin(unsigned int fid, unsigned int rid, OperWrapper::wref_t oper);
		// 驱逐帮众
		int DismissMember(unsigned int fid, unsigned int rid, OperWrapper::wref_t oper);
		// 更改职位
		int UpdateRole(unsigned int fid, int superior, int roleid, char suprole, char role, OperWrapper::wref_t oper);
		int UpdateNickname(unsigned int fid, unsigned int uid, Octets& nick, OperWrapper::wref_t oper);
		int UpdateAnnounce(unsigned int fid, Octets& announce, OperWrapper::wref_t oper);
		int FindUserFaction(unsigned int rid, GUserFaction& user, int reason);
		int FindFaction(unsigned int fid, OperWrapper::wref_t oper);
		int ListMember(unsigned int fid, unsigned int rid, int version);
		int ListRelation(unsigned int fid, unsigned int rid);
		void ListOnlineFaction(std::vector<unsigned int>& list); 	//列出在线的3级帮派
		int UpgradeFaction(unsigned int fid, int roleid, unsigned int money, OperWrapper::wref_t oper);
		int AllianceApply(int fid, int dst_fid, int duration, OperWrapper::wref_t oper);
		int AllianceReply(int fid, int dst_fid, char agree, OperWrapper::wref_t oper);
		int HostileApply(int fid, int dst_fid, int duration, OperWrapper::wref_t oper);
		int HostileReply(int fid, int dst_fid, char agree, OperWrapper::wref_t oper);
		int RemoveRelationApply(int fid, int dst_fid, OperWrapper::wref_t oper);
		int GetMaxbonus(unsigned int fid, int roleid = 0);
		void UpdateUser(unsigned int fid, GUserFaction& user);
		void UpdateFactionCache(UpdateFactionArg* arg);
		int SetWarFree(int fid,OperWrapper::wref_t oper);

		bool FindFactionInCache(FactionBriefInfo& info);
		bool FindFactionName(unsigned int fid, Octets& name);
		void PutFactionCache(unsigned int fid, GFactionDetail& info);
		void SyncFactionInfo(GFactionInfo& info);
		bool ObtainFactionInfo(unsigned int fid);
		bool IsReady(unsigned int fid, Map::iterator& it,bool autoload=true);
		void RemoveFactionInfo(unsigned int fid);
		void OnJoin(unsigned int fid, FMemberInfo& user);
		void OnLeave(unsigned int fid, unsigned int rid);
		void OnLogin(unsigned int fid, unsigned int rid, char role, int level);
		void OnLogout(unsigned int fid, unsigned int rid);
		void OnDeleteRole(unsigned int fid, unsigned int rid);
		void OnUpgrade(unsigned int fid, char level);
		void OnPromote(unsigned int fid, int superior, int roleid, char suprole, char newrole);
		void OnAllianceApply(int fid, int dst_fid, int end_time, int op_time);
		void OnAllianceReply(int fid, int dst_fid, char agree, int end_time, Octets& fname1, Octets& fname2);
		void OnHostileApply(int fid, int dst_fid, int end_time, int op_time);
		void OnHostileReply(int fid, int dst_fid, char agree, int end_time, Octets& fname1, Octets& fname2);
		void OnWarFreeUpdate(int fid,int end_time);
		void OnWarfreeTimeout(int fid);
		void OnRelationApplyTimeout(int type, int fid1, int fid2, int end_time, Octets& fname1, Octets& fname2);
		void NotifyPlayerFactionRelation(int fid, int roleid=0);
		void OnRelationTimeout(int type, int fid1, int fid2, Octets& fname1, Octets& fname2,int warfree_endtime);
		void OnRemoveRelationApply(int fid, int dst_fid, int op_time, Octets& fname1, Octets& fname2);
		//添加成绩到帮派战争成绩单
		void AddScoreToWarMap(int roleid,int fid,int killer,int killer_fid);
		//统计最后总成绩
		int CalWarMapResult(int fid1,int fid2);
		//清空map
		void ClearWarMap(int fid);
		int	GetKillTitle(int kills);
		int GetComboTitle(int combos);
		void BroadCastFactionWarTitle(int killer,int fid,int killer_fid,int kill_title,int combo_title);
		void OnRemoveHostileApply(int fid1,int fid2);
	};
};
#endif

