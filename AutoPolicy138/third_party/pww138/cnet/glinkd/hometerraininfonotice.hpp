
#ifndef __GNET_HOMETERRAININFONOTICE_HPP
#define __GNET_HOMETERRAININFONOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghometerrain"
#include "glinkserver.hpp"

namespace GNET
{

class HomeTerrainInfoNotice : public GNET::Protocol
{
	#include "hometerraininfonotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GLinkServer::GetInstance()->Send(localsid,this);
	}
};

};

#endif
