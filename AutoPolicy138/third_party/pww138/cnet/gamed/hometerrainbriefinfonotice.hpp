
#ifndef __GNET_HOMETERRAINBRIEFINFONOTICE_HPP
#define __GNET_HOMETERRAINBRIEFINFONOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghometerrainbrief"
#include "homemanager.h"

namespace GNET
{

class HomeTerrainBriefInfoNotice : public GNET::Protocol
{
	#include "hometerrainbriefinfonotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		for(std::vector<GHomeTerrainBrief>::const_iterator it = infos.begin(), ie = infos.end(); it != ie; ++it)
        {
            const GHomeTerrainBrief &info = *it;
            HomeSetTerrainInfo(info.tid, info.hid, info.timestamp, clientdata);
        }
	}
};

};

#endif
