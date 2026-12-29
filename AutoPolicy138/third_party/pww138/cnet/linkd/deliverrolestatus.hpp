
#ifndef __GNET_DELIVERROLESTATUS_HPP
#define __GNET_DELIVERROLESTATUS_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "linkserver.hpp"
#include "deliveryclient.hpp"
#include "rolestatusannounce.hpp"
namespace GNET
{

class DeliverRoleStatus : public GNET::Protocol
{
	#include "deliverrolestatus"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		LinkServer* lsm=LinkServer::GetInstance();
		Thread::RWLock::RDScoped l(lsm->locker_map);	
		LinkServer::UserInfoMap::iterator it=lsm->userinfomap.find(ROLEID2USERID(dstroleid));
		if (it!=lsm->userinfomap.end() && (*it).second.sid==localsid)	
		{
			if ((*it).second.status == _STATUS_READYLOGIN) return;
			if (status == _STATUS_HIDDEN) status = _STATUS_OFFLINE;   //do not send status_hidden to client
			DEBUG_PRINT("linkd::Receive deliveryrolestatus(srcroleid=%d,srczoneid=%d,status=%d), send it to dstroleid=%d,dstzoneid=%d\n",srcroleid,srczoneid,status,dstroleid,dstzoneid);
			lsm->Send((*it).second.sid, this);
		}
		else
		{
			DeliveryClient::GetInstance()->SendProtocol(StatusAnnounce(ROLEID2USERID(dstroleid), localsid, _STATUS_OFFLINE));
		}

	}
};

};

#endif
