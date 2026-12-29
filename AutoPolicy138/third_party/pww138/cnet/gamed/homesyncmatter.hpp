
#ifndef __GNET_HOMESYNCMATTER_HPP
#define __GNET_HOMESYNCMATTER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "homemanager.h"

namespace GNET
{

class HomeSyncMatter : public GNET::Protocol
{
	#include "homesyncmatter"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		HandleHomeSyncMatter(pos);
	}
};

};

#endif
