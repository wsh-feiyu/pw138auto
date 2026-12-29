
#ifndef __GNET_HOMEMANAGERE_HPP
#define __GNET_HOMEMANAGERE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomedatabrief3"

namespace GNET
{

class HomeManageRe : public GNET::Protocol
{
	#include "homemanagere"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
