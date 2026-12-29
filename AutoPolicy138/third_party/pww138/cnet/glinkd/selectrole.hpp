
#ifndef __GNET_SELECTROLE_HPP
#define __GNET_SELECTROLE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "glinkserver.hpp"
#include "gdeliveryclient.hpp"
#include "gproviderserver.hpp"
#include "playerlogin.hpp"
namespace GNET
{

class SelectRole : public GNET::Protocol
{
	#include "selectrole"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GLinkServer* lsm=GLinkServer::GetInstance();

		/* if (!GLinkServer::ValidRole(sid,roleid))
		{
			DEBUG_PRINT("LinkServer::SelectRole:: Active Close Session %d(roleid=%d)\n",sid,roleid);
			lsm->Close(sid);
			lsm->ActiveCloseSession(sid);
			return;
		}*/
		if (GDeliveryClient::GetInstance()->SendProtocol(PlayerLogin(roleid,GProviderServer::GetProviderServerID(),sid)))
		{
			lsm->ChangeState(sid,&state_GSelectRoleReceive);
			DEBUG_PRINT("\t*************glinkd::Change to GSelectRoleReceive State(sid=%d) ****************\n",sid);
		}
		else
		{
			DEBUG_PRINT("GLinkd::selectrole, server network error\n");
			GLinkServer::GetInstance()->SessionError(sid,ERR_COMMUNICATION,"Server Network Error.");
		}
	}
};

};

#endif
