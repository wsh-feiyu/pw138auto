
#ifndef __GNET_ENTERWORLD_HPP
#define __GNET_ENTERWORLD_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "glinkserver.hpp"
#include "gdeliveryclient.hpp"
#include "gproviderserver.hpp"
namespace GNET
{

class EnterWorld : public GNET::Protocol
{
	#include "enterworld"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		DEBUG_PRINT("glinkd:: receive enterworld from client. send to delivery. roleid=%d,localsid=%d\n",roleid,sid);
		GLinkServer* lsm=GLinkServer::GetInstance();
		{
		RoleData *roledata = lsm->GetRoleInfo(roleid);
		if (!roledata)
		{ 
			DEBUG_PRINT("LinkServer::EnterWorld_1: Active Close Session(%d)(roleid=%d)\n",sid,roleid);
			lsm->Close(sid);
			lsm->ActiveCloseSession(sid);
			return;
		}
		if (roledata->sid!=sid || roledata->roleid!=roleid)
		{ 
			DEBUG_PRINT("LinkServer::EnterWorld_2: Active Close Session(%d)(roleid=%d)\n",sid,roleid);
			lsm->Close(sid); 
			lsm->ActiveCloseSession(sid);
			return;
		}
		roledata->status = _STATUS_ONGAME;
		}
		this->localsid=sid;
		this->provider_link_id=GProviderServer::GetProviderServerID();
		if ( GDeliveryClient::GetInstance()->SendProtocol(this) )
		{
			lsm->ChangeState(sid,&state_GDataExchgServer);
			DEBUG_PRINT("\t*************glinkd::Change to GDataExchgServer State ****************\n");
			//add session to alivekeeper map
			lsm->SetAliveTime(sid,_CLIENT_TTL);
		}
		else
			GLinkServer::GetInstance()->SessionError(sid,ERR_COMMUNICATION,"Server Network Error.");
	}
};

};

#endif
