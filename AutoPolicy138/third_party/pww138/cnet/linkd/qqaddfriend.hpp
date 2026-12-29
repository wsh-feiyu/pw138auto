
#ifndef __GNET_QQADDFRIEND_HPP
#define __GNET_QQADDFRIEND_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "linkserver.hpp"
#include "deliveryclient.hpp"
#include "statusannounce.hpp"
#include "qqaddfriendrqst.hrp"
namespace GNET
{

class QQAddFriend : public GNET::Protocol
{
	#include "qqaddfriend"
	void SendRequest2Client(unsigned int sid)
	{
		LinkServer::GetInstance()->Send(sid,
			Rpc::Call(RPC_QQADDFRIENDRQST, QQAddFriendRqstArg(srcroleid, srczoneid,srcrolename, dstroleid, dstzoneid, dstrolename))
		);
	}

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		LinkServer* lsm=LinkServer::GetInstance();
		DeliveryClient* dcm=DeliveryClient::GetInstance();
		if (manager==lsm)
		{
			Thread::RWLock::RDScoped l(lsm->locker_map);
			if (!lsm->ValidSid(sid)) return;
			if (ROLEID2USERID(srcroleid)!=lsm->useridmap[sid]) return;
			localsid=sid;
			DEBUG_PRINT("linkd::receive qqaddfriend query from client, srcroleid=%d dstroleid=%d(send to delivery)\n",srcroleid,dstroleid);
			dcm->SendProtocol(this);
		}
		else if (manager==dcm)
		{
			DEBUG_PRINT("linkd::receive qqaddfriend query from delivery, srcroleid=%d dstroleid=%d\n",srcroleid,dstroleid);
			Thread::RWLock::RDScoped l(lsm->locker_map);
			LinkServer::UserInfoMap::iterator it=lsm->userinfomap.find(ROLEID2USERID(dstroleid));
			if (it!=lsm->userinfomap.end() && (*it).second.sid==localsid)
			{
				if ((*it).second.status == _STATUS_READYLOGIN) return;
				lsm->Send((*it).second.sid,this);
			}	
			else
			{
				dcm->SendProtocol(StatusAnnounce (ROLEID2USERID(dstroleid),localsid,_STATUS_OFFLINE));
			}
		}
	}
};

};

#endif
