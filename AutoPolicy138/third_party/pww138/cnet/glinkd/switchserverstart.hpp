
#ifndef __GNET_SWITCHSERVERSTART_HPP
#define __GNET_SWITCHSERVERSTART_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gproviderserver.hpp"
#include "glinkserver.hpp"
#include "gdeliveryclient.hpp"
#include "log.h"

#include "switchservercancel.hpp"
#include "playerstatussync.hpp"
namespace GNET
{
class SwitchServerTimer : public Thread::Runnable
{
	unsigned int player_sid;
public:
	SwitchServerTimer(unsigned int _psid, int proirity=1) : Runnable(proirity), player_sid(_psid) { }
	void Run()
	{
		GLinkServer* lsm=GLinkServer::GetInstance();
		RoleData ui;
		if (lsm->GetSwitchUser(player_sid,ui) && this==ui.switch_flag)
		{
			lsm->PopSwitchUser(ui);
			//link server timeout, disconnect client
			Log::log(LOG_ERR,"glinkd:LinkServer timer out when switching user.user(r:%d,sid:%d)\n",ui.roleid,player_sid);
			//lsm->SessionError(player_sid,ERR_TIMEOUT,"Server time out, when switching server.");
			lsm->Close(player_sid);
			lsm->ActiveCloseSession(player_sid);
		}
		delete this;
	}
};
class SwitchServerStart : public GNET::Protocol
{
	#include "switchserverstart"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		//为修复复制bug，该协议发送流程修改为gs->gdeliveryd->glinkd
		GLinkServer* lsm=GLinkServer::GetInstance();
		if (!lsm->ValidRole(localsid,roleid))
		{
			//send playerstatusSync to gameserver
			GProviderServer::GetInstance()->DispatchProtocol(src_gsid,PlayerStatusSync(roleid,link_id,localsid,_STATUS_OFFLINE,src_gsid));

			Log::log(LOG_ERR,"glinkd::SwitchServerStart::invalid roleinfo(roleid=%d,localsid=%d).",roleid,localsid);
		   	return;
		}
		
		RoleData *roledata = lsm->GetRoleInfo(roleid);
		if (!roledata || lsm->IsInSwitch(*roledata))
		{
			Log::log(LOG_ERR,"glinkd::SwitchServerStart::Role(roleid=%d,localsid=%d) is already in switch state.",roleid,localsid);
		   	return; 
		}

		//1.send request to dst_gameserver
		if (!GProviderServer::GetInstance()->DispatchProtocol(dst_gsid,this))
		{
			Log::log(LOG_WARNING,"glinkd::SwitchServerStart:: dst_gsid(%d) is not exist or disconnect from linkserver.",dst_gsid);
			//send switch_cancel to source gameserver
			GProviderServer::GetInstance()->DispatchProtocol(src_gsid,SwitchServerCancel(roleid,link_id,localsid));
			//send switch_cancel to gdelivery server
			GDeliveryClient::GetInstance()->SendProtocol(SwitchServerCancel(roleid,link_id,localsid));
			return;
		} 
		//2.add user into switch map, 
		roledata->gs_id = dst_gsid;	//save dst_gsid to switch user map
		roledata->switch_flag=new SwitchServerTimer(roledata->sid);
		lsm->PushSwitchUser(*roledata);
		//3.set timer
		Thread::HouseKeeper::AddTimerTask( (SwitchServerTimer*)roledata->switch_flag,15 ); //set 15s to timeout

		//DEBUG_PRINT("glinkd::receive SwitchServerStart successfully.\n");
	}
};

};

#endif
