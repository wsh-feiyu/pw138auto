
#ifndef __GNET_HOMEWORLDINFONOTICE_HPP
#define __GNET_HOMEWORLDINFONOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomeworldbriefinfo"

namespace GNET
{

class HomeWorldInfoNotice : public GNET::Protocol
{
	#include "homeworldinfonotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
