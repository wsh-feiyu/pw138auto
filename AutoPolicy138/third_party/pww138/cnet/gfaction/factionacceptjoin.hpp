#ifndef __GNET_FACTIONACCEPTJOIN_HPP
#define __GNET_FACTIONACCEPTJOIN_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "gfactionserver.hpp"
#include "factionacceptjoin_re.hpp"
#include "gfs_io.h"
#include "factiondb.h"
namespace GNET
{

class FactionAcceptJoin : public GNET::Protocol
{
	#include "factionacceptjoin"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		GFactionServer* gfs=GFactionServer::GetInstance();
		GFactionServer::Player inviter,invitee;
		if (!gfs->GetPlayer(roleid,inviter))
		{
			manager->Send(sid,FactionAcceptJoin_Re(ERR_FC_OUTOFSERVICE,roleid,localsid,invited_roleid,roleid));
			return;
		}
		Privilege* privilege=Privilege::GetStub((Roles)inviter.froleid);
		int err=ERR_SUCCESS;
		if (!inviter.faction_id || !privilege || !privilege->PrivilegeCheck(_O_FACTION_ACCEPTJOIN))
			err=ERR_FC_NO_PRIVILEGE;
		else if (!gfs->GetPlayer(invited_roleid,invitee))
			err=ERR_FC_OFFLINE;
		else if (invitee.faction_id || invitee.froleid!=_R_UNMEMBER)
			err=ERR_FC_ACCEPT_REACCEPT;
		else
		{
			FactionBriefInfo info(inviter.faction_id);
			Octets faction_name;
			if (Factiondb::GetInstance()->FindFactionInCache(info))
				faction_name=info.name;
			if (!gfs_send_factioninvitejoin(roleid,invited_roleid,inviter.faction_id,faction_name,inviter.name))
				err=ERR_FC_NETWORKERR;
		}
		if (err!=ERR_SUCCESS)
			gfs_send_factionacceptjoin_re(roleid,err,invited_roleid,roleid);
	}
};

};

#endif
