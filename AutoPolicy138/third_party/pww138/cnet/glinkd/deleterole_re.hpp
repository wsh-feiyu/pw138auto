
#ifndef __GNET_DELETEROLE_RE_HPP
#define __GNET_DELETEROLE_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "glinkserver.hpp"
#include "gdeliveryclient.hpp"
#include "statusannounce.hpp"

namespace GNET
{

class DeleteRole_Re : public GNET::Protocol
{
	#include "deleterole_re"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		if (result!=ERR_SUCCESS)
		{
			Log::log(LOG_ERR,"glinkd::deleterole_re: failed. result=%d\n",result);
		}
		GLinkServer* lsm=GLinkServer::GetInstance();
		if (!lsm->ValidSid(localsid))
			return;
		lsm->ChangeState(localsid,&state_GSelectRoleServer);
		DEBUG_PRINT("\t*************glinkd::Change to GSelectRoleServer State(sid=%d) ****************\n",localsid);
		unsigned int tmpsid=localsid;
		localsid=_SID_INVALID;
		lsm->Send(tmpsid,this);

	}
};

};

#endif
