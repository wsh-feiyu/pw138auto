
#ifndef __GNET_HOMECHANGERE_HPP
#define __GNET_HOMECHANGERE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

namespace GNET
{

class HomeChangeRe : public GNET::Protocol
{
	#include "homechangere"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
