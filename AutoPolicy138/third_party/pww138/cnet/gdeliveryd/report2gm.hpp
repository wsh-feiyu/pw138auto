
#ifndef __GNET_REPORT2GM_HPP
#define __GNET_REPORT2GM_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "gdeliveryserver.hpp"
#include "report2gm_re.hpp"
namespace GNET
{

class Report2GM : public GNET::Protocol
{
	#include "report2gm"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		this->zoneid=dsm->zoneid;
		if ( dsm->Send(dsm->webservice_server, this) )
		{
			dsm->Send(sid,Report2GM_Re(ERR_SUCCESS,roleid,localsid));
		}
		else
			dsm->Send(sid,Report2GM_Re(ERR_GENERAL,roleid,localsid));
	}
};

};

#endif
