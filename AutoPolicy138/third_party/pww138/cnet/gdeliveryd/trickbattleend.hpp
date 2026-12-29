
#ifndef __GNET_TRICKBATTLEEND_HPP
#define __GNET_TRICKBATTLEEND_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "trickbattleplayerscoreinfo"
#include "trickbattleman.h"

namespace GNET
{

class TrickBattleEnd : public GNET::Protocol
{
	#include "trickbattleend"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		TrickBattleMan::GetInstance()->OnBattleEnd(battle_id, world_tag, player_scores);
	}
};

};

#endif
