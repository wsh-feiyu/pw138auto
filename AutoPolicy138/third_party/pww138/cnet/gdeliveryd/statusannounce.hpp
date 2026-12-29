
#ifndef __GNET_STATUSANNOUNCE_HPP
#define __GNET_STATUSANNOUNCE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gdeliveryserver.hpp"
#include "playeroffline.hpp"
#include "gauthclient.hpp"
#include <algorithm>
#include "userlogout.hrp"
#include "gauthclient.hpp"
#include "accountingrequest.hpp"

#include "trade.h"
#include "tradediscard.hpp"
#include "conv_charset.h"
#include "logoutroletask.h"
#include "announceserverattribute.hpp"

#include "protocolexecutor.h"
#include "mapuser.h"
#include "maplinkserver.h"
#include "asynchandler.h"
namespace GNET
{

class StatusAnnounce : public GNET::Protocol
{
	#include "statusannounce"
	void SendServerAttr()
	{
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		unsigned int _load=(unsigned int)( (double)(UserContainer().GetInstance().Size()*200)/
			   (double)(UserContainer().GetInstance().GetFakePlayerLimit())	);
		if ( _load>200 ) _load=200;
		dsm->serverAttr.SetLoad((unsigned char)_load);
		LinkServer::GetInstance().BroadcastProtocol( AnnounceServerAttribute(dsm->serverAttr.GetAttr(),	dsm->freecreatime,dsm->serverAttr.GetExpRate())  );
		DEBUG_PRINT("gdeliveryserver::statusannounce,online=%d,fakemax=%d,load=%d,attr=%d\n",
				UserContainer().GetInstance().Size(),
				UserContainer().GetInstance().GetFakePlayerLimit(),
				(unsigned char)_load,
				dsm->serverAttr.GetAttr());
	}

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		if (status!=_STATUS_OFFLINE) 
			return;
		
		SendServerAttr();
		
		Thread::RWLock::WRScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * pinfo = UserContainer::GetInstance().FindUser(userid);
		//condition1: kickout user
		if (!pinfo || pinfo->localsid!=localsid) 
		{
			DEBUG_PRINT("GDeliveryd::StatusAnnounce: FindUser Failed uid=%d\n", userid);
			return;
		}
		else
		{
			DEBUG_PRINT("GDeliveryd::StatusAnnounce: FindUser Success uid=%d\n", userid);
		}
		if (pinfo->status==_STATUS_READYLOGOUT || pinfo->status==_STATUS_ONLINE)
		{
			DEBUG_PRINT("gdelivery:: statusannounce: user %d(roleid=%d) offline, onlineuser count is %d\n",
					userid,pinfo->roleid,UserContainer::GetInstance().Size());
			STAT_MIN5("LogoutNormal", 1);
		}
		else
		{
			DEBUG_PRINT("gdelivery::statusannounce: drop player, gsid=%d, userid=%d, roleid=%d, status=%d",
					pinfo->gs_id,userid, pinfo->roleid, pinfo->status);
			STAT_MIN5("LogoutAbnormal", 1);
		}
		UserContainer::GetInstance().UserLogout(pinfo);
		
	}
};

};

#endif
