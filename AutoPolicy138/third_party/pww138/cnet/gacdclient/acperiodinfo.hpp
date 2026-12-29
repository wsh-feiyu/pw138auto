
#ifndef __GNET_ACPERIODINFO_HPP
#define __GNET_ACPERIODINFO_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

namespace GNET
{

class ACPeriodInfo : public GNET::Protocol
{
	#include "acperiodinfo"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		printf("period infomations, valid = %d, area %d\n"
            , is_valid, ((GAntiCheaterClient*)manager)->GetZoneID());
		if( roleid != -1 ) printf("roleid = %d\n", roleid);
		printf("==process times:\n");
		for(std::vector<std::vector<size_t> >::const_iterator it = process_times.begin();
			it != process_times.end(); ++it)
			printf("\tall secs: %d, kernel secs: %d, user secs: %d\n", (*it)[0], (*it)[1], (*it)[2]);
		printf("==threads times:\n");
		for(std::vector<std::vector<size_t> >::const_iterator it = threads_times.begin();
			it != threads_times.end(); ++it)
		{
			const std::vector<size_t> &tt = (*it);
			size_t n = tt.size()/4;
			printf("--threads count: %d\n", n);
			for(size_t i=0; i<n; ++i)
			{
				printf("\tthread id: %d, all secs: %d, kernel secs: %d, user secs: %d\n",
					tt[i*4], tt[i*4+1], tt[i*4+2], tt[i*4+3]);
			}
		}
		printf("==mouse infos:\n");
		for(std::vector<std::pair<float,std::vector<size_t> > >::const_iterator it = mouse.begin();
			it != mouse.end(); ++it)
		{
			const std::vector<size_t> &mv = (*it).second;
			if( 21 != mv.size() ) continue;
			printf("--lbutton freq: %d, rbutton freq: %d, mousemove freq: %d, mousemove velo: %f\n"
				, mv[0], mv[1], mv[2], (*it).first);
			for(size_t i=0; i<9;++i)
			{
				printf("\t region %d, counts: %d, times: %d\n", i, mv[3+i], mv[12+i]);
			}
		}
	}
};

};

#endif
