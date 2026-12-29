
#ifndef __GNET_KEEPALIVE_HPP
#define __GNET_KEEPALIVE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "glinkserver.hpp"
namespace GNET
{

class KeepAlive : public GNET::Protocol
{
	#include "keepalive"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		if (manager==GLinkServer::GetInstance())
		{
			manager->Send(sid,this);
			GLinkServer* lsm=(GLinkServer*) manager;
			lsm->alivetimemap[sid]=_CLIENT_TTL;

			//GLinkServer::UserIDMap::iterator ituid=lsm->useridmap.find(sid);
			SessionInfo *pInfo = lsm->GetSessionInfo(sid);
			if ( pInfo != NULL )
			{
				pInfo->protostat.keepalive++;
			}
			/*
			{
				Thread::RWLock::RDScoped l(lsm->locker_map);
				int userid=lsm->useridmap[sid];
				if ( userid == 64 )
					DEBUG_PRINT("============= glinkd::Receive keepalive from user 64! =======================\n");
			}
			*/
		}
	}
};

};

#endif
