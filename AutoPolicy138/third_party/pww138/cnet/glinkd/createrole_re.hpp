
#ifndef __GNET_CREATEROLE_RE_HPP
#define __GNET_CREATEROLE_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "roleinfo"

#include "glinkserver.hpp"
#include "gdeliveryclient.hpp"
#include "statusannounce.hpp"
namespace GNET
{

class CreateRole_Re : public GNET::Protocol
{
	#include "createrole_re"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		if (result!=ERR_SUCCESS && result!=ERR_INVALIDCHAR && result!=ERR_DUPLICATRECORD )
		{
			Log::log(LOG_ERR,"glinkd::createrole_re: createrole failed.result=%d\n",result);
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
