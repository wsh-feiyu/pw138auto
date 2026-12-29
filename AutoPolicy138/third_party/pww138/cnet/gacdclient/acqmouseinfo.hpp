
#ifndef __GNET_ACQMOUSEINFO_HPP
#define __GNET_ACQMOUSEINFO_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "acmouseinfo"
#include "queryproxy.hpp"

namespace GNET
{

class ACQMouseInfo : public GNET::Protocol
{
	#include "acqmouseinfo"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		printf("user mouse info, area %d, user %d\n" 
                , ((GAntiCheaterClient*)manager)->GetZoneID(), acq.roleid );
		/*
		printf("size %d\n", mouse_info.size());
		if( mouse_info.size() > 0 )
		{
			ACMouseInfo &info = *(mouse_info.begin());
			printf("%d,%d,%d,%f\n", info.lbuttonfreq, info.rbuttonfreq, info.mousemovefreq, 
				info.mousemovevelo);
			for(IntDataVector::iterator it = info.g_counts.begin(), ie = info.g_counts.end();
					it != ie; ++it)
				printf("[%d] ", (*it).int_value);
			for(IntDataVector::iterator it = info.g_times.begin(), ie = info.g_times.end();
					it != ie; ++it)
				printf("[%d] ", (*it).int_value);
			printf("\n");
		}
		*/	
		CHECK_QUERY;
	}
};

};

#endif
