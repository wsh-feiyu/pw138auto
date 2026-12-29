
#ifndef __GNET_PLAYERKICKOUT_RE_HPP
#define __GNET_PLAYERKICKOUT_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "onlineannounce.hpp"
#include "gdeliveryserver.hpp"
#include "kickoutuser.hpp"
#include "asynchandler.h"
#include "mapforbid.h"
#include "mapuser.h"
#include "mapremaintime.h"
namespace GNET
{

class PlayerKickout_Re : public GNET::Protocol
{
	#include "playerkickout_re"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		DEBUG_PRINT("gdelivery::playerkickout_re: receive playerkickout_re, roleid=%d,result=%d\n",roleid,result);
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		if (result==ERR_SUCCESS)
		{
			announce_user_offline(roleid);
			ForbiddenUsers::GetInstance().Pop(UserContainer::Roleid2Userid(roleid));
		}
		//let waiting user login
		Thread::RWLock::WRScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(roleid));
		if (NULL != pinfo && pinfo->status==_STATUS_READYLOGIN)
		{
			if (result==ERR_SUCCESS)
			{
				DEBUG_PRINT("gdelivery::PlayerKickout_Re::SendOnlineAnnounce: userid=%d,localsid=%d\n",
						UserContainer::Roleid2Userid(roleid),pinfo->localsid);
				RemainTime::play_time_t playtime=RemainTime::GetInstance().GetPlayTime(UserContainer::Roleid2Userid(roleid));
				dsm->Send(
						pinfo->sid,
						OnlineAnnounce(
							UserContainer::Roleid2Userid(roleid),pinfo->localsid,playtime.remain_time,dsm->zoneid,
							playtime.free_time_left,playtime.free_time_end,pinfo->creatime )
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
