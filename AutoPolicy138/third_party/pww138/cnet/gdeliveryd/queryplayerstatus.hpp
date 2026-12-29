
#ifndef __GNET_QUERYPLAYERSTATUS_HPP
#define __GNET_QUERYPLAYERSTATUS_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gproviderserver.hpp"
#include "playerstatusannounce.hpp"
#include "gdeliveryserver.hpp"
#include "mapuser.h"
namespace GNET
{

class QueryPlayerStatus : public GNET::Protocol
{
	#include "queryplayerstatus"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());

		PlayerStatusAnnounce psa_on;
		PlayerStatusAnnounce psa_off;
		int roleid;
		for (size_t i=0;i<rolelist.size();i++)
		{
			roleid=rolelist[i];
			UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(roleid));
			psa_on.status=_STATUS_ONGAME;
			psa_off.status=_STATUS_OFFLINE;
			if (NULL!=pinfo)
			{
				if( pinfo->status==_STATUS_ONGAME)
					psa_on.playerstatus_list.add(OnlinePlayerStatus(pinfo->roleid,pinfo->gs_id));
				else
					psa_off.playerstatus_list.add(OnlinePlayerStatus(pinfo->roleid,pinfo->gs_id));
			}
		}
		if (psa_on.playerstatus_list.size()>0)
			manager->Send(sid,psa_on);
		if (psa_off.playerstatus_list.size()>0)
			manager->Send(sid,psa_off);
	}
};

};

#endif
