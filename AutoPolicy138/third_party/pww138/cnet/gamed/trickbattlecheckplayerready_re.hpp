
#ifndef __GNET_TRICKBATTLECHECKPLAYERREADY_RE_HPP
#define __GNET_TRICKBATTLECHECKPLAYERREADY_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class TrickBattleCheckPlayerReady_Re : public GNET::Protocol
{
	#include "trickbattlecheckplayerready_re"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
