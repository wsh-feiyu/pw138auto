
#ifndef __GNET_GMFORBIDSELLPOINT_HPP
#define __GNET_GMFORBIDSELLPOINT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "glinkserver.hpp"
#include "gdeliveryclient.hpp"

namespace GNET
{

class GMForbidSellPoint : public GNET::Protocol
{
	#include "gmforbidsellpoint"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		GLinkServer* lsm=GLinkServer::GetInstance();
		if ( !lsm->ValidRole(sid,gmroleid) )
		   	return;
		Log::formatlog("sellpoint","forbidsellpoint. switch to %s,roleid=%d(u:%d),sid=%d\n",blOn ? "ON":"OFF",gmroleid,gmroleid,sid);
		localsid=sid;
		GDeliveryClient::GetInstance()->SendProtocol(this);
	}
};

};

#endif
