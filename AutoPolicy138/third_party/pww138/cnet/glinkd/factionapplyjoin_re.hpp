
#ifndef __GNET_FACTIONAPPLYJOIN_RE_HPP
#define __GNET_FACTIONAPPLYJOIN_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "glinkserver.hpp"
namespace GNET
{

class FactionApplyJoin_Re : public GNET::Protocol
{
	#include "factionapplyjoin_re"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		//printf("glinkd::receive factionapplyjoin_re. retcode=%d,roleid=%d\n",retcode,roleid);
		if ( GLinkServer::IsRoleOnGame( localsid ) )
			GLinkServer::GetInstance()->Send(localsid,this);
	}
};

};

#endif
