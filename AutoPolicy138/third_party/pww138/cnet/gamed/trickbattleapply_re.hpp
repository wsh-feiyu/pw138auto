
#ifndef __GNET_TRICKBATTLEAPPLY_RE_HPP
#define __GNET_TRICKBATTLEAPPLY_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

void handle_trick_battle_apply_re(int role,int retcode);

namespace GNET
{

class TrickBattleApply_Re : public GNET::Protocol
{
	#include "trickbattleapply_re"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		handle_trick_battle_apply_re(roleid,retcode);	
	}
};

};

#endif
