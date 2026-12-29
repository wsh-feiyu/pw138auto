
#ifndef __GNET_GHOMESTORAGEENDSYNC_HPP
#define __GNET_GHOMESTORAGEENDSYNC_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomestoragesyncdata"

namespace GNET
{

class GHomeStorageEndSync : public GNET::Protocol
{
	#include "ghomestorageendsync"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
