#ifndef __GNET_HOMEGETSPOUSEINFORE_HPP
#define __GNET_HOMEGETSPOUSEINFORE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "glinkserver.hpp"
#include "gdeliveryclient.hpp"

namespace GNET
{

class HomeGetSpouseInfoRe : public GNET::Protocol
{
	#include "homegetspouseinfore"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GLinkServer::GetInstance()->Send(localsid,this);
	}
};

};

#endif
