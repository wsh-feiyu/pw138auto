
#ifndef __GNET_STATUSANNOUNCE_HPP
#define __GNET_STATUSANNOUNCE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "linkserver.hpp"
#include "deliveryclient.hpp"
namespace GNET
{

class StatusAnnounce : public GNET::Protocol
{
	#include "statusannounce"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		LinkServer* lsm=LinkServer::GetInstance();
		if (manager==lsm)
		{
			Thread::RWLock::RDScoped l(lsm->locker_map);
			if (!lsm->ValidSid(sid)) return;
			this->userid=lsm->useridmap[sid];
			this->localsid=sid;
			if (this->status == _STATUS_OFFLINE) this->status = _STATUS_HIDDEN; //client can not send _STATUS_OFFLINE to delivery
			DeliveryClient::GetInstance()->SendProtocol(this);
			DEBUG_PRINT("Linkd::Receive statusannnounce from client,srcid=%d status=%d,send it to delivery.\n",userid,status);
		}
		else
		{
			/*message come from delivery, reserved*/
		}
	}
};

};

#endif
