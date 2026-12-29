
#ifndef __GNET_NOTIFYFACTIONWARBONUS_HPP
#define __GNET_NOTIFYFACTIONWARBONUS_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

void player_get_factionwarbonus_task(int roleid,int bonus);
namespace GNET
{

class NotifyFactionWarBonus : public GNET::Protocol
{
	#include "notifyfactionwarbonus"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		player_get_factionwarbonus_task(roleid,bonus);
	}
};

};

#endif
