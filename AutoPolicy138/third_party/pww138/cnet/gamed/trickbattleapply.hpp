
#ifndef __GNET_TRICKBATTLEAPPLY_HPP
#define __GNET_TRICKBATTLEAPPLY_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class TrickBattleApply : public GNET::Protocol
{
	#include "trickbattleapply"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
