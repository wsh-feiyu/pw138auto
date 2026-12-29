
#ifndef __GNET_TRICKBATTLECHECKPLAYERREADY_HPP
#define __GNET_TRICKBATTLECHECKPLAYERREADY_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

void trickbattle_check_player_ready(int role);
namespace GNET
{

class TrickBattleCheckPlayerReady : public GNET::Protocol
{
	#include "trickbattlecheckplayerready"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		trickbattle_check_player_ready(roleid);
	}
};

};

#endif
