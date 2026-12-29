
#ifndef __GNET_TRICKBATTLESERVERREGISTER_HPP
#define __GNET_TRICKBATTLESERVERREGISTER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class TrickBattleServerRegister : public GNET::Protocol
{
	#include "trickbattleserverregister"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
