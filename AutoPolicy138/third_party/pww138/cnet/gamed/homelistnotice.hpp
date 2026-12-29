
#ifndef __GNET_HOMELISTNOTICE_HPP
#define __GNET_HOMELISTNOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomedatabrief2"

namespace GNET
{

class HomeListNotice : public GNET::Protocol
{
	#include "homelistnotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
