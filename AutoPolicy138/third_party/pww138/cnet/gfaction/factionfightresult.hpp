#ifndef __GNET_FACTIONFIGHTRESULT_HPP
#define __GNET_FACTIONFIGHTRESULT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "factiondb.h"

namespace GNET
{

class FactionFightResult : public GNET::Protocol
{
	#include "factionfightresult"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		Factiondb::GetInstance()->AddScoreToWarMap(roleid,fid,killer,killer_fid);
	}
};

};

#endif
