
#ifndef __GNET_SWITCHSERVERSTART_HPP
#define __GNET_SWITCHSERVERSTART_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gdeliveryserver.hpp"
#include "mapuser.h"
namespace GNET
{

class SwitchServerStart : public GNET::Protocol
{
	#include "switchserverstart"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		//为修复复制bug，该协议发送流程修改为gs->gdeliveryd->glinkd
		int game_id = GProviderServer::GetInstance()->FindGameServer(sid);
		if (game_id == _GAMESERVER_ID_INVALID || game_id != src_gsid)
		{
			Log::log(LOG_ERR,"gdelivery::SwitchServerStart::invalid gameserver.");
			return;
		}
		// TODO
		Thread::RWLock::WRScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(roleid));
		if (NULL == pinfo)
		{
			Log::log(LOG_ERR,"gdelivery::SwitchServerStart:: invalid user info(userid or localsid).");
		   	return;
		}
		if (pinfo->roleid != roleid || pinfo->link_id != link_id || pinfo->gs_id != src_gsid)
		{
			Log::log(LOG_ERR,"gdelivery::SwitchServerStart:: invalid roleinfo(roleid or link_id or gs_id) .");
		   	return;
		}
		if(!GDeliveryServer::GetInstance()->Send(pinfo->sid,this))
		{
			Log::log(LOG_ERR,"gdelivery::SwitchServerStart:: send to link failed.");
		   	return;
		}
		//record dst_game server id
		pinfo->switch_gs_id=dst_gsid;

		DEBUG_PRINT("gdeliveryserver:: receive SwitchServerStart. roleid(%d),linkid(%d),src_gsid(%d),dst_gsid(%d)\n", roleid,link_id,src_gsid,dst_gsid);
	}
};

};

#endif
