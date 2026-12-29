
#ifndef __GNET_REQUESTHOMEINFO_HPP
#define __GNET_REQUESTHOMEINFO_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomeinforequest"
#include "glinkserver.hpp"
#include "gdeliveryclient.hpp"

namespace GNET
{

class RequestHomeInfo : public GNET::Protocol
{
	#include "requesthomeinfo"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		if ( !GLinkServer::ValidRole(sid,roleid) ) return;
        this->localsid=sid;
		bool sent = GDeliveryClient::GetInstance()->SendProtocol(this);
		if (requesttype == 5)
			printf("Home treasure request: role=%d, tid=%d, count=%u, queued=%d\n",
				roleid, requests.size() ? requests[0].id : 0, (unsigned)requests.size(), sent);
	}
};

};

#endif
