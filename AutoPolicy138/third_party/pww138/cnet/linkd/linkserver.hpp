#ifndef __GNET_LINKSERVER_HPP
#define __GNET_LINKSERVER_HPP

#include "protocol.h"

namespace GNET
{

struct UserInfo
{
	Protocol::Manager::Session::ID sid;
	int status;
	UserInfo() : sid(0) { }
};

class LinkServer : public Protocol::Manager
{
	static LinkServer instance;
	size_t		accumulate_limit;
	const Session::State *GetInitState() const;
	bool OnCheckAccumulate(size_t size) const { return accumulate_limit == 0 || size < accumulate_limit; }

	void OnAddSession(Session::ID sid);
	void OnDelSession(Session::ID sid);
public:
	static LinkServer *GetInstance() { return &instance; }
	std::string Identification() const { return "LinkServer"; }
	void SetAccumulate(size_t size) { accumulate_limit = size; }
	LinkServer() : accumulate_limit(0) { }

	void SessionError(Session::ID sid, int errcode, const char *info);
	Thread::RWLock locker_map;
	typedef std::map<Session::ID, Octets> ChallengeMap;
	typedef std::map<Session::ID, Octets> IdentityMap;
	typedef std::map<Session::ID, Octets> ResponseMap;
	typedef std::map<Session::ID, int>    UserIDMap;
	typedef std::map<int, UserInfo>       UserInfoMap;
	ChallengeMap challengemap;
	IdentityMap  identitymap;
	ResponseMap  responsemap;
	UserIDMap    useridmap;
	UserInfoMap  userinfomap;

	bool ValidSid(Session::ID sid) const { return challengemap.find(sid) != challengemap.end(); }
	static bool ValidUser(Session::ID sid, int userid);
};

};
#endif
