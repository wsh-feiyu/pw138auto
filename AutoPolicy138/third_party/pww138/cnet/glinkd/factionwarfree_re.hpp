
#ifndef __GNET_FACTIONWARFREE_RE_HPP
#define __GNET_FACTIONWARFREE_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class FactionWarfree_Re : public GNET::Protocol
{
	#include "factionwarfree_re"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		GLinkServer::GetInstance()->Send(localsid,this);
	}
};

};

#endif
