
#ifndef __GNET_HOMETERRAINBRIEFINFONOTICE_HPP
#define __GNET_HOMETERRAINBRIEFINFONOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghometerrainbrief"

namespace GNET
{

class HomeTerrainBriefInfoNotice : public GNET::Protocol
{
	#include "hometerrainbriefinfonotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
