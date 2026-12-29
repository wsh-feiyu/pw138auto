
#ifndef __GNET_GHOMESERVERANNOUNCE_HPP
#define __GNET_GHOMESERVERANNOUNCE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

namespace GNET
{

class GHomeServerAnnounce : public GNET::Protocol
{
	#include "ghomeserverannounce"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
