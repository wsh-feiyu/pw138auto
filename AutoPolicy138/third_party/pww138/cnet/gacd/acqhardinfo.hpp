
#ifndef __GNET_ACQHARDINFO_HPP
#define __GNET_ACQHARDINFO_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

namespace GNET
{

class ACQHardInfo : public GNET::Protocol
{
	#include "acqhardinfo"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
