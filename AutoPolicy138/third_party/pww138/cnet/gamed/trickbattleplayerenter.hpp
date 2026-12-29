
#ifndef __GNET_TRICKBATTLEPLAYERENTER_HPP
#define __GNET_TRICKBATTLEPLAYERENTER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class TrickBattlePlayerEnter : public GNET::Protocol
{
	#include "trickbattleplayerenter"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
