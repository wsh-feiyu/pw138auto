
#ifndef __GNET_HOMEMANAGE_HPP
#define __GNET_HOMEMANAGE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "glinkserver.hpp"
#include "gdeliveryclient.hpp"

#include "ghomeitem"

namespace GNET
{

class HomeManage : public GNET::Protocol
{
	#include "homemanage"
	enum
	{
		HOME_MANAGE_ENDEDIT = 7
	};

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		if( managetype == HOME_MANAGE_ENDEDIT && GLinkServer::ValidRole(sid, roleid) )
		{
        	GDeliveryClient::GetInstance()->SendProtocol(this);
		}
	}
};

};

#endif

