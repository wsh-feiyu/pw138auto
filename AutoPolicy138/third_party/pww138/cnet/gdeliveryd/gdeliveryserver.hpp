#ifndef __GNET_GDELIVERYSERVER_HPP
#define __GNET_GDELIVERYSERVER_HPP

#include "protocol.h"
#include "macros.h"

#include "cache.h"
#include "groleforbid"
#include "grolebase"
//#include "hashstring.h"
#include <map>
#include <set>
#include <vector>
#include "serverattr.h"
namespace GNET
{
class GDeliveryServer : public Protocol::Manager
{
	static GDeliveryServer instance;
	size_t		accumulate_limit;
	const Session::State *GetInitState() const;
	bool OnCheckAccumulate(size_t size) const { return accumulate_limit == 0 || size < accumulate_limit; }
	void OnAddSession(Session::ID sid);
	void OnDelSession(Session::ID sid);
	
public:
	static GDeliveryServer *GetInstance() { return &instance; }
	std::string Identification() const { return "GDeliveryServer"; }
	void SetAccumulate(size_t size) { accumulate_limit = size; }
	GDeliveryServer() : accumulate_limit(0)
	{
	   rbcache.init(102400,-1,900);	
	   webservice_server=_SID_INVALID;
	}

	bool IsFreeZone() { return aid==freeaid; }
	//rolebase info cache
    typedef Cache<int/*roleid*/,GRoleBase> RoleBaseCache;
    RoleBaseCache rbcache;	

	char	zoneid; //game zone id
	char	aid;	//accounting area id
	char    freeaid;
	int		freecreatime;
	bool IsFreeForAll() const { return freecreatime == 0 ; }
	bool IsFreeForNone() const { return freecreatime == ~0 ; }
	bool IsFreeForUser(int creatime ) const { 
		return freecreatime == 0 || freecreatime != ~0 && freecreatime < creatime;
	}
	unsigned int webservice_server;	//sid of the webservice server
	std::set<unsigned int> webservice_sessions;	//记录每个已声明为 Web 工具的会话，避免并发短连接互相覆盖身份
	ServerAttr serverAttr;
};

};
#endif
