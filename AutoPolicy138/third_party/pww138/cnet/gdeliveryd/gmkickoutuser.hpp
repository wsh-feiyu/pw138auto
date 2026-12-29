
#ifndef __GNET_GMKICKOUTUSER_HPP
#define __GNET_GMKICKOUTUSER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gdeliveryserver.hpp"
#include "gmkickoutuser_re.hpp"
#include "kickoutuser.hpp"
#include "gauthclient.hpp"
#include "forbid.hxx"
#include "mapforbid.h"
namespace GNET
{

class GMKickoutUser : public GNET::Protocol
{
	#include "gmkickoutuser"
	bool IsCheatReason(unsigned int& code)
	{
		if ( reason.size()>=4 )
		{
			code=*(unsigned int*)(reason.begin());
			if ( code==0 || code==0x01000000 )
			{
				reason.erase( reason.begin(),(char*)reason.begin()+4 );
				return true;
			}
		}
		return false;
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		kickuserid=UserContainer::Roleid2Userid(kickuserid);
		unsigned int code=0;
		if ( IsCheatReason(code)  ) //beware Auth may send KickoutUser again. but that Kickout will not find the user.
		{
			{
				Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
				UserInfo * pinfo = UserContainer::GetInstance().FindUser(kickuserid);
				if (NULL!=pinfo)
				{
					KickoutUser ku( kickuserid,0 );
					ku.localsid=pinfo->localsid;
					ku.cause= (code==0) ? ERR_ACKICKOUT:0/*0 means disconnect user directly*/;
					ku.Process(NULL,0);	
				}
			}
			STAT_MIN5("ACKickoutUser", 1);
		}
		LOG_TRACE("GMKickoutUser: GM=%d,userid=%d,forbid_time=%d,reason_size=%d,code=%x", gmroleid,
            kickuserid, forbid_time, reason.size(), code);
		//add user to forbidlogin map
		if ( forbid_time>1 )
		{
			GRoleForbid forbid(Forbid::FBD_FORBID_LOGIN,forbid_time,time(NULL),reason); 
			ForbidLogin::GetInstance().SetForbidLogin( kickuserid, forbid );
		}
		// send to Auth,let AU send kickoutuser command
		if ( forbid_time >= 0 )
		{
			//AU要求GMKickoutUser协议gmroleid字段填写userid
			int _gm_roleid = gmroleid;
			gmroleid = UserContainer::Roleid2Userid(gmroleid);
			if ( GAuthClient::GetInstance()->SendProtocol(this) )
				manager->Send(sid,GMKickoutUser_Re(ERR_SUCCESS,_gm_roleid,localsid,kickuserid));
			else		
				manager->Send(sid,GMKickoutUser_Re(ERR_COMMUNICATION,_gm_roleid,localsid,kickuserid));
		}
	}
};

};

#endif
