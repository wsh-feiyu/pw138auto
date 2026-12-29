
#ifndef __GNET_NOTIFYFACTIONWARBONUS_HPP
#define __GNET_NOTIFYFACTIONWARBONUS_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class NotifyFactionWarBonus : public GNET::Protocol
{
	#include "notifyfactionwarbonus"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
