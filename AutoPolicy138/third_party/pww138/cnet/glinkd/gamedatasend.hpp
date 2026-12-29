
#ifndef __GNET_GAMEDATASEND_HPP
#define __GNET_GAMEDATASEND_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "glinkserver.hpp"
#include "gproviderserver.hpp"
#include "c2sgamedatasend.hpp"
namespace GNET
{
class GamedataSend : public GNET::Protocol
{
	#include "gamedatasend"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		//DEBUG_PRINT("linkd::receive gamedata send from client: %.*s\n",data.size(),(char*)data.begin());
		GLinkServer* lsm=GLinkServer::GetInstance();
		lsm->SetAliveTime(sid,_CLIENT_TTL);

		SessionInfo *pInfo = lsm->GetSessionInfo(sid);
		if (!pInfo) return;

		pInfo->protostat.gamedatasend++;

		if (lsm->IsInSwitch(sid, pInfo->roleid))
		{
			lsm->AccumProto4Switch(sid, C2SGamedataSend(pInfo->roleid,sid,data));
		}
		else	
		{
			GProviderServer::GetInstance()->DispatchProtocol(pInfo->gsid,C2SGamedataSend(pInfo->roleid,sid,data));
		}
	}
};

};

#endif
