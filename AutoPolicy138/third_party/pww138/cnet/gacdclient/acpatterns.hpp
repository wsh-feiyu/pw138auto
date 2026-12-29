
#ifndef __GNET_ACPATTERNS_HPP
#define __GNET_ACPATTERNS_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

namespace GNET
{

class ACPatterns : public GNET::Protocol
{
	#include "acpatterns"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
