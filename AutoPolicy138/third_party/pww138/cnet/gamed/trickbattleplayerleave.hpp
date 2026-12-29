
#ifndef __GNET_TRICKBATTLEPLAYERLEAVE_HPP
#define __GNET_TRICKBATTLEPLAYERLEAVE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class TrickBattlePlayerLeave : public GNET::Protocol
{
	#include "trickbattleplayerleave"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
