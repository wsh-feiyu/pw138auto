
#ifndef __GNET_ANNOUNCEZONEID_HPP
#define __GNET_ANNOUNCEZONEID_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "deliveryserver.hpp"
#include "log.h"
namespace GNET
{

class AnnounceZoneid : public GNET::Protocol
{
	#include "announcezoneid"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		DeliveryServer* dsm=DeliveryServer::GetInstance();
		Thread::Mutex::Scoped l(dsm->locker_zonearray);
		for (size_t i=0;i<dsm->zonearray.size();i++)
		{
			if (dsm->zonearray[i].first == zoneid)
			{
				Log::log(LOG_ERR,"QQ_Delivery:: identical zoneid exist. Examine the configure file of game delivery.");
				manager->Close(sid);
				return;
			}
		}
		DEBUG_PRINT("delivery:: receive zoneid announce from gamedelivery,zoneid=%d, sid=%d\n",zoneid,sid);
		dsm->zonearray.push_back(std::make_pair(zoneid,sid));
		
	}
};

};

#endif
