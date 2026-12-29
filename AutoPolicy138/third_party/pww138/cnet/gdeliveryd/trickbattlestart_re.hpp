
#ifndef __GNET_TRICKBATTLESTART_RE_HPP
#define __GNET_TRICKBATTLESTART_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class TrickBattleStart_Re : public GNET::Protocol
{
	#include "trickbattlestart_re"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		TrickBattleMan::GetInstance()->OnBattleStart(retcode, battle_id, world_tag);
	}
};

};

#endif
