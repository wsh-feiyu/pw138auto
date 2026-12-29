
#ifndef __GNET_HOMEINFONOTICE_HPP
#define __GNET_HOMEINFONOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomeitem"
#include "ghomedata"
#include "glinkserver.hpp"

namespace GNET
{

class HomeInfoNotice : public GNET::Protocol
{
	#include "homeinfonotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GLinkServer::GetInstance()->Send(localsid,this);
	}
};

};

#endif
