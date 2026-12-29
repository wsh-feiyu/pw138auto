
#ifndef __GNET_ENTERWORLD_HPP
#define __GNET_ENTERWORLD_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gdeliveryserver.hpp"
#include "gproviderserver.hpp"

#include "gamedbclient.hpp"
#include "rolelogin.hpp"

#include "gproviderserver.hpp"
#include "playerstatusannounce.hpp"
#include "acstatusannounce2.hpp"
#include "gfactionclient.hpp"
#include "ganticheatclient.hpp"
#include "mapuser.h"
#include "addictioncontrol.hpp"
#include "friendextinfomanager.h"

namespace GNET
{

class EnterWorld : public GNET::Protocol
{
	#include "enterworld"
	void AnnouncePlayerOnline(UserInfo& ui, int realuid)
	{
		PlayerStatusAnnounce psa;
		psa.status=_STATUS_ONGAME;
		psa.playerstatus_list.add(OnlinePlayerStatus(ui.roleid,ui.gs_id,ui.link_id,ui.localsid));
		GProviderServer::GetInstance()->BroadcastProtocol(psa);
		GFactionClient::GetInstance()->SendProtocol(psa);
		
		ACStatusAnnounce2 acsa2;
		acsa2.status=_STATUS_ONGAME;
		acsa2.info_list.push_back( ACOnlineStatus2(ui.roleid,realuid, ui.ip) );
		GAntiCheatClient::GetInstance()->SendProtocol(acsa2);
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		Thread::RWLock::WRScoped l(UserContainer::GetInstance().GetLocker());
		PlayerInfo * pinfo = UserContainer::GetInstance().FindRole(roleid);
		if (NULL==pinfo) return;
		UserInfo *user = pinfo->user;
		if (pinfo->roleid!=roleid || pinfo->linksid!=sid || pinfo->localsid!=localsid || user->status!=_STATUS_READYGAME)
			return;
		user->status=_STATUS_ONGAME;
		pinfo->ingame = true;
		
		GProviderServer::GetInstance()->DispatchProtocol(user->gs_id,this);
		//send rolelogin to gamedb
		int now = Timer::GetTime();
		FriendextinfoManager::GetInstance()->UpdateRoleLoginTime(pinfo,now);
		GameDBClient::GetInstance()->SendProtocol(RoleLogin(pinfo->roleid));
		//Announce Player Online
		AnnouncePlayerOnline(*user, user->userid);
		if(user->actime>0 && user->acstate)
		{
			for(std::vector<GPair>::iterator it=user->acstate->data.begin(),ie=user->acstate->data.end();it!=ie;++it)
			{
				if(it->key==1)
					it->value += Timer::GetTime() - user->actime;
			}
			user->acstate->userid = pinfo->roleid;
			GProviderServer::GetInstance()->DispatchProtocol(user->gs_id,user->acstate);
			user->actime = Timer::GetTime();
		}
	}
};

};

#endif
