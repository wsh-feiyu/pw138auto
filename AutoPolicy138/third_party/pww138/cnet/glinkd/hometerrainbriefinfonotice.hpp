
#ifndef __GNET_HOMETERRAINBRIEFINFONOTICE_HPP
#define __GNET_HOMETERRAINBRIEFINFONOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghometerrainbrief"
#include "glinkserver.hpp"

namespace GNET
{

class HomeTerrainBriefInfoNotice : public GNET::Protocol
{
	#include "hometerrainbriefinfonotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GLinkServer::GetInstance()->Send(localsid,this);
	}
};

};

#endif
