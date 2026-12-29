
#ifndef __GNET_ACFORBIDUSER_HPP
#define __GNET_ACFORBIDUSER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class ACForbidUser : public GNET::Protocol
{
	#include "acforbiduser"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		STAT_MIN5("ACKickoutUser", 1);
		LOG_TRACE("ACKickoutUser: userid=%lld, roleid=%lld, forbid_time=%d", userid, roleid, forbid_time);

		if (userid <= 0) {
			int uid = UserContainer::Roleid2Userid(roleid);
			if (!uid) {
				Roleid2Uid::LegacyFetch(manager, sid, this->Clone(), roleid);
				return;
			}
			userid = uid;
		}

		UserInfo *pinfo = UserContainer::GetInstance().FindUser(userid);
		if (pinfo && forbid_time != 1) {
			GDeliveryServer::GetInstance()->Send(pinfo->sid, KickoutUser(userid, pinfo->localsid, (forbid_time != -1) ? ERR_ACKICKOUT : 0));
			UserContainer::GetInstance().UserLogout(pinfo, true);
		}

		if (forbid_time > 1) {
			GRoleForbid forbid(Forbid::FBD_FORBID_LOGIN, forbid_time, time(NULL), reason);
			ForbidLogin::GetInstance().SetForbidLogin(userid, forbid);
		}

		if (forbid_time >= 0) {
			GMKickoutUser gmkou;
			gmkou.gmroleid = 1984;
			gmkou.kickuserid = userid;
			gmkou.forbid_time = forbid_time;
			gmkou.reason.swap(reason);
			if (GAuthClient::GetInstance()->SendProtocol(gmkou))
				manager->Send(sid, GMKickoutUser_Re(ERR_SUCCESS, 1984, 0, userid));
			else		
				manager->Send(sid, GMKickoutUser_Re(ERR_COMMUNICATION, 1984, 0, userid));
		}
	}
};

};

#endif
