
#ifndef __GNET_TRICKBATTLEPREENTER_HPP
#define __GNET_TRICKBATTLEPREENTER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "trickbattleman.h"

namespace GNET
{

class TrickBattlePreEnter : public GNET::Protocol
{
	#include "trickbattlepreenter"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		TrickBattleMan::GetInstance()->OnPlayerPreEnter(battle_id, roleid);
	}
};

};

#endif
