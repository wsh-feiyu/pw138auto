
#ifndef __GNET_SWITCHSERVERCANCEL_HPP
#define __GNET_SWITCHSERVERCANCEL_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gdeliveryserver.hpp"
#include "gproviderserver.hpp"

#include "asynchandler.h"
#include "mapuser.h"
namespace GNET
{

class SwitchServerCancel : public GNET::Protocol
{
	#include "switchservercancel"
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		if(manager == GProviderServer::GetInstance())
		{
			int game_id=GProviderServer::GetInstance()->FindGameServer(sid);
			if (game_id == _GAMESERVER_ID_INVALID) 
			{
				Log::log(LOG_ERR,"gdelivery::switchservercancel: invalid gameserver.");
				return;
			}	
			Thread::RWLock::WRScoped l(UserContainer::GetInstance().GetLocker());
			UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(roleid));
			if (NULL == pinfo)
			{
				handle_user_offline(roleid,link_id,localsid,manager,sid);
				Log::log(LOG_ERR,"gdelivery::SwitchServerCancel:: invalid user info(userid or localsid).");
				return;
			}
			if (pinfo->roleid != roleid || pinfo->link_id != link_id || pinfo->localsid != localsid)
			{
				handle_user_diff(roleid,link_id,localsid,manager,sid);
				Log::log(LOG_ERR,"gdelivery::SwitchServerCancel:: invalid roleinfo(roleid or link_id or localsid) .");
				return;
			}
			if (pinfo->gs_id != game_id)
			{
				Log::log(LOG_ERR,"gdelivery::SwitchServerCancel:: cancel message does not come from source gameserver.\n");
				return;
			}
			//set switch_gs_id to invalid id
			pinfo->switch_gs_id = _GAMESERVER_ID_INVALID;
			DEBUG_PRINT("gdelivery::SwitchServerCancel:  cancel successfully. user(r:%d, gs_id:%d)\n",pinfo->roleid,pinfo->gs_id);
		}
		else if(manager == GDeliveryServer::GetInstance())
		{
			Thread::RWLock::WRScoped l(UserContainer::GetInstance().GetLocker());
			UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(roleid));
			if (NULL == pinfo)
			{
				Log::log(LOG_ERR,"gdelivery::SwitchServerCancel2:: invalid user info(userid or localsid).");
				return;
			}
			if (pinfo->roleid != roleid || pinfo->link_id != link_id || pinfo->localsid != localsid)
			{
				Log::log(LOG_ERR,"gdelivery::SwitchServerCancel2:: invalid roleinfo(roleid or link_id or localsid) .");
				return;
			}
			//set switch_gs_id to invalid id
			pinfo->switch_gs_id = _GAMESERVER_ID_INVALID;
			DEBUG_PRINT("gdelivery::SwitchServerCancel2:  cancel successfully. user(r:%d, gs_id:%d)\n",pinfo->roleid,pinfo->gs_id);
		}
	}
};

};

#endif
