
#ifndef __GNET_PLAYEROFFLINE_RE_HPP
#define __GNET_PLAYEROFFLINE_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gdeliveryserver.hpp"

#include "asynchandler.h"
#include "mapforbid.h"
#include "mapuser.h"
namespace GNET
{

class PlayerOffline_Re : public GNET::Protocol
{
	#include "playeroffline_re"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		DEBUG_PRINT("gdelivery::playeroffline_re roleid=%d,result=%d\n",roleid,result);
		if (result==ERR_SUCCESS)
		{
			announce_user_offline(roleid);
			ForbiddenUsers::GetInstance().Pop(UserContainer::Roleid2Userid(roleid));
		}
		//let waiting user login
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		Thread::RWLock::WRScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(roleid));
		if (NULL != pinfo && pinfo->status==_STATUS_READYLOGIN)
		{
			if (result==ERR_SUCCESS)
			{
				DEBUG_PRINT("gdelivery:PlayerOffline_Re: SendOnlineAnnounce userid=%d,localsid=%d\n",
						UserContainer::Roleid2Userid(roleid),pinfo->localsid);
				RemainTime::play_time_t playtime=RemainTime::GetInstance().GetPlayTime(UserContainer::Roleid2Userid(roleid));
				dsm->Send(
						pinfo->sid,
						OnlineAnnounce(
							UserContainer::Roleid2Userid(roleid),pinfo->localsid,playtime.remain_time,dsm->zoneid,
							playtime.free_time_left,playtime.free_time_end,pinfo->creatime)
					);
				pinfo->status=_STATUS_ONLINE;
			}
			else
			{
				dsm->Send(pinfo->sid,KickoutUser(UserContainer::Roleid2Userid(roleid),pinfo->localsid,ERR_LOGINFAIL));
			}
		}

	}
};

};

#endif
