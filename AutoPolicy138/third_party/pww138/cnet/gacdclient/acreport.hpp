
#ifndef __GNET_ACREPORT_HPP
#define __GNET_ACREPORT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "spyinfocollector.h"

namespace GNET
{

class ACReport : public GNET::Protocol
{
	#include "acreport"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		SpyInfoCollector::GetInstance()->Collect(roleid, report);
	}
};

};

#endif
