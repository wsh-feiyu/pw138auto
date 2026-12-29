
#ifndef __GNET_PLAYERSTATUSSYNC_HPP
#define __GNET_PLAYERSTATUSSYNC_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gproviderserver.hpp"
#include "playeroffline.hpp"
#include "mapforbid.h"
#include "mapuser.h"
namespace GNET
{

class PlayerStatusSync : public GNET::Protocol
{
	#include "playerstatussync"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		//用户没有处于踢人或者断线状态，则发送相应协议
		int userid  = UserContainer::Roleid2Userid(roleid);
		if(!userid)
		{
			GProviderServer::GetInstance()->DispatchProtocol(gs_id,this);
			return;
		}

		if (ForbiddenUsers::GetInstance().IsExist(userid))
		{
			DEBUG_PRINT("gdelivery::PlayerStatusSync: user is in Forbidden_Set, discard this protocol. roleid=%d,localsid=%d,gsid=%d\n",roleid,localsid,gs_id);
			return;
		}
		PlayerInfo * pinfo = UserContainer::GetInstance().FindRole(roleid);
		if (!pinfo||pinfo->user->link_id!=provider_link_id||pinfo->localsid!=localsid)
		{
			//向相应gameserver发送statusSync
			GProviderServer::GetInstance()->DispatchProtocol(gs_id,this);
			DEBUG_PRINT("gdelivery::PlayerStatusSync: Send to gameserver. roleid=%d,localsid=%d,gsid=%d\n",roleid,localsid,gs_id);
		}
		else
		{
			Log::log(LOG_ERR,"PlayerStatusSync from link,roleid=%d,userid=%d,linksid=%d,localsid=%d,gameid=%d",
					roleid,userid,sid,localsid,gs_id);
			UserContainer::GetInstance().UserLogout(pinfo->user);
		}
	}
};

};

#endif
