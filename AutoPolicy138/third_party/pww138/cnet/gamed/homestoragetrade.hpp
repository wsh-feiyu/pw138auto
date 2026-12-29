
#ifndef __GNET_HOMESTORAGETRADE_HPP
#define __GNET_HOMESTORAGETRADE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "groleinventory"

namespace GNET
{

class HomeStorageTrade : public GNET::Protocol
{
	#include "homestoragetrade"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
