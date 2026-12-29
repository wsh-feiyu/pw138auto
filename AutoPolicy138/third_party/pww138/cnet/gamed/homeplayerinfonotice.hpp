
#ifndef __GNET_HOMEPLAYERINFONOTICE_HPP
#define __GNET_HOMEPLAYERINFONOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "groleinventory"
#include "ghomeplayerdata"

namespace GNET
{

class HomePlayerInfoNotice : public GNET::Protocol
{
	#include "homeplayerinfonotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
