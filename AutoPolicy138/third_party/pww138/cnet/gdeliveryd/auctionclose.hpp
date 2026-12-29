
#ifndef __GNET_AUCTIONCLOSE_HPP
#define __GNET_AUCTIONCLOSE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "gamedbclient.hpp"
#include "gdeliveryserver.hpp"
#include "dbauctionclose.hrp"
#include "mapuser.h"
namespace GNET
{

class AuctionClose : public GNET::Protocol
{
	#include "auctionclose"
	void QueryDB( UserInfo& ui )
	{
		DBAuctionClose* rpc=(DBAuctionClose*) Rpc::Call(
				RPC_DBAUCTIONCLOSE,
				DBAuctionCloseArg(roleid,reason,auctionid)
			);	
		rpc->save_linksid=ui.sid;
		rpc->save_localsid=ui.localsid;
		GameDBClient::GetInstance()->SendProtocol( rpc );
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		DEBUG_PRINT("auctionclose: receive. roleid=%d,localsid=%d,auctionid=%d,reason=%d\n",
				roleid,localsid,auctionid,reason);
		Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * pinfo = UserContainer::GetInstance().FindUser( UserContainer::Roleid2Userid(roleid) );
		if ( NULL !=pinfo && pinfo->status==_STATUS_ONGAME )
		{
			QueryDB( *pinfo );
		}
	}
};

};

#endif
