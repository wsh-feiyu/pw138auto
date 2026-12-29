
#ifndef __GNET_HOMECHANGERE_HPP
#define __GNET_HOMECHANGERE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomeitem"
#include "ghomedata"
#include "glinkserver.hpp"

namespace GNET
{

class HomeChangeRe : public GNET::Protocol
{
	#include "homechangere"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GLinkServer::GetInstance()->Send(localsid,this);
	}
};

};

#endif
