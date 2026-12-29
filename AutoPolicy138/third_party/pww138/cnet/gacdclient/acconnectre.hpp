
#ifndef __GNET_ACCONNECTRE_HPP
#define __GNET_ACCONNECTRE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "acquery.hpp"
#include "ganticheaterclient.hpp"

namespace GNET
{

class ACConnectRe : public GNET::Protocol
{
	#include "acconnectre"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		//printf("got pro acconnectre\n");
		((GAntiCheaterClient*)manager)->SetZoneID(aid);
		//printf("client [%s] set zoneid = %d! on sid %d\n", aid, sid);		
		ACQuery p;
		p.acq.query_type = AC_QUERY_VERSION;
		GAntiCheaterClient::SendProtocol(p, aid);
	}
};

};

#endif
