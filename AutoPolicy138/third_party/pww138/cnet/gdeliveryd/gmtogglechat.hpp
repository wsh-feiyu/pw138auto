
#ifndef __GNET_GMTOGGLECHAT_HPP
#define __GNET_GMTOGGLECHAT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gdeliveryserver.hpp"
#include "gmtogglechat_re.hpp"
#include "mapuser.h"
namespace GNET
{

class GMToggleChat : public GNET::Protocol
{
	#include "gmtogglechat"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		Thread::RWLock::WRScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(gmroleid));
		if ( NULL == pinfo )
			return;
		{
			if (enable)
				pinfo->ext_status |= _EXT_STATUS_CHAT;
			else		
				pinfo->ext_status &= ~_EXT_STATUS_CHAT;
			dsm->Send(sid,GMToggleChat_Re(ERR_SUCCESS,gmroleid,localsid,enable));
		}
	}
};

};

#endif
