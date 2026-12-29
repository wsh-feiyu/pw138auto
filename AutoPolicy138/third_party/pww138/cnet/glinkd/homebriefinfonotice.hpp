
#ifndef __GNET_HOMEBRIEFINFONOTICE_HPP
#define __GNET_HOMEBRIEFINFONOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomedatabrief"
#include "glinkserver.hpp"

namespace GNET
{

class HomeBriefInfoNotice : public GNET::Protocol
{
	#include "homebriefinfonotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GLinkServer::GetInstance()->Send(localsid,this);
	}
};

};

#endif
