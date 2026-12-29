
#ifndef __GNET_HOMEPRODUCTINFONOTICE_HPP
#define __GNET_HOMEPRODUCTINFONOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "groleinventory"
#include "ghomeproduct"

#include "glinkserver.hpp"

namespace GNET
{

class HomeProductInfoNotice : public GNET::Protocol
{
	#include "homeproductinfonotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GLinkServer::GetInstance()->Send(localsid,this);
	}
};

};

#endif
