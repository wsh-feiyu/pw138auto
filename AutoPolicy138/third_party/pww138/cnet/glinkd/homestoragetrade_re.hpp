
#ifndef __GNET_HOMESTORAGETRADE_RE_HPP
#define __GNET_HOMESTORAGETRADE_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "glinkserver.hpp"

#include "groleinventory"

namespace GNET
{

class HomeStorageTrade_Re : public GNET::Protocol
{
	#include "homestoragetrade_re"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GLinkServer::GetInstance()->Send(localsid,this);
	}
};

};

#endif
