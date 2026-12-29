
#ifndef __GNET_PLAYERLOGIN_HPP
#define __GNET_PLAYERLOGIN_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gdeliveryserver.hpp"
namespace GNET
{

class PlayerLogin : public GNET::Protocol
{
	#include "playerlogin"
	void SendFailResult(GDeliveryServer* dsm,Manager::Session::ID sid,int retcode);
	void SendForbidInfo(GDeliveryServer* dsm,Manager::Session::ID sid,const GRoleForbid& forbid);
	bool PermitLogin(GDeliveryServer* dsm,Manager::Session::ID sid);
	void DoLogin(Manager::Session::ID sid);
	void GetSellPointResult(Manager::Session::ID sid);

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		DEBUG_PRINT("gdelivery::receive playerlogin from link,roleid=%d,linkid=%d,localsid=%d\n",roleid,provider_link_id,localsid);
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		if ( !PermitLogin(dsm,sid) )
			return;
		GetSellPointResult(sid);
	}
};

};

#endif
