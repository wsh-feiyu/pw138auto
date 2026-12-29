
#ifndef __GNET_HOMEWORLDINFONOTICE_HPP
#define __GNET_HOMEWORLDINFONOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomeworldbriefinfo"
#include "homemanager.h"

namespace GNET
{

class HomeWorldInfoNotice : public GNET::Protocol
{
	#include "homeworldinfonotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		HomeSetWorldInfo(info.id, info.rows, info.cols);
	}
};

};

#endif
