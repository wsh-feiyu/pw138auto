
#ifndef __GNET_GMKICKOUTROLE_HPP
#define __GNET_GMKICKOUTROLE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gdeliveryserver.hpp"
#include "putroleforbid.hrp"
#include "gmkickoutrole_re.hpp"
#include "kickoutuser.hpp"
#include "forbid.hxx"
#include "mapforbid.h"
#include "mapuser.h"
namespace GNET
{

class GMKickoutRole : public GNET::Protocol
{
	#include "gmkickoutrole"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	//	DEBUG_PRINT("gdliveryd::gmkickoutrole:received. kickrole=%d, timeleft=%d, reason=%.*s\n",kickroleid,forbid_time,reason.size(),(char*)reason.begin());
		GRoleForbid grb(Forbid::FBD_FORBID_LOGIN,forbid_time,time(NULL),reason);
		if ( forbid_time<=0 )
			ForbidRoleLogin::GetInstance().RmvForbidRoleLogin(kickroleid);	
		else
			ForbidRoleLogin::GetInstance().SetForbidRoleLogin( kickroleid, grb );
		Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(kickroleid));
		if (NULL!=pinfo && forbid_time>0)
		{
			//DEBUG_PRINT("gdelivery::gmkickoutrole: send kickout to linksid(%d), roleid(%d), localsid(%d)\n",pinfo->sid,kickroleid,pinfo->localsid);
			manager->Send(pinfo->sid,KickoutUser(UserContainer::Roleid2Userid(kickroleid),pinfo->localsid,ERR_KICKOUT));
		}
		manager->Send(sid,GMKickoutRole_Re(ERR_SUCCESS,gmroleid,localsid,kickroleid));
		//put forbid login to GameDB
		RoleForbidPair arg;
		arg.key=RoleId(kickroleid);
		arg.value.add(grb);
		GameDBClient::GetInstance()->SendProtocol(Rpc::Call(RPC_PUTROLEFORBID,&arg));
	}
};

};

#endif
