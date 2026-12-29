
#ifndef __GNET_ACFORBIDPROCESS_HPP
#define __GNET_ACFORBIDPROCESS_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

namespace GNET
{

class ACForbidProcess : public GNET::Protocol
{
	#include "acforbidprocess"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		printf("forbid process, area %d\n"
            , ((GAntiCheaterClient*)manager)->GetZoneID());
        for(std::map<int, std::string>::iterator it = forbid_process.begin();
            it != forbid_process.end(); ++it)
        {
			printf("forbid id %d, process name %s\n", (*it).first, (*it).second.c_str());
		}
	}
};

};

#endif
