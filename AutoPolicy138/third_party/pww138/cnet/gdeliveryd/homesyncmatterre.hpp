
#ifndef __GNET_HOMESYNCMATTERRE_HPP
#define __GNET_HOMESYNCMATTERRE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomematter"
#include "homemanager.h"

namespace GNET
{

class HomeSyncMatterRe : public GNET::Protocol
{
	#include "homesyncmatterre"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		HomeManager::GetInstance()->HomeSyncMatterData(total, pos, count, matters, manager, sid);
	}
};

};

#endif
