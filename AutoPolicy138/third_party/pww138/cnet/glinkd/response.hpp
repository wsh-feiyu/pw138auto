
#ifndef __GNET_RESPONSE_HPP
#define __GNET_RESPONSE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "glinkserver.hpp"
#include "gquerypasswd.hrp"
#include "matrixpasswd.hrp"
#include "matrixpasswd2.hrp"
namespace GNET
{

class Response : public GNET::Protocol
{
	#include "response"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		DEBUG_PRINT ("glinkd::receive response from client. identity=%.*s(%d),sid=%d\n",
				identity.size(),(char*)identity.begin(),identity.size(),sid);
		GLinkServer *lsm = (GLinkServer *)manager;
		if (!lsm->ValidSid(sid)) return;
		
		SessionInfo *pInfo = &lsm->sessions[sid];
		if(!pInfo)
			return;
		Rpc *rpc = NULL;
		int client_ip = (((struct sockaddr_in*)(pInfo->peer))->sin_addr.s_addr);
		
		if(lsm->GetAUVersion() == 0)
		{
			rpc=Rpc::Call(RPC_MATRIXPASSWD,MatrixPasswdArg(identity,pInfo->challenge,client_ip));
			((MatrixPasswd* )rpc)->link_save_sid = sid;
		}
		else
		{
			rpc=Rpc::Call(RPC_MATRIXPASSWD2,MatrixPasswdArg(identity,pInfo->challenge,client_ip));
			((MatrixPasswd2 *)rpc)->link_save_sid = sid;
		}
		
		lsm->halfloginset.insert(sid);
		pInfo->identity.swap(identity);
		pInfo->response.swap(response);
		if ( lsm->IsListening() && lsm->ExceedHalfloginLimit(lsm->halfloginset.size()) )
		{
			DEBUG_PRINT("glinkd::response:: halfloginuser exceed max number. PassiveIO closed. user size=%d\n",
					lsm->halfloginset.size());
			lsm->StopListen();
		}

		if (!GDeliveryClient::GetInstance()->SendProtocol(rpc))
		{
			lsm->SessionError(sid,ERR_COMMUNICATION,"Server Network Error.");
		}
		else
		{
			lsm->ChangeState(sid,&state_GResponseReceive);
		}
	}
};
};

#endif
