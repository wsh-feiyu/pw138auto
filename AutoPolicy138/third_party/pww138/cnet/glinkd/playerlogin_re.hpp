
#ifndef __GNET_PLAYERLOGIN_RE_HPP
#define __GNET_PLAYERLOGIN_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "selectrole_re.hpp"
#include "statusannounce.hpp"
#include "glinkserver.hpp"
namespace GNET
{

class PlayerLogin_Re : public GNET::Protocol
{
	#include "playerlogin_re"
	void ConvertErrCode()
	{
		if (result==-1) result=ERR_GAMEDB_FAIL;
		else if (result==1) result=ERR_ENTERWORLD_FAIL;
		else if (result==2) result=ERR_EXCEED_MAXNUM;
		else if (result==3 || result==4) result=ERR_IN_WORLD;
		else if (result==5) result=ERR_INSTANCE_OVERFLOW;
		else result=ERR_ENTERWORLD_FAIL;
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		GLinkServer* lsm=GLinkServer::GetInstance();
		SelectRole_Re sr_re(result);

		if (result!=ERR_SUCCESS)
		{
			DEBUG_PRINT("glinkd::playerlogin_re from delivery. login failed. result=%d,roleid=%d,gameid=%d,localsid=%d\n",result,roleid,src_provider_id,localsid);
			if (result == ERR_ROLEFORBID)
			{
				lsm->ChangeState(localsid,&state_GSelectRoleServer);
			}
			else
			{
				ConvertErrCode();
				sr_re.result = result;
				lsm->ChangeState(localsid,&state_Null);
			}
		}
		else
		{
			lsm->RoleLogin(localsid, roleid, src_provider_id, sr_re.auth);
			Log::rolelogin(roleid);
			DEBUG_PRINT("\t*************glinkd::Change to GReadyGame State(sid=%d) ****************\n",localsid);
		}

		GLinkServer::GetInstance()->Send(localsid,sr_re);
	}
};

};

#endif
