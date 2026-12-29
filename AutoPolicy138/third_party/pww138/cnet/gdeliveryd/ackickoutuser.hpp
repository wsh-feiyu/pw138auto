
#ifndef __GNET_ACKICKOUTUSER_HPP
#define __GNET_ACKICKOUTUSER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class ACKickoutUser : public GNET::Protocol
{
	#include "ackickoutuser"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		STAT_MIN5("ACKickoutUser", 1);
		LOG_TRACE("ACKickoutUser: GM=%d,idtype=%d,userid=%d,forbid_time=%d,reason_size=%d"
				, gmuserid, idtype, userid, forbid_time, reason.size());

		if( idtype == 1 ) // byroleid
		{
			int uid = UserContainer::GetInstance().Roleid2Userid(userid) ;
			if(!uid)
			{
				Roleid2Uid::LegacyFetch(manager, sid, this->Clone(), userid);
				return;
			}
			userid = uid;
		}

		UserInfo * pinfo = UserContainer::GetInstance().FindUser(userid);
		if (NULL!=pinfo)
		{       

			GDeliveryServer::GetInstance()->Send(pinfo->sid,
					KickoutUser(userid, pinfo->localsid, (forbid_time != -1)?ERR_ACKICKOUT:0));
			UserContainer::GetInstance().UserLogout(pinfo,true);
		}       

		//add user to forbidlogin map
		if ( forbid_time>1 )
		{
			GRoleForbid forbid(Forbid::FBD_FORBID_LOGIN,forbid_time,time(NULL),reason);
			ForbidLogin::GetInstance().SetForbidLogin( userid, forbid );
		}       
		// send to Auth,let AU send kickoutuser command
		if ( forbid_time >= 0 )
		{ 
			GMKickoutUser gmkou;
			gmkou.gmroleid = gmuserid;
			gmkou.kickuserid = userid;
			gmkou.forbid_time = forbid_time;
			gmkou.reason.swap(reason);
			if ( GAuthClient::GetInstance()->SendProtocol(gmkou) )
				manager->Send(sid,GMKickoutUser_Re(ERR_SUCCESS,gmuserid,0,userid));
			else
				manager->Send(sid,GMKickoutUser_Re(ERR_COMMUNICATION,gmuserid,0,userid));
		}
	}
};

};

#endif
