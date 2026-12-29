
#ifndef __GNET_GMFORBIDSELLPOINT_HPP
#define __GNET_GMFORBIDSELLPOINT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gdeliveryserver.hpp"
#include "gmforbidsellpoint_re.hpp"
#include "gauthclient.hpp"
#include "forbid.hxx"
#include "mapforbid.h"
#define FOREVER           0x7fffffff
#define FORTY_EIGHT_HOURS 0//172800
namespace GNET
{

class GMForbidSellPoint : public GNET::Protocol
{
	#include "gmforbidsellpoint"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		//add user to forbidlogin map
		{
			forbid_time=blOn ? FORTY_EIGHT_HOURS:FOREVER;
			GRoleForbid forbid(Forbid::FBD_FORBID_SELLPOINT,forbid_time,time(NULL),Octets()); 
			ForbidSellPoint::GetInstance().SetForbid( UserContainer::Roleid2Userid(gmroleid), forbid );
		}
		// send to Auth,let AU send kickoutuser command
		{
			if ( GAuthClient::GetInstance()->SendProtocol(this) )
				manager->Send(sid,GMForbidSellPoint_Re(ERR_SUCCESS,localsid));
			else		
				manager->Send(sid,GMForbidSellPoint_Re(ERR_COMMUNICATION,localsid));
		}
	}
};

};

#endif
