
#ifndef __GNET_TRADESTART_RE_HPP
#define __GNET_TRADESTART_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gdeliveryserver.hpp"
#include "mapuser.h"
namespace GNET
{

class TradeStart_Re : public GNET::Protocol
{
	#include "tradestart_re"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		/*
		// TODO
		if (retcode == ERR_SUCCESS)
		{
			DEBUG_PRINT("gdelivery::tradeStart_re:Traders agree to transact.\n");
			//announce to game
			
		}
		else
		{
			DEBUG_PRINT("gdelivery::tradeStart_re:Traders disagree to transact.\n");
			//send result to origin trader
			GDeliveryServer* dsm=GDeliveryServer::GetInstance();
			Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
			UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(partner_roleid));
			if (NULL!=pinfo)
			{
				int tmp=roleid;
				roleid=partner_roleid;
				partner_roleid=tmp;
				localsid=pinfo->localsid;
				dsm->Send(pinfo->sid,this);
			}
		}
		*/
	}
};

};

#endif
