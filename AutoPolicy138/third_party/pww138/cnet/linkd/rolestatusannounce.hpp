
#ifndef __GNET_ROLESTATUSANNOUNCE_HPP
#define __GNET_ROLESTATUSANNOUNCE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "linkserver.hpp"
#include "deliveryclient.hpp"
namespace GNET
{

class RoleStatusAnnounce : public GNET::Protocol
{
	#include "rolestatusannounce"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		LinkServer* lsm=LinkServer::GetInstance();
		if (manager==lsm)
		{
			Thread::RWLock::RDScoped l(lsm->locker_map);
			if (!lsm->ValidSid(sid)) return;
			if (lsm->useridmap[sid]!=ROLEID2USERID(roleid)) return;
			this->localsid=sid;
			DeliveryClient::GetInstance()->SendProtocol(this);
			DEBUG_PRINT("Linkd::Receive rolestatusannnounce from client,roleid=%d,zoneid=%d,status=%d,send it to delivery.\n",roleid,zoneid,status);
		}
		else
		{
			/*message come from delivery, reserved*/
		}
	}
};

};

#endif
