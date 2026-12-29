#ifndef __GNET_HOMEGETSPOUSEINFO_HPP
#define __GNET_HOMEGETSPOUSEINFO_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "glinkserver.hpp"
#include "gdeliveryclient.hpp"

namespace GNET
{

class HomeGetSpouseInfo : public GNET::Protocol
{
	#include "homegetspouseinfo"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		this->localsid=sid;
		GDeliveryClient::GetInstance()->SendProtocol(this);		
	}
};

};

#endif
