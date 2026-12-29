
#ifndef __GNET_HOMEMESSAGENOTICE_HPP
#define __GNET_HOMEMESSAGENOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomemessageentry"
#include "ghomemessage"

namespace GNET
{

class HomeMessageNotice : public GNET::Protocol
{
	#include "homemessagenotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
