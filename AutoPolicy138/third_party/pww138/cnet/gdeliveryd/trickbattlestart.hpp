
#ifndef __GNET_TRICKBATTLESTART_HPP
#define __GNET_TRICKBATTLESTART_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class TrickBattleStart : public GNET::Protocol
{
	#include "trickbattlestart"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
