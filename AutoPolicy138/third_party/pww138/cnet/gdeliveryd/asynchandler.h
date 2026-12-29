#ifndef __GNET_ASYNCHANDLER_H
#define __GNET_ASYNCHANDLER_H
#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

namespace GNET
{
	//用户不存在
	void handle_user_offline(int roleid, int link_id,unsigned int localsid,Protocol::Manager *manager,Protocol::Manager::Session::ID sid);
	//user存在，但其他信息不正确
	void handle_user_diff(int roleid, int link_id,unsigned int localsid,Protocol::Manager *manager,Protocol::Manager::Session::ID sid);
	//向所有Gameserver通知用户下线消息
	void announce_user_offline(int roleid);
		
};
#endif
