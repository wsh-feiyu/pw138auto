
#ifndef __GNET_TRANSBUYPOINT_HPP
#define __GNET_TRANSBUYPOINT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "transid"
#include "sellid"
#include "cardmarket.h"
#include "gauthclient.hpp"
namespace GNET
{

class TransBuyPoint : public GNET::Protocol
{
	#include "transbuypoint"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		DEBUG_PRINT("gdelivery.transbuypoint. received. tid(z:%d,s:%d),sellid(r:%d,s:%d),buyer=%d,price=%d,point=%d,aid=%d\n", tid.zoneid,tid.serialno,sellid.roleid,sellid.sellid,buyer,price,point,aid);
		if ( CardMarket::GetInstance().MarkSelling( sellid.sellid ) )
			GAuthClient::GetInstance()->SendProtocol(this);
	}
};

};

#endif
