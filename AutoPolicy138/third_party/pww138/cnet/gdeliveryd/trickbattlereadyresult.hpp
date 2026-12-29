
#ifndef __GNET_TRICKBATTLEREADYRESULT_HPP
#define __GNET_TRICKBATTLEREADYRESULT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "trickbattleman.h"

namespace GNET
{

class TrickBattleReadyResult : public GNET::Protocol
{
	#include "trickbattlereadyresult"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		TrickBattleMan::GetInstance()->OnPlayerReadyToBattle(roleid, result);
	}
};

};

#endif
