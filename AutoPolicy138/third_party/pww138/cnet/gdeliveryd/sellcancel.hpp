
#ifndef __GNET_SELLCANCEL_HPP
#define __GNET_SELLCANCEL_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "cardmarket.h"
#include "dbsellcancel.hrp"
#include "gamedbclient.hpp"
#include "mapuser.h"
#include "gdeliveryserver.hpp"
namespace GNET
{

class SellCancel : public GNET::Protocol
{
	#include "sellcancel"

    const char* IP(int userid)
    {
        return UserContainer::GetInstance().GetUserIP(userid).c_str();
    }
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		Log::formatlog("sellcancel","sellcancel: received. roleid=%d,sellid=%d,localsid=%d,IP:%s\n",roleid,sellid,localsid,
				IP(UserContainer::Roleid2Userid(roleid)));
		Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * pinfo = UserContainer::GetInstance().FindUser( UserContainer::Roleid2Userid(roleid) );
		if ( NULL!=pinfo && pinfo->status==_STATUS_ONGAME )
		{
			if ( !CardMarket::GetInstance().VerifyCardOwner( roleid,sellid ) )
			{
				Log::log(LOG_ERR,"sellcancel: verifyowner failed. roleid=%d,sellid=%d,localsid=%d,IP:%s\n",roleid,sellid,localsid,IP(UserContainer::Roleid2Userid(roleid)));
				return;
			}
			DBSellCancel *rpc=(DBSellCancel*)Rpc::Call( RPC_DBSELLCANCEL,SellID(roleid,sellid) );
			rpc->save_linksid=pinfo->sid;
			rpc->save_localsid=pinfo->localsid;
			GameDBClient::GetInstance()->SendProtocol(rpc);
		}
	}
};

};

#endif
