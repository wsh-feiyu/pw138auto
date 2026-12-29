
#ifndef __GNET_HOMEINFONOTICE_HPP
#define __GNET_HOMEINFONOTICE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomeitem"
#include "ghomedata"

#include "homemanager.h"

namespace GNET
{

class HomeInfoNotice : public GNET::Protocol
{
	#include "homeinfonotice"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		for(std::vector<GHomeData>::const_iterator it = infos.begin(), ie = infos.end(); it != ie; ++it)
        {
            const GHomeData &info = *it;
            HomeSetInfo(info.hid, info.owner);
        }
	}
};

};

#endif
