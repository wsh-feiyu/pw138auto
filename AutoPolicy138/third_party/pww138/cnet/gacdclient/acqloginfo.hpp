
#ifndef __GNET_ACQLOGINFO_HPP
#define __GNET_ACQLOGINFO_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "acq"
#include "acloginfo"
#include "ganticheaterclient.hpp"
#include "gaccontrolserver.hpp"
#include "queryproxy.hpp"

namespace GNET
{

class ACQLogInfo : public GNET::Protocol
{
	#include "acqloginfo"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
        printf("user login and logout, zone %d, roleid %d\n"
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
