
#ifndef __GNET_ACQPATTERNS_HPP
#define __GNET_ACQPATTERNS_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "acstackpattern"
#include "queryproxy.hpp"

namespace GNET
{

class ACQPatterns : public GNET::Protocol
{
	#include "acqpatterns"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		printf("user patterns, area %d, roleid %d\n"
            , ((GAntiCheaterClient*)manager)->GetZoneID(), acq.roleid);
        /*
        for(ACLogInfoVector::iterator it = logs.begin();
            it != logs.end(); ++it)
        {
            printf( (*it).is_login == 1 ? "==>login  " : "<==logout ");
            printf( "at %s \n", ctime(reinterpret_cast<time_t*>(&((*it).log_time))));
        }
        */
        CHECK_QUERY;
	}
};

};

#endif
