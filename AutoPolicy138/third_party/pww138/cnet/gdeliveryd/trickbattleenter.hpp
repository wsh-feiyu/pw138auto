
#ifndef __GNET_TRICKBATTLEENTER_HPP
#define __GNET_TRICKBATTLEENTER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class TrickBattleEnter : public GNET::Protocol
{
	#include "trickbattleenter"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
