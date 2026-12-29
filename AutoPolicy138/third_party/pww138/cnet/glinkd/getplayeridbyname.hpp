
#ifndef __GNET_GETPLAYERIDBYNAME_HPP
#define __GNET_GETPLAYERIDBYNAME_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "glinkserver.hpp"
#include "gdeliveryclient.hpp"
namespace GNET
{

class GetPlayerIDByName : public GNET::Protocol
{
	#include "getplayeridbyname"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		if ( !CHECK_NAME(rolename) ) return;
		this->localsid=sid;
		GDeliveryClient::GetInstance()->SendProtocol(this);		
	}
};

};

#endif
