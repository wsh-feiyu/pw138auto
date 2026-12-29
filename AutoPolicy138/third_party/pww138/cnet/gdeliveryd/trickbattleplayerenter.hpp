
#ifndef __GNET_TRICKBATTLEPLAYERENTER_HPP
#define __GNET_TRICKBATTLEPLAYERENTER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "trickbattleman.h"

namespace GNET
{

class TrickBattlePlayerEnter : public GNET::Protocol
{
	#include "trickbattleplayerenter"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		TrickBattleMan::GetInstance()->PlayerEnterBattle(roleid, battle_id, world_tag);
	}
};

};

#endif
