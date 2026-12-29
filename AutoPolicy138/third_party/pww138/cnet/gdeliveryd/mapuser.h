#ifndef __GNET_MAPUSER_H
#define __GNET_MAPUSER_H

#include <map>
#include <set>
#include <vector>

#include "maperaser.h"
#include "thread.h"
#include "groleforbid"
#include "grolebase"
#include "ggroupinfo"
#include "gfriendinfo"
#include "gfriendextinfo"
#include "hashstring.h"
#include "localmacro.h"
#include "gsendaumailrecord"

#define ROLELIST_DEFAULT	0x80000000
#define MAX_ROLE_COUNT		16

namespace GNET
{

class AddictionControl;
class PlayerInfo;
class PlayerLogout;
enum{
	GMSTATE_ACTIVE   = 0x01
};
class UserInfo
{
public:
	struct point_t //this structure must be same as GProviderServer::point_t
	{
		float x;
		float y;
		float z;
		point_t() { }
		point_t(float _x,float _y,float _z) : x(_x),y(_y),z(_z) { }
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
public:
	int userid;
	Octets account;//登陆账号
	int logicuid;
	int roleid;
	unsigned int sid;
	unsigned int localsid;
	int status;
	int link_id;
	int gs_id;
	int switch_gs_id; //gameserver id that this users is ready to switch to
	int role2game[16];
	point_t role_pos[16];
	int worldtag[16];
	bool newrole[16];
	int  create_time[16];
	RoleList rolelist;
	//accounting relative variables
	time_t accounting_start_time;
	time_t last_accounting_time;	
	time_t last_sync_time;	
	int creatime;
	time_t        actime;
	int gmstatus;
	ByteVector privileges;
	PlayerInfo* role;
	AddictionControl* acstate;
	char role_status[16];

	//role extended status (special for GM)
	unsigned int ext_status;
	int ip;
	UserInfo(int uid, const Octets& uname, unsigned int sid,unsigned int lsid,int st)
		: userid(uid), account(uname), sid(sid),localsid(lsid),status(st)
	{
		for(int i=0;i<16;i++)
		{
			role2game[i]=_GAMESERVER_ID_INVALID;
			worldtag[i]=_WORLDTAG_INVALID;
			newrole[i]=false;
			create_time[i]=0;
			role_status[i]=0;
		}
		switch_gs_id = _GAMESERVER_ID_INVALID;
		ext_status=_EXT_STATUS_ONLINE | _EXT_STATUS_CHAT;
		ip=0;
		creatime = -1;
		acstate = 0;
		actime = 0;
		role = 0;
		gmstatus = 0;
	}
	UserInfo() 
	{
		for(int i=0;i<16;i++)
		{
			role2game[i]=_GAMESERVER_ID_INVALID;
			role_status[i]=0;
		}
		switch_gs_id = _GAMESERVER_ID_INVALID;
		ext_status=_EXT_STATUS_ONLINE | _EXT_STATUS_CHAT;
		ip=0;
		creatime = -1;
		acstate = 0;
		actime = 0;
		role = 0;
		gmstatus = 0;
	}
	~UserInfo();
	
	bool CheckRoleLogin(int rid)
	{
		switch(role_status[rid % MAX_ROLE_COUNT])
		{
			case _ROLE_STAT_NORMAL:
				return true;
		}
		return false;
	}
	bool CheckDeleteRole(int rid)
	{
		switch(role_status[rid % MAX_ROLE_COUNT])
		{
			case _ROLE_STAT_NORMAL: 
				return true;
		}
		return false;
	}
	bool CheckUndoDeleteRole(int rid)
	{
		switch(role_status[rid % MAX_ROLE_COUNT])
		{
			case _ROLE_STAT_READYDEL:
				return true;
		}
		return false;
	}
	bool CheckSellRole(int rid)
	{
		switch(role_status[rid % MAX_ROLE_COUNT])
		{
			case _ROLE_STAT_NORMAL:
				return true;
		}
		return false;
	}
	bool CheckCancelSellRole(int rid)
	{
		switch(role_status[rid % MAX_ROLE_COUNT])
		{
			case _ROLE_STAT_FROZEN:
				return true;
		}
		return false;
	}
};

class PlayerInfo
{
public:
	int roleid;
	int userid;
	UserInfo* user;
	Octets    name;
	bool ingame;
	unsigned int linksid;
	unsigned int localsid;
	int cls;
	unsigned char emotion;
	unsigned int  spouse;
	int level;
	
	// friend system relative data
	int friend_ver; // -1:unavailable, 0:untouched, >0: modified
	GGroupInfoVector  groups;
	GFriendInfoVector friends;
	GFriendExtInfoVector friendextinfo;
	GSendAUMailRecordVector sendaumailinfo;

	PlayerInfo(UserInfo* u, int rid) : roleid(rid), user(u), ingame(0)
	{
		userid = u->userid;
		linksid = u->sid;
		localsid = u->localsid;
		friend_ver = -1;
		cls = 0;
		emotion = 0;
		spouse = 0;
		level = 0;
	}
	PlayerInfo() { }
	~PlayerInfo(){ }

	bool IsGM() {  return (user->gmstatus&GMSTATE_ACTIVE)!=0; }
};


#define MAX_PLAYER_NUM_DEFAULT 5000
class UserContainer
{
	//usermap
	typedef std::map<int/*userid*/,UserInfo> UserMap;
	typedef std::map<int,PlayerInfo*> RoleMap;
	UserMap usermap;
	RoleMap rolemap;
	Thread::RWLock	locker;

	typedef std::map<int, int>  UidMap;
	UidMap uidmap;

	//rolename hash map 
	typedef __gnu_cxx::hash_map<Octets/*rolename*/,int/*roleid*/> RolenameMap;
	RolenameMap rolenamemap;
	Thread::Mutex	locker_rolename;

	size_t		max_player_num;
	size_t		fake_max_player_num;
	Thread::Mutex locker_maxplayer;

	static UserContainer	instance;
public:
	UserContainer() : max_player_num(MAX_PLAYER_NUM_DEFAULT), fake_max_player_num(MAX_PLAYER_NUM_DEFAULT)
	{ }
	~UserContainer() { }
	static UserContainer & GetInstance() { return instance; }
	size_t Size() { Thread::RWLock::RDScoped l(locker);	return usermap.size();	}
	size_t SizeNoLock() { return usermap.size();	}

	Thread::RWLock & GetLocker() { return locker; }

	bool FindRoleId( const Octets& name, int& roleid )
	{
		Thread::Mutex::Scoped l(locker_rolename);
		RolenameMap::iterator it = rolenamemap.find(name);
		if(it!=rolenamemap.end())
		{
			roleid = (*it).second;
			return true;
		}
		return false;
	}

	void InsertRoleId( const Octets& name, int roleid )
	{
		Thread::Mutex::Scoped l(locker_rolename);
		rolenamemap[name] = roleid;
	}

	void EraseRoleId( const Octets& name )
	{
		Thread::Mutex::Scoped l(locker_rolename);
		RolenameMap::iterator it=rolenamemap.find(name);
		if ( it!=rolenamemap.end() )
		{
			rolenamemap.erase( it );
		}
	}

	bool ExistsUser( int userid )
	{
		Thread::RWLock::RDScoped l(locker);
		UserMap::iterator it = usermap.find(userid);
		return (it!=usermap.end());
	}

	bool FindUser( int userid, UserInfo& info )
	{
		Thread::RWLock::RDScoped l(locker);
		UserMap::iterator it = usermap.find(userid);
		if(it!=usermap.end())
		{
			info = (*it).second;
			return true;
		}
		return false;
	}

	bool FindUserBrief( int roleid, unsigned int & sid, unsigned int & localsid, int & status )
	{
		Thread::RWLock::RDScoped l(locker);
		UserMap::iterator it = usermap.find(UserContainer::Roleid2Userid(roleid));
		if(it!=usermap.end() && (*it).second.roleid == roleid)
		{
			sid = (*it).second.sid;
			localsid = (*it).second.localsid;
			status = (*it).second.status;
			return true;
		}
		return false;
	}
	PlayerInfo* FindRole( int roleid )
	{
		RoleMap::iterator it = rolemap.find(roleid);
		if(it!=rolemap.end())
			return it->second;
		return NULL;
	}

	PlayerInfo* FindRoleOnline( int roleid )
	{
		PlayerInfo* pinfo = NULL;
		RoleMap::iterator it = rolemap.find(roleid);
		if(it!=rolemap.end())
			pinfo = it->second;
		return (pinfo && pinfo->ingame) ? pinfo : NULL;
	}

	bool FindRoleName(int roleid, Octets &name)
	{
		PlayerInfo *pinfo = FindRole(roleid);
		if (pinfo == NULL)
			return false;
		name = pinfo->name;
		return true;
	}

	void InsertUser( int userid, UserInfo& info )
	{
		DEBUG_PRINT("UserContainer::InsertUser: useinfo(sid=%d, localsid=%d, link_id=%d, gs_id=%d, userid=%d\n", 
				info.sid, info.localsid, info.link_id, info.gs_id, info.userid);
		Thread::RWLock::WRScoped l(locker);
		usermap[userid] = info;
	}

	void EraseUser( int userid )
	{
		Thread::RWLock::WRScoped l(locker);
		usermap.erase( userid );
	}

	void EraseUserNoLock( int userid )
	{
		usermap.erase( userid );
	}

	class IQueryUser
	{   
	public:
		virtual ~IQueryUser() { } 
		virtual bool Update( int userid, UserInfo & info ) = 0;
	};
	void WalkUser( IQueryUser& q )
	{
		Thread::RWLock::RDScoped l(locker);
		for( UserMap::iterator it = usermap.begin(), ite = usermap.end(); it != ite; ++it )
		{
			q.Update( (*it).first, (*it).second );
		}
	}
	void DeleteWalkUser( IQueryUser& q )
	{
		Thread::RWLock::RDScoped l(locker);
		{
			MapEraser<UserMap> e(usermap);
			for( UserMap::iterator it = usermap.begin(), ite = usermap.end(); it != ite; ++it )
			{
				if( !q.Update( (*it).first, (*it).second ) )
					e.push( (*it).first );
			}
		}
	}
	void PartlyWalkUser( int& beginid, int count, IQueryUser& q )
	{
		Thread::RWLock::RDScoped l(locker);
		UserMap::iterator it;
		UserMap::iterator ite = usermap.end();
		if( -1 == beginid )
			it = usermap.begin();
		else
			it = usermap.lower_bound(beginid);
		int n = 0;
		for( ; it != ite && n < count; ++n, ++it )
		{
			q.Update( (*it).first, (*it).second );
		}
		beginid = ( it != usermap.end() ? (*it).first : -1 );
	}

	UserInfo* FindUser( int userid )
	{
		UserMap::iterator it = usermap.find(userid);
		if(it!=usermap.end())
			return &((*it).second);
		return NULL;
	}

	UserInfo* FindUser(int userid,unsigned int link_sid,unsigned int localsid);
	
	std::string GetUserIP( int userid );

	void SetPlayerLimit(size_t num,size_t fake_num)
	{
		Thread::Mutex::Scoped l(locker_maxplayer);	
		max_player_num = num; 
		fake_max_player_num = fake_num;
	}

	size_t GetPlayerLimit() 
	{ 
		Thread::Mutex::Scoped l(locker_maxplayer);	
		return max_player_num;
	}
	size_t GetFakePlayerLimit()
	{
		Thread::Mutex::Scoped l(locker_maxplayer);	
		return fake_max_player_num;
	}
	void UserLogin(int userid, const Octets& account, int linksid, int localsid, bool isgm, int type, int data, int ip);
	void UserLogout(UserInfo * pinfo, bool iskick=false);
	void RoleLogout(UserInfo * pinfo);
	void ContinueLogin(int userid, bool result);
	bool OnPlayerLogout(PlayerLogout& cmd);
	PlayerInfo* RoleLogin( UserInfo* user, int roleid)
	{
		if(user->role)
		{
			rolemap.erase(user->role->roleid);
			delete user->role;
		}
		PlayerInfo* role = new PlayerInfo(user, roleid);
		user->role = role;
		user->roleid = roleid;
		user->status = _STATUS_READYGAME;
		rolemap[roleid] = role;
		DEBUG_PRINT("UserContainer::RoleLogin: userid=%d, logicuid=%d, roleid=%d\n", user->userid, user->logicuid, user->roleid);
		return role;
	}
	static int Roleid2Userid(int roleid)
	{
		UidMap::iterator it = instance.uidmap.find(LOGICUID(roleid));
		if(it!=instance.uidmap.end())
		{
			return it->second;
		}
		else
		{
			DEBUG_PRINT("UserContainer::Roleid2Userid: Failed roleid=%d\n", roleid);
		}
		return 0;
	}
	void InsertLogicuid(int userid, int logicuid)
	{
		uidmap[logicuid] = userid;
		DEBUG_PRINT("UserContainer::InsertLogicuid: userid=%d, logicuid=%d\n", userid, logicuid);
	}
	bool CheckSwitch(PlayerInfo* info, int roleid, int linkid,unsigned int localsid, Protocol::Manager *manager,unsigned int sid);
};

};

#endif
