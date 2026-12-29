
#ifndef __GNET_HOMEPLAYERINFONOTICE_HPP
#define __GNET_HOMEPLAYERINFONOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "groleinventory"
#include "ghomeplayerdata"
#include "glinkserver.hpp"

namespace GNET
{

class HomePlayerInfoNotice : public GNET::Protocol
{
	#include "homeplayerinfonotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GLinkServer::GetInstance()->Send(localsid,this);
	}
};

};

#endif
