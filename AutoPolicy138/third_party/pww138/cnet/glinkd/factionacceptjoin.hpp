
#ifndef __GNET_FACTIONACCEPTJOIN_HPP
#define __GNET_FACTIONACCEPTJOIN_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "gfactionclient.hpp"
#include "factionacceptjoin_re.hpp"
namespace GNET
{

class FactionAcceptJoin : public GNET::Protocol
{
	#include "factionacceptjoin"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		if (!GLinkServer::ValidRole(sid,roleid))
		{
			GLinkServer::GetInstance()->SessionError(sid,ERR_INVALID_ACCOUNT,"Error userid or roleid.");
			return;
		}
		this->localsid=sid;
		if (!GFactionClient::GetInstance()->SendProtocol(this))
			GLinkServer::GetInstance()->Send(sid,FactionAcceptJoin_Re(ERR_FC_NETWORKERR,roleid,sid,invited_roleid,roleid));
	}
};

};

#endif
