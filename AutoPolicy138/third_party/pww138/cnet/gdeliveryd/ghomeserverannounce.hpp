
#ifndef __GNET_GHOMESERVERANNOUNCE_HPP
#define __GNET_GHOMESERVERANNOUNCE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "homemanager.h"

namespace GNET
{

class GHomeServerAnnounce : public GNET::Protocol
{
	#include "ghomeserverannounce"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		//DEBUG_PRINT("gdelivery: gshomeclient announce id %d, gsid %d, status %d\n", homeworldid, gsid, status);
		//HomeManager::GetInstance()->HomeClientAnnounce(homeworldid, manager, sid, gsid, status == 0 );
	}
};

};

#endif
