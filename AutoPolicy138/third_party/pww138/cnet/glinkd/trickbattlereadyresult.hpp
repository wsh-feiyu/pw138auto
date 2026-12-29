
#ifndef __GNET_TRICKBATTLEREADYRESULT_HPP
#define __GNET_TRICKBATTLEREADYRESULT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class TrickBattleReadyResult : public GNET::Protocol
{
	#include "trickbattlereadyresult"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		if(!GLinkServer::ValidRole(sid,roleid)) {
			GLinkServer::GetInstance()->SessionError(sid, ERR_INVALID_ACCOUNT, "Error userid or roleid.");
			return;
		}
		
		GDeliveryClient::GetInstance()->SendProtocol(this);
	}
};

};

#endif
