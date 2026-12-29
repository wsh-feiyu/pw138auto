
#ifndef __GNET_KICKOUTUSER_HPP
#define __GNET_KICKOUTUSER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "linkserver.hpp"
namespace GNET
{

class KickoutUser : public GNET::Protocol
{
	#include "kickoutuser"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		LinkServer* lsm=LinkServer::GetInstance();
		Thread::RWLock::RDScoped l(lsm->locker_map);
		if (lsm->ValidUser(localsid,userid))
		{
			DEBUG_PRINT("linkd::send kickout user(id=%d,sid=%d) to client.\n",userid,localsid);
			lsm->SessionError(localsid,ERR_KICKOUT,"Be kicked out.");
		}
	}
};

};

#endif
