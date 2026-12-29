
#ifndef __GNET_DELIVERSTATUS_HPP
#define __GNET_DELIVERSTATUS_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

namespace GNET
{

class DeliverStatus : public GNET::Protocol
{
	#include "deliverstatus"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
