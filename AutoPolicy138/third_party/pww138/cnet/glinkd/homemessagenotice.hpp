
#ifndef __GNET_HOMEMESSAGENOTICE_HPP
#define __GNET_HOMEMESSAGENOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomemessageentry"
#include "ghomemessage"
#include "glinkserver.hpp"

namespace GNET
{

class HomeMessageNotice : public GNET::Protocol
{
	#include "homemessagenotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GLinkServer::GetInstance()->Send(localsid,this);
	}
};

};

#endif
