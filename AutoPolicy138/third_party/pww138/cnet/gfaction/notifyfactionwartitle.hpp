
#ifndef __GNET_NOTIFYFACTIONWARTITLE_HPP
#define __GNET_NOTIFYFACTIONWARTITLE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class NotifyFactionWarTitle : public GNET::Protocol
{
	#include "notifyfactionwartitle"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
