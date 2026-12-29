
#ifndef __GNET_SELLPOINT_HPP
#define __GNET_SELLPOINT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "glinkserver.hpp"
#include "dbsellpoint.hrp"
#include "gdeliveryclient.hpp"
namespace GNET
{

class SellPoint : public GNET::Protocol
{
	#include "sellpoint"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		if ( !GLinkServer::ValidRole(sid,roleid) ) return;
		localsid=sid;
		GDeliveryClient::GetInstance()->SendProtocol( 
				Rpc::Call(RPC_DBSELLPOINT,SellPointArg(roleid,localsid,point,price,0/*timestamp*/,10000000/*money*/)) 
			);	
	}
};

};

#endif
