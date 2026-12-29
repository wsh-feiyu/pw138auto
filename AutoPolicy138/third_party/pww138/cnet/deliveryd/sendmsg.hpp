
#ifndef __GNET_SENDMSG_HPP
#define __GNET_SENDMSG_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "qqdbclient.hpp"
#include "deliveryserver.hpp"
#include "msgsendoffline.hrp"
namespace GNET
{

class SendMsg : public GNET::Protocol
{
	#include "sendmsg"
	void DumpMessage()
	{
		DEBUG_PRINT ("deliveryd:: sendmsg : dump the message.\n");	
		GNET::QQDBClient::DispatchProtocol( ROLEID2USERID(dstroleid), Rpc::Call(RPC_MSGSENDOFFLINE,MsgSendOfflineArg(_MSG_CONVERSATION,srczoneid,srcroleid,dstzoneid,dstroleid,msg)) );
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		DeliveryServer* dsm=(DeliveryServer*)manager;
		Thread::RWLock::RDScoped l(dsm->locker_usmap);
		DeliveryServer::UserSessionMap::iterator it=dsm->usmap.find(ROLEID2USERID(dstroleid));
		if (it==dsm->usmap.end())
		{
			/*dump the message*/
			DumpMessage();
		}
		else if ((*it).second.status == _STATUS_READYLOGIN)
		{
			DumpMessage();
		}
		else
		{
			DEBUG_PRINT ("deliveryd:: sendmsg : send message to proper linkserver.\n");	
			this->localsid=(*it).second.localsid;
			dsm->Send((*it).second.sid,this);
		}
	}
};

};

#endif
