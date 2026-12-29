
#ifndef __GNET_SENDMSG_HPP
#define __GNET_SENDMSG_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "linkserver.hpp"
#include "deliveryclient.hpp"
#include "statusannounce.hpp"

namespace GNET
{

class SendMsg : public GNET::Protocol
{
	#include "sendmsg"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		LinkServer *lsm = (LinkServer *)LinkServer::GetInstance();
		Thread::RWLock::RDScoped l(lsm->locker_map);
		if (manager == lsm)
		{
			if (!lsm->ValidSid(sid)) return;
			if (ROLEID2USERID(srcroleid) != lsm->useridmap[sid])
			{
				DEBUG_PRINT ("linkd::Invalid srcrid, srcid=%d,correct userid=%d\n",ROLEID2USERID(srcroleid),lsm->useridmap[sid]);
				return;
			}
			LinkServer::UserInfoMap::iterator it = lsm->userinfomap.find(ROLEID2USERID(dstroleid));
			if (it != lsm->userinfomap.end() && (*it).second.status!=_STATUS_READYLOGIN)
			{
				DEBUG_PRINT ("linkd::sendmsg to client.\n");
				lsm->Send((*it).second.sid, this);
			} 
			else
			{
				DEBUG_PRINT ("linkd::sendmsg to delivery.\n");
				if (!DeliveryClient::GetInstance()->SendProtocol(this))
				{
					lsm->Send(sid, StatusAnnounce(ROLEID2USERID(dstroleid), 0, _STATUS_OFFLINE));
				}
			}
		}
		else
		{
			LinkServer::UserInfoMap::iterator it = lsm->userinfomap.find(ROLEID2USERID(dstroleid));
			if (it != lsm->userinfomap.end() && (*it).second.sid==localsid )
			{
				if ((*it).second.status == _STATUS_READYLOGIN) return;
				lsm->Send((*it).second.sid, this);
			}
			else
			{
				DeliveryClient::GetInstance()->SendProtocol(StatusAnnounce(ROLEID2USERID(dstroleid), localsid, _STATUS_OFFLINE));
			}
		}
	}
};

};

#endif
