
#ifndef __GNET_KICKOUTUSER_HPP
#define __GNET_KICKOUTUSER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "gauthclient.hpp"
#include "gdeliveryserver.hpp"
#include "gproviderserver.hpp"

#include "playerkickout.hpp"
#include <algorithm>

#include "accountingrequest.hpp"
#include "trade.h"
#include "tradediscard.hpp"
#include "protocolexecutor.h"
#include "logoutroletask.h"
#include "mapforbid.h"
#include "mapuser.h"
#include "asynchandler.h"
namespace GNET
{
class KickoutUser : public GNET::Protocol
{
	#include "kickoutuser"
	void SendAccountingStop(time_t accounting_start_time, time_t last_accounting_time)
	{
		DEBUG_PRINT("gdelivery::kickoutuser: send accounting stop, userid=%d,sid=%d\n",userid,this->localsid);
		AccountingRequest accnt_rqst;
		accnt_rqst.Setup(userid,(unsigned int)_ACCOUNT_STOP,(unsigned int)time(NULL), accounting_start_time, last_accounting_time);
		GAuthClient::GetInstance()->SendProtocol(accnt_rqst);
	}

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		DEBUG_PRINT("gdelivery::kickoutuser: receive kickoutuser, userid=%d,sid=%d\n",userid,this->localsid);

		GDeliveryServer* gdsm=GDeliveryServer::GetInstance();
		Thread::RWLock::WRScoped l(UserContainer::GetInstance().GetLocker());
	
		/* send kickout to proper linkserver */
		UserInfo * pinfo = UserContainer::GetInstance().FindUser(userid);
		if (NULL == pinfo ) 
			return;
		this->localsid = pinfo->localsid;
		DEBUG_PRINT("gdelivery::kickoutuser: send kickoutuser to link, userid=%d,sid=%d\n",userid,this->localsid);
		gdsm->Send(pinfo->sid,this);
		
		if( !gdsm->IsFreeForUser(pinfo->creatime) )
			SendAccountingStop(pinfo->accounting_start_time,pinfo->last_accounting_time);

		UserContainer::GetInstance().UserLogout(pinfo,true);
	}
};

};

#endif
