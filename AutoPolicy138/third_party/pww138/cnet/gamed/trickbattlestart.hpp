
#ifndef __GNET_TRICKBATTLESTART_HPP
#define __GNET_TRICKBATTLESTART_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

void trick_battle_start(int battle_id,int player_limit,int end_time);

namespace GNET
{

class TrickBattleStart : public GNET::Protocol
{
	#include "trickbattlestart"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		trick_battle_start(battle_id,max_player_cnt,end_time);
	}
};

};

#endif
