
#ifndef __GNET_STATUSANNOUNCE_HPP
#define __GNET_STATUSANNOUNCE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "deliverstatus.hpp"
namespace GNET
{

class StatusAnnounce : public GNET::Protocol
{
	#include "statusannounce"
	void AnnouceToFriend(DeliveryServer* manager,UserInfo& ui)
	{
		DeliveryServer::UserSessionMap::iterator it;
		if (!ui.asfriend_user.empty())
		{
			for (AsFriendUser::iterator itaf=ui.asfriend_user.begin();itaf!=ui.asfriend_user.end();itaf++)
			{
				if ((it=manager->usmap.find((*itaf)))!=manager->usmap.end() && (*it).second.status != _STATUS_READYLOGIN)
					manager->Send((*it).second.sid,DeliverStatus((*it).second.userid,userid,status,(*it).second.localsid));
			}	
		}
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		DeliveryServer* dsm=(DeliveryServer*) manager;
		Thread::RWLock::WRScoped l(dsm->locker_usmap);
		DeliveryServer::UserSessionMap::iterator it=dsm->usmap.find(userid);
		DEBUG_PRINT("delivery::receive statusanouce from link userid=%d localsid=%d status=%d\n",userid,localsid,status);	
		if (it!=dsm->usmap.end() && (*it).second.sid==sid && (*it).second.localsid==localsid)
		{
			int oldstatus=(*it).second.status;
			(*it).second.status=status;
			//set all role to this status
			RoleStatusMap::iterator itr=(*it).second.rolestatus.begin();
			for (;itr!=(*it).second.rolestatus.end();(*itr).second.status=status, itr++);
			//announce to friends
			AnnouceToFriend(dsm,(*it).second);
				
			if (status == _STATUS_OFFLINE)
			{
				//put to cache,before erase it
				if (oldstatus != _STATUS_READYLOGIN || (*it).second.blFromCache)
				{
					dsm->uicache.put(std::make_pair(userid,(*it).second));
				}
				dsm->usmap.erase(userid);
				GNET::Statistic::GetInstance(std::string("OfflineUser"))->update(1);
				DEBUG_PRINT("statusannounce:: online user is %d\n",dsm->usmap.size());
			}
			else  //echo back to source user
			{
				manager->Send(sid,DeliverStatus(userid,userid,status,localsid));
			}
		}
	}
};

};

#endif
