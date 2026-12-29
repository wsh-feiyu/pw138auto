
#ifndef __GNET_HOMEGETSPOUSEINFORE_HPP
#define __GNET_HOMEGETSPOUSEINFORE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

namespace GNET
{

class HomeGetSpouseInfoRe : public GNET::Protocol
{
	#include "homegetspouseinfore"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
