
#ifndef __GNET_TRICKBATTLEAPPLY_HPP
#define __GNET_TRICKBATTLEAPPLY_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "trickbattleman.h"

namespace GNET
{

class TrickBattleApply : public GNET::Protocol
{
	#include "trickbattleapply"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		TrickBattleMan::GetInstance()->PlayerApply(roleid, sid);
	}
};

};

#endif
