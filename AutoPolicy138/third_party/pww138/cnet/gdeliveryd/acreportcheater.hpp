
#ifndef __GNET_ACREPORTCHEATER_HPP
#define __GNET_ACREPORTCHEATER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gproviderserver.hpp"
#include "ganticheatclient.hpp"
#include "mapuser.h"

namespace GNET
{

class ACReportCheater : public GNET::Protocol
{
	#include "acreportcheater"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GProviderServer* gpsm = GProviderServer::GetInstance();
		if( manager == (Manager*)gpsm ) // from gs
		{
			GAntiCheatClient::GetInstance()->SendProtocol(this);
		}
		else
		{
	        Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
        	UserInfo * pinfo = UserContainer::GetInstance().FindUser( UserContainer::Roleid2Userid(roleid) );
    	    if ( NULL!=pinfo && pinfo->status==_STATUS_ONGAME )
	        {
    	    	gpsm->DispatchProtocol(pinfo->gs_id, *this);
			}
		}
	}
};

};

#endif
