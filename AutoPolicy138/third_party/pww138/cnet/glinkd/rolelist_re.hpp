
#ifndef __GNET_ROLELIST_RE_HPP
#define __GNET_ROLELIST_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "groleinventory"
#include "roleinfo"
#include "glinkserver.hpp"
#include "gdeliveryclient.hpp"
#include "statusannounce.hpp"

namespace GNET
{

class RoleList_Re : public GNET::Protocol
{
	#include "rolelist_re"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GLinkServer* lsm=GLinkServer::GetInstance();
		if (!lsm->ValidUser(localsid,userid))
		{
			GDeliveryClient::GetInstance()->SendProtocol(StatusAnnounce(userid,localsid,_STATUS_OFFLINE));
			return;
		}
		//change state
		if (handle==_HANDLE_END)
		{
			lsm->ChangeState(localsid,&state_GSelectRoleServer);
			//DEBUG_PRINT("\t*************glinkd::Change to GSelectRoleServer State(sid=%d) ****************\n",localsid);

			//add session to alivekeeper map
			//Thread::Mutex::Scoped l(lsm->locker_alive);
			//lsm->alivetimemap[localsid]=_CLIENT_TTL;
			lsm->SetAliveTime(localsid, _CLIENT_TTL);
		}
		else
		{
			lsm->ChangeState(localsid,&state_GRoleList);
			//DEBUG_PRINT("\t*************glinkd::Change to GRoleList State(sid=%d) ****************\n",localsid);
		}
		//send to client
		unsigned int tmpsid=localsid;
		localsid=_SID_INVALID;
		lsm->Send(tmpsid,this);
	}
};

};

#endif
