
#ifndef __GNET_SWITCHSERVERSUCCESS_HPP
#define __GNET_SWITCHSERVERSUCCESS_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gdeliveryserver.hpp"
#include "asynchandler.h"

#include <gproviderserver.hpp>
#include <playerstatusannounce.hpp>
#include "mapuser.h"
namespace GNET
{

class SwitchServerSuccess : public GNET::Protocol
{
	#include "switchserversuccess"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		Thread::RWLock::WRScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(roleid));
		if (NULL == pinfo)
		{
			handle_user_offline(roleid,link_id,localsid,manager,sid);
			Log::log(LOG_ERR,"gdelivery::SwitchServerSuccess:: invalid user info(userid or localsid).");
		   	return;
		}
		if (pinfo->roleid != roleid || pinfo->link_id != link_id || pinfo->switch_gs_id != dst_gsid)
		{
			handle_user_diff(roleid,link_id,localsid,manager,sid);
			Log::log(LOG_ERR,"gdelivery::SwitchServerSuccess:: invalid roleinfo(roleid or link_id or dst_gsid) .");
		   	return;
		}
		if (pinfo->switch_gs_id == _GAMESERVER_ID_INVALID)
		{
			Log::log(LOG_ERR,"SwitchServerSuccess:: user(r:%d) is not in switch state.",pinfo->roleid);
		   	return;
		}
		//switch user's gs_id to dst_gsid
		pinfo->gs_id = dst_gsid;
		pinfo->switch_gs_id=_GAMESERVER_ID_INVALID;
		pinfo->role2game[roleid % MAX_ROLE_COUNT]=dst_gsid;
		DEBUG_PRINT("gdelivery::switchserversuccess: switch user(r:%d) to gameserver %d\n",pinfo->roleid,pinfo->gs_id);
		
		/* send playerstatusannounce to gameservers */
		PlayerStatusAnnounce psa=PlayerStatusAnnounce();
		psa.status=_STATUS_ONGAME;
		psa.playerstatus_list.add(OnlinePlayerStatus(pinfo->roleid,pinfo->gs_id,pinfo->link_id,pinfo->localsid));
		GProviderServer::GetInstance()->BroadcastProtocol(psa);
		GFactionClient::GetInstance()->SendProtocol(psa);
	}
};

};

#endif
