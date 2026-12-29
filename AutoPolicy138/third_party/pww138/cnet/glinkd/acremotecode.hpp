
#ifndef __GNET_ACREMOTECODE_HPP
#define __GNET_ACREMOTECODE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "glinkserver.hpp"
namespace GNET
{

class ACRemoteCode : public GNET::Protocol
{
	#include "acremotecode"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		GLinkServer* lsm=GLinkServer::GetInstance();
		bool ret=true;
		unsigned int localsid=0;
		{
			RoleData *roledata = lsm->GetRoleInfo(dstroleid);
			if (roledata && roledata->roleid==dstroleid && roledata->status==_STATUS_ONGAME)
			{
				if ( !lsm->Send(roledata->sid, this, true) )
				{
					ret=false;
					localsid=roledata->sid;
				}
				else
				{
					//DEBUG_PRINT("glinkd::acremotecode :: received. dstroleid=%d. Send to client successfully.\n",dstroleid);
				}
			}
			// asynchronize with gacd
		}
		if ( !ret )
		{
			lsm->Close( localsid );
			lsm->ActiveCloseSession( localsid );
			DEBUG_PRINT("glinkd::acremotecode :: received. dstroleid=%d. Send to client failed.\n",dstroleid);
		}
	}
};

};

#endif
