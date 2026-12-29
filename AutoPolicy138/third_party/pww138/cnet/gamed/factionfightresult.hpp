
#ifndef __GNET_FACTIONFIGHTRESULT_HPP
#define __GNET_FACTIONFIGHTRESULT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class FactionFightResult : public GNET::Protocol
{
	#include "factionfightresult"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
