
#ifndef __GNET_SENDAUCTIONBID_HPP
#define __GNET_SENDAUCTIONBID_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

namespace GNET
{

class SendAuctionBid : public GNET::Protocol
{
	#include "sendauctionbid"

	bool QueryDB( UserInfo& ui ) 
	{
		DBAuctionBid* rpc=(DBAuctionBid*) Rpc::Call(
				RPC_DBAUCTIONBID,
				DBAuctionBidArg( roleid,auctionid,bidprice,bin,syncdata )
			);	
		rpc->save_linksid=ui.sid;
		rpc->save_localsid=ui.localsid;
		rpc->save_gsid=ui.gs_id;
		return GameDBClient::GetInstance()->SendProtocol( rpc );	
	}
	void SendErr( int retcode,UserInfo& ui, unsigned int newprice)
	{
		GDeliveryServer::GetInstance()->Send(ui.sid, AuctionBid_Re(retcode,newprice,
				auctionid,GAuctionItem(),ui.localsid));
		syncdata.inventory.clear();
		GProviderServer::GetInstance()->DispatchProtocol(ui.gs_id, GMailEndSync(0,retcode,roleid,syncdata));	
	}
	int CheckCondition(unsigned int aid, unsigned int& newprice)
	{
		AuctionMarket& market = AuctionMarket::GetInstance();
		if(!market.ValidPrice(aid, bidprice, bin, newprice))
			return ERR_AS_BID_LOWBID;
		if (market.GetAttendAuctionNum(roleid) >= MAX_ATTEND_AUCTION )
			return ERR_AS_ATTEND_OVF;	
		if( PostOffice::GetInstance().GetMailBoxSize(roleid) >= SYS_MAIL_LIMIT )
			return ERR_AS_MAILBOXFULL;	
		return ERR_SUCCESS;
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		DEBUG_PRINT("auctionbid: receive. roleid=%d,localsid=%d,auctionid=%d,bidprice=%d,bin=%d,own_money=%d\n",
				roleid,localsid,auctionid,bidprice,bin,syncdata.money);

		unsigned int newprice; 
		int retcode = CheckCondition(auctionid, newprice);

		Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * pinfo = UserContainer::GetInstance().FindUser( UserContainer::Roleid2Userid(roleid) );
		if ( NULL!=pinfo && pinfo->status==_STATUS_ONGAME )
		{
			if ( retcode==ERR_SUCCESS )
				QueryDB( *pinfo );
			else
				SendErr( retcode,*pinfo,newprice );
		}		
		else
			Log::log(LOG_ERR,"gdelivery::auctionbid: role %d is not online", roleid);
	}
};

};

#endif
