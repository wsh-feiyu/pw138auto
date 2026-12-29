
#ifndef __GNET_HOMEMANAGE_HPP
#define __GNET_HOMEMANAGE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomeitem"

namespace GNET
{

class HomeManage : public GNET::Protocol
{
	#include "homemanage"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
