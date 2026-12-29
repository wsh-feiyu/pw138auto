
#ifndef __GNET_ROLESTATUSANNOUNCE_HPP
#define __GNET_ROLESTATUSANNOUNCE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "deliverrolestatus.hpp"
#include "deliveryserver.hpp"
namespace GNET
{

class RoleStatusAnnounce : public GNET::Protocol
{
	#include "rolestatusannounce"
	void AnnouceToFriend(DeliveryServer* manager,UserInfo& ui)
	{
		DeliveryServer::UserSessionMap::iterator it;
		if (!ui.asfriend_role.empty())
		{
			for (AsFriendRole::const_iterator itaf=ui.asfriend_role.begin();itaf!=ui.asfriend_role.end();itaf++)
			{
				if (!((*itaf).my_roleid==roleid_t(zoneid,roleid))) continue;
				if ((it=manager->usmap.find(ROLEID2USERID((*itaf).frd_roleid.roleid)))!=manager->usmap.end() && (*it).second.status != _STATUS_READYLOGIN)
					manager->Send((*it).second.sid,DeliverRoleStatus((*itaf).frd_roleid.roleid,(*itaf).frd_roleid.zoneid,roleid,zoneid,status,(*it).second.localsid));
			}	
		}
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		if (status == _STATUS_OFFLINE) status = _STATUS_HIDDEN;  //role status's can not be offline
		DeliveryServer* dsm=(DeliveryServer*) manager;
		Thread::RWLock::WRScoped l(dsm->locker_usmap);
		DeliveryServer::UserSessionMap::iterator it=dsm->usmap.find(ROLEID2USERID(roleid));
		DEBUG_PRINT("delivery::receive rolestatusanouce from link roleid=%d zoneid=%d localsid=%d status=%d\n",roleid,zoneid,localsid,status);	
		if (it!=dsm->usmap.end() && (*it).second.sid==sid && (*it).second.localsid==localsid)
		{
			if ((*it).second.rolestatus.find(roleid_t(zoneid,roleid))!=(*it).second.rolestatus.end())
			{
				(*it).second.rolestatus[roleid_t(zoneid,roleid)].status=status;
				AnnouceToFriend(dsm,(*it).second);
				//echo back to source user
				manager->Send(sid,DeliverRoleStatus(roleid,zoneid,roleid,zoneid,status,localsid));
			}
		}	
	}
};

};

#endif
