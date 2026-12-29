
#ifndef __GNET_ACQUESTION_HPP
#define __GNET_ACQUESTION_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "glinkserver.hpp"

namespace GNET
{

class ACQuestion : public GNET::Protocol
{
	#include "acquestion"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		GLinkServer* lsm=GLinkServer::GetInstance();
		bool ret=true;
		unsigned int localsid=0;
		{
			RoleData *roledata = lsm->GetRoleInfo(roleid);
			if (roledata && roledata->roleid==roleid && roledata->status==_STATUS_ONGAME)
			{
				if ( !lsm->Send(roledata->sid, this, true) )
				{
					ret=false;
					localsid=roledata->sid;
				}
				else
				{
					//DEBUG_PRINT("glinkd::acquestion :: received. roleid=%d. Send to client successfully.\n",roleid);
				}
			}
			// asynchronize with gacd
		}
		if ( !ret )
		{
			lsm->Close( localsid );
			lsm->ActiveCloseSession( localsid );
			DEBUG_PRINT("glinkd::acquestion :: received. roleid=%d. Send to client failed.\n",roleid);
		}
	}
};

};

#endif
