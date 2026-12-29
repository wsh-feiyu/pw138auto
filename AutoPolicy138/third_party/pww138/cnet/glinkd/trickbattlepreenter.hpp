
#ifndef __GNET_TRICKBATTLEPREENTER_HPP
#define __GNET_TRICKBATTLEPREENTER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class TrickBattlePreEnter : public GNET::Protocol
{
	#include "trickbattlepreenter"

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
