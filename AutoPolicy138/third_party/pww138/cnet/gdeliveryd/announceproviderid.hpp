
#ifndef __GNET_ANNOUNCEPROVIDERID_HPP
#define __GNET_ANNOUNCEPROVIDERID_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "gproviderserver.hpp"
#include "log.h"

#include <gdeliveryserver.hpp>
#include <playerstatusannounce.hpp>
#include "mapforbid.h"
#include "mapuser.h"
#include "homemanager.h"
namespace GNET
{

class AnnounceProviderID : public GNET::Protocol
{
	#include "announceproviderid"

	class QueryUser : public UserContainer::IQueryUser
	{   
	public:
		PlayerStatusAnnounce psa;
		bool Update( int userid, UserInfo & info )
		{
			psa.status=_STATUS_ONGAME;
			if (info.status==_STATUS_ONGAME)
			{
				psa.playerstatus_list.add(OnlinePlayerStatus(info.roleid,info.gs_id,info.link_id,info.localsid));
			}
			return true;
		}
	};

	void AnnouncePlayerStatus(Manager *manager, Manager::Session::ID sid)
	{
		/* Send players status to gameserver */
		QueryUser	q;
		UserContainer::GetInstance().WalkUser( q );
		if (q.psa.playerstatus_list.size() > 0)
			GProviderServer::GetInstance()->Send(sid,q.psa);
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		//DEBUG_PRINT("gdeliveryserver::receive announce_provider_id\n");
		{
			GProviderServer* psm=GProviderServer::GetInstance();
			Thread::RWLock::WRScoped l(psm->locker_gameservermap);
			if (psm->gameservermap.find(id)!=psm->gameservermap.end())
			{
				Log::log(LOG_ERR,"Identical game server id(%d) exist. Check gameserver's \".conf\" file.",id);
				manager->Close(sid);
				return;
			}
			DEBUG_PRINT("gdeliveryserver::gameserver %d's region is (%9.3f, %9.3f,%9.3f,%9.3f), worldtag is %d\n",id,left,right,top,bottom,worldtag);
			psm->gameservermap[id]=GProviderServer::gameserver_t(sid,GProviderServer::region_t(id,left,right,top,bottom),worldtag);
			HomeManager::GetInstance()->HandleWorldTag(id, worldtag, sid, manager);
		
			this->id=psm->GetProviderServerID();
			psm->Send(sid,this);
			if (worldtag == 1)
			{
				bool allowed = ForbidLogin::GetInstance().SetMainWorldReady(true);
				Log::log(LOG_INFO, "MAIN_WORLD_READY login_allowed=%d", allowed ? 1 : 0);
			}
		}
		
		/* send player's status to gameserver */
		AnnouncePlayerStatus(manager,sid);
	}
};

};

#endif
