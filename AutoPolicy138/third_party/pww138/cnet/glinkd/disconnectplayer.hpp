
#ifndef __GNET_DISCONNECTPLAYER_HPP
#define __GNET_DISCONNECTPLAYER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "glinkserver.hpp"
namespace GNET
{

class DisconnectPlayer : public GNET::Protocol
{
	#include "disconnectplayer"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		GLinkServer* lsm=GLinkServer::GetInstance();
		RoleData *roledata = lsm->GetRoleInfo(roleid);
		if (!roledata) return;
		if ( roledata->roleid!=roleid ) return;
		localsid=roledata->sid;
		lsm->Close(localsid);
		lsm->ActiveCloseSession(localsid);
		DEBUG_PRINT("LinkServer::DisconnectPlayer:: Active Close session %d(roleid=%d)\n",localsid,roleid);
	}
};

};

#endif
