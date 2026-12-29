
#ifndef __GNET_GETPLAYERBRIEFINFO_RE_HPP
#define __GNET_GETPLAYERBRIEFINFO_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "playerbriefinfo"
#include "glinkserver.hpp"
#include "gdeliveryclient.hpp"
namespace GNET
{

class GetPlayerBriefInfo_Re : public GNET::Protocol
{
	#include "getplayerbriefinfo_re"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		DEBUG_PRINT("glinkd::receive getplayerbriefinfo_re from gdelivery.roleid=%d,retcode=%d\n",roleid,retcode);
		if (!GLinkServer::ValidRole(localsid,roleid))
			return;
		unsigned int tmplocalsid=localsid;
		this->localsid=_SID_INVALID;
		GLinkServer::GetInstance()->Send(tmplocalsid,this);
	}
};

};

#endif
