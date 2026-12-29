
#ifndef __GNET_TRICKBATTLEDESTROYINSTANCE_HPP
#define __GNET_TRICKBATTLEDESTROYINSTANCE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class TrickBattleDestroyInstance : public GNET::Protocol
{
	#include "trickbattledestroyinstance"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
