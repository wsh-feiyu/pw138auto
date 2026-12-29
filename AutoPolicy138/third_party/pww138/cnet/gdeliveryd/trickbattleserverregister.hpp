
#ifndef __GNET_TRICKBATTLESERVERREGISTER_HPP
#define __GNET_TRICKBATTLESERVERREGISTER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "trickbattleman.h"

namespace GNET
{

class TrickBattleServerRegister : public GNET::Protocol
{
	#include "trickbattleserverregister"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		TrickBattleMan::GetInstance()->RegisterServerInfo(world_tag,server_id);
	}
};

};

#endif
