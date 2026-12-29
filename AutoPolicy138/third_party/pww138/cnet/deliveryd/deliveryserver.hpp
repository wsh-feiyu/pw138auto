#ifndef __GNET_DELIVERYSERVER_HPP
#define __GNET_DELIVERYSERVER_HPP

#include "protocol.h"
#include "cache.h"
#include "friendbrief"
namespace GNET
{
struct roleid_t
{
	char zoneid;
	int	 roleid;
	roleid_t() {};
	roleid_t(char _z,int _r) : zoneid(_z),roleid(_r) { }
	void operator=(const roleid_t& _rhs) { zoneid=_rhs.zoneid; roleid=_rhs.roleid; }
	bool operator()(const roleid_t& _role1,const roleid_t& _role2) const
	{
		if (_role1.zoneid == _role2.zoneid) return _role1.roleid < _role2.roleid;
		return _role1.zoneid < _role2.zoneid;
	}
	bool operator==(const roleid_t& _rhs) const { return zoneid==_rhs.zoneid && roleid==_rhs.roleid; }
};	
struct role_pair_t
{
	struct roleid_t my_roleid;
	struct roleid_t frd_roleid;
	role_pair_t(const roleid_t& _m,const roleid_t& _r): my_roleid(_m), frd_roleid(_r) { }
	void operator=(const role_pair_t& _rhs) { my_roleid=_rhs.my_roleid; frd_roleid=_rhs.frd_roleid; }
	bool operator==(const role_pair_t& _pair) const
	{ return my_roleid==_pair.my_roleid && frd_roleid==_pair.frd_roleid; }
};
struct role_info_t
{
	int 	status;
	Octets	name;
	role_info_t() {};
	role_info_t(int _status,Octets _name):status(_status),name(_name) { }
};
//typedef std::multimap<roleid_t,roleid_t,roleid_t> AsFriendArray;
//typedef std::map<roleid_t,unsigned char/* status */,roleid_t> RoleStatusMap;
typedef std::vector<role_pair_t> AsFriendRole;
typedef std::map<roleid_t,role_info_t,roleid_t> RoleStatusMap;
//typedef std::vector<std::pair<roleid_t,role_info_t> > RoleStatusArray;
typedef std::vector<int> AsFriendUser;	

struct UserInfo
{
	int 			userid;
	unsigned int 	sid;
	unsigned int 	localsid;
	int 			status;
	bool 			blFromCache;  // if the data is get from cache, then set this flag
	AsFriendUser	asfriend_user;
	AsFriendRole	asfriend_role;
	RoleStatusMap	rolestatus;
	
	UserInfo()
	{ }
	UserInfo(int uid,unsigned int s,unsigned int lsid,int st,bool blCache=false):userid(uid),sid(s),localsid(lsid),status(st),blFromCache(blCache)
	{ }
};
class DeliveryServer : public Protocol::Manager
{
	static DeliveryServer instance;
	size_t		accumulate_limit;
	const Session::State *GetInitState() const;
	bool OnCheckAccumulate(size_t size) const { return accumulate_limit == 0 || size < accumulate_limit; }
	void OnAddSession(Session::ID sid);
	void OnDelSession(Session::ID sid);

public:
	static DeliveryServer *GetInstance() { return &instance; }
	std::string Identification() const { return "DeliveryServer"; }
	void SetAccumulate(size_t size) { accumulate_limit = size; }
	DeliveryServer() : accumulate_limit(0)
	{
		uicache.init(102400,-1,60);
		flcache.init(102400,-1,60);
	}
	
	typedef std::map<int,UserInfo> UserSessionMap;
	UserSessionMap usmap;
	Thread::RWLock locker_usmap;

	typedef std::vector<std::pair<char/*zoneid*/,unsigned int/*session id*/> > ZoneArray;
	ZoneArray zonearray;
	Thread::Mutex locker_zonearray;
	
	typedef Cache<int,UserInfo>	UserInfoCache;
	UserInfoCache uicache;

	typedef Cache<int,FriendBriefVector> FriendListCache;
	FriendListCache flcache;

};

};
#endif
