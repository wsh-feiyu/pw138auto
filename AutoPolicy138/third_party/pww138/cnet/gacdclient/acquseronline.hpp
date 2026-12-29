
#ifndef __GNET_ACQUSERONLINE_HPP
#define __GNET_ACQUSERONLINE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "ganticheaterclient.hpp"
#include "queryproxy.hpp"
#include "intdata"
#include "zonestatusmanager.hpp"

namespace GNET
{

class ACQUserOnline : public GNET::Protocol
{
	#include "acquseronline"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		if( acq.xid != 0 )
		{
			printf("\t[%d]user online, zone %d\n", users.size()
    	        , ((GAntiCheaterClient*)manager)->GetZoneID());
			/*
	        for(IntDataVector::iterator it = users.begin();
    	        it != users.end(); ++it)
        	{
	            printf( "[%d]\t", (*it).int_value);
    	    }
			printf("\n");
			*/
			CHECK_QUERY;
		}
		else
		{
			if( users.size() == 2 )
			{
				ZoneStatusManager::GetInstance()->SetZoneUserNumber(
					((GAntiCheaterClient*)manager)->GetZoneID(), users[0].int_value, users[1].int_value);
			}
		}
	}
};

};

#endif
