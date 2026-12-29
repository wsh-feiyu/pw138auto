
#ifndef __GNET_HOMETERRAININFONOTICE_HPP
#define __GNET_HOMETERRAININFONOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghometerrain"
#include "homemanager.h"

namespace GNET
{

class HomeTerrainInfoNotice : public GNET::Protocol
{
	#include "hometerraininfonotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		for(std::vector<GHomeTerrain>::const_iterator it = infos.begin(), ie = infos.end(); it != ie; ++it)
		{
			const GHomeTerrain &info = *it;
			HomeSetTerrainInfo(info.tid, info.hid, info.timestamp, clientdata, info.data);
		}	
	}
};

};

#endif
