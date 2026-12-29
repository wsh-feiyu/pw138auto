
#ifndef __GNET_REQUESTHOMEINFO_HPP
#define __GNET_REQUESTHOMEINFO_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomeinforequest"

namespace GNET
{

class RequestHomeInfo : public GNET::Protocol
{
	#include "requesthomeinfo"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
