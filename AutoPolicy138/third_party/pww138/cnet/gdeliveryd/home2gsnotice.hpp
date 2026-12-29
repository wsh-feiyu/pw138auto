
#ifndef __GNET_HOME2GSNOTICE_HPP
#define __GNET_HOME2GSNOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

namespace GNET
{

class Home2GSNotice : public GNET::Protocol
{
	#include "home2gsnotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
