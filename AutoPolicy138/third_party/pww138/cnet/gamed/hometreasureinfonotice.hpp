
#ifndef __GNET_HOMETREASUREINFONOTICE_HPP
#define __GNET_HOMETREASUREINFONOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "groleinventory"
#include "ghomeproduct"
#include "ghometreasure"

namespace GNET
{

class HomeTreasureInfoNotice : public GNET::Protocol
{
	#include "hometreasureinfonotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
