
#ifndef __GNET_AUCTIONLIST_HPP
#define __GNET_AUCTIONLIST_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "auctionlist_re.hpp"
#include "auctionmarket.h"
#include "mapuser.h"
namespace GNET
{

class AuctionList : public GNET::Protocol
{
	#include "auctionlist"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		DEBUG_PRINT("auctionlist: receive. roleid=%d,localsid=%d,category=%d,begin=%d,reverse=%d\n",
				roleid,localsid,category,begin,reverse);
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * pinfo = UserContainer::GetInstance().FindUser( UserContainer::Roleid2Userid(roleid) );
		if ( NULL!=pinfo && pinfo->status==_STATUS_ONGAME )
		{
			AuctionList_Re al_re( pinfo->localsid,category );
			AuctionMarket::GetInstance().GetAuctionList( 
				AuctionMarket::find_param_t( category,begin,reverse==0 ),
				al_re.items	
			);
			dsm->Send( pinfo->sid,al_re );
		}
	}
};

};

#endif
