
#ifndef __GNET_HOMETREASUREINFONOTICE_HPP
#define __GNET_HOMETREASUREINFONOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "groleinventory"
#include "ghomeproduct"
#include "ghometreasure"

#include "glinkserver.hpp"

namespace GNET
{

class HomeTreasureInfoNotice : public GNET::Protocol
{
	#include "hometreasureinfonotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		bool sent = GLinkServer::GetInstance()->Send(localsid,this);
		printf("Home treasure reply: tid=%d, count=%u, queued=%d\n",
			infos.size() ? infos[0].tid : 0, (unsigned)infos.size(), sent);
	}
};

};

#endif
