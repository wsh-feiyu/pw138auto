
#ifndef __GNET_DELIVERSTATUS_HPP
#define __GNET_DELIVERSTATUS_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "linkserver.hpp"
#include "deliveryclient.hpp"
#include "statusannounce.hpp"
namespace GNET
{

class DeliverStatus : public GNET::Protocol
{
	#include "deliverstatus"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		LinkServer* lsm=LinkServer::GetInstance();
		Thread::RWLock::RDScoped l(lsm->locker_map);	
		LinkServer::UserInfoMap::iterator it=lsm->userinfomap.find(dstid);
		if (it!=lsm->userinfomap.end() && (*it).second.sid==localsid )	
		{
			if ((*it).second.status == _STATUS_READYLOGIN) return;
			if (status == _STATUS_HIDDEN) status = _STATUS_OFFLINE;   //do not send status_hidden to client
			DEBUG_PRINT("linkd::Receive deliverystatus(srcid=%d,status=%d), send it to dstid=%d\n",srcid,status,dstid);
			lsm->Send((*it).second.sid, StatusAnnounce(srcid, _SID_INVALID, status));
		}
		else
		{
			DeliveryClient::GetInstance()->SendProtocol(StatusAnnounce(dstid, localsid, _STATUS_OFFLINE));
		}
	}
};

};

#endif
