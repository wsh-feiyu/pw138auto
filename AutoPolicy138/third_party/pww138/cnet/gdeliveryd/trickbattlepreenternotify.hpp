
#ifndef __GNET_TRICKBATTLEPREENTERNOTIFY_HPP
#define __GNET_TRICKBATTLEPREENTERNOTIFY_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class TrickBattlePreEnterNotify : public GNET::Protocol
{
	#include "trickbattlepreenternotify"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
