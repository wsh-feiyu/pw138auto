
#ifndef __GNET_SWITCHSERVERTIMEOUT_HPP
#define __GNET_SWITCHSERVERTIMEOUT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "asynchandler.h"
#include "mapuser.h"
namespace GNET
{

class SwitchServerTimeout : public GNET::Protocol
{
	#include "switchservertimeout"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		//只处理用户在切换过程中发生断线踢人的情况，正常情况则等待link发送来的断线消息
		Thread::RWLock::WRScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(roleid));
		if (NULL == pinfo)
		{
			handle_user_offline(roleid,link_id,localsid,manager,sid);
			Log::log(LOG_ERR,"gdelivery::SwitchServerTimeout:: invalid user info(userid or localsid).");
		   	return;
		}
		if (pinfo->roleid != roleid || pinfo->link_id != link_id || pinfo->localsid!= localsid)
		{
			handle_user_diff(roleid,link_id,localsid,manager,sid);
			Log::log(LOG_ERR,"gdelivery::SwitchServerTimeout:: invalid roleinfo(roleid or link_id or dst_gsid) .");
		   	return;
		}
		//用户在切换过程中没有发生踢人或者掉线，则将用户的switch_gs_id设置为空
		pinfo->switch_gs_id = _GAMESERVER_ID_INVALID;

	}
};

};

#endif
