
#ifndef __GNET_TRICKBATTLEENTER_HPP
#define __GNET_TRICKBATTLEENTER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

void player_enter_trick_battle(int role,int world_tag,int battle_id);

namespace GNET
{

class TrickBattleEnter : public GNET::Protocol
{
	#include "trickbattleenter"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		player_enter_trick_battle(roleid,world_tag,battle_id);
	}
};

};

#endif
