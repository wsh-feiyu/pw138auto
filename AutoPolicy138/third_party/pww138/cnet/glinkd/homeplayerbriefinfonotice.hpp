
#ifndef __GNET_HOMEPLAYERBRIEFINFONOTICE_HPP
#define __GNET_HOMEPLAYERBRIEFINFONOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomeplayerdatabrief"
#include "glinkserver.hpp"

namespace GNET
{

class HomePlayerBriefInfoNotice : public GNET::Protocol
{
	#include "homeplayerbriefinfonotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GLinkServer::GetInstance()->Send(localsid,this);
	}
};

};

#endif
