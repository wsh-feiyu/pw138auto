
#ifndef __GNET_FACTIONCREATE_HPP
#define __GNET_FACTIONCREATE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "glinkserver.hpp"
#include "gfactionclient.hpp"
namespace GNET
{

class FactionCreate : public GNET::Protocol
{
	#include "factioncreate"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		DEBUG_PRINT("<<<glinkd receive factioncreate>>>\n");
		if (!GLinkServer::ValidRole(sid,roleid))
		{
			GLinkServer::GetInstance()->SessionError(sid,ERR_INVALID_ACCOUNT,"Error userid or roleid.");
			return;
		}	
		DEBUG_PRINT("收到创建帮派－%.*s的协议\n",faction_name.size(),(char*)faction_name.begin());
		this->localsid=sid;
		GFactionClient::GetInstance()->SendProtocol(this);		
	}
};

};

#endif
