
#ifndef __GNET_HOMETERRAINDRAFTINFONOTICE_HPP
#define __GNET_HOMETERRAINDRAFTINFONOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghometerraindraft"

namespace GNET
{

class HomeTerrainDraftInfoNotice : public GNET::Protocol
{
	#include "hometerraindraftinfonotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
