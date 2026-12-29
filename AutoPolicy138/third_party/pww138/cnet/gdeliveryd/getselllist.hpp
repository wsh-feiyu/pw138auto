
#ifndef __GNET_GETSELLLIST_HPP
#define __GNET_GETSELLLIST_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "sellpointinfo"
#include "getselllist_re.hpp"
#include "cardmarket.h"
#include "gdeliveryserver.hpp"
namespace GNET
{

class GetSellList : public GNET::Protocol
{
	#include "getselllist"
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		DEBUG_PRINT("getselllist: received. roleid=%d\n",roleid);
		Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * pinfo = UserContainer::GetInstance().FindUser( UserContainer::Roleid2Userid(roleid) );
		if ( NULL!=pinfo && pinfo->status==_STATUS_ONGAME )
		{
		DEBUG_PRINT("getselllist: send to link. roleid=%d,linksid=%d,localsid=%d\n",roleid,pinfo->sid,pinfo->localsid);
			GetSellList_Re gsl_re(pinfo->localsid,std::vector<SellPointInfo>());
			CardMarket::GetInstance().GetSellList(roleid,gsl_re.list);
			GDeliveryServer::GetInstance()->Send(pinfo->sid,gsl_re);
		}
	}
};

};

#endif
