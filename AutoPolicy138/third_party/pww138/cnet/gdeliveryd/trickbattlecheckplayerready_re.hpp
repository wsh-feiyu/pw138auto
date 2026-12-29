
#ifndef __GNET_TRICKBATTLECHECKPLAYERREADY_RE_HPP
#define __GNET_TRICKBATTLECHECKPLAYERREADY_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "trickbattleman.h"

namespace GNET
{

class TrickBattleCheckPlayerReady_Re : public GNET::Protocol
{
	#include "trickbattlecheckplayerready_re"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		TrickBattleMan::GetInstance()->OnGsCheckPlayerReady(roleid, retcode);
	}
};

};

#endif
