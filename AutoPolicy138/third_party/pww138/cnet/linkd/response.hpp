
#ifndef __GNET_RESPONSE_HPP
#define __GNET_RESPONSE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "linkserver.hpp"
#include "authclient.hpp"
#include "querypasswd.hrp"
#include "gquerypasswd.hrp"
namespace GNET
{

class Response : public GNET::Protocol
{
	#include "response"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		DEBUG_PRINT("linkd::process response....\n");
		LinkServer *lsm = (LinkServer *)manager;
		Thread::RWLock::WRScoped l(lsm->locker_map);
		if (!lsm->ValidSid(sid)) return;
		lsm->identitymap[sid].swap(identity);
		lsm->responsemap[sid].swap(response);
		DEBUG_PRINT("linkd::send gquerypasswd to qqau....\n");
		//QueryPasswd* rpc = (QueryPasswd*)Rpc::Call(RPC_QUERYPASSWD, QueryPasswdArg(lsm->identitymap[sid]));
		GQueryPasswd* rpc = (GQueryPasswd*)Rpc::Call(RPC_GQUERYPASSWD, GQueryPasswdArg(lsm->identitymap[sid],lsm->challengemap[sid]));
		rpc->link_save_sid = sid;
		AuthClient::GetInstance()->SendProtocol(rpc);
		lsm->ChangeState(sid,&state_ResponseReceive);
	}
};

};

#endif
