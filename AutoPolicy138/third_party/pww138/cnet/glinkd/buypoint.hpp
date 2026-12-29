
#ifndef __GNET_BUYPOINT_HPP
#define __GNET_BUYPOINT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "dbbuypoint.hrp"
#include "glinkserver.hpp"

namespace GNET
{

class BuyPoint : public GNET::Protocol
{
	#include "buypoint"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		if ( !GLinkServer::ValidRole(sid,roleid) ) return;
		//send rpc
		GDeliveryClient::GetInstance()->SendProtocol(
				Rpc::Call(RPC_DBBUYPOINT,DBBuyPointArg(roleid,sid,sellid,seller,0/*timestamp*/,10000000/*money*/))
			);
	}
};

};

#endif
