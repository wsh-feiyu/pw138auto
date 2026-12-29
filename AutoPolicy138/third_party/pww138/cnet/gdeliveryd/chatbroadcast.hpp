
#ifndef __GNET_CHATBROADCAST_HPP
#define __GNET_CHATBROADCAST_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "worldchat.hpp"
#include "battlechallenge.hpp"
#include "conv_charset.h"

namespace GNET
{

class ChatBroadCast : public GNET::Protocol
{
	#include "chatbroadcast"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		LOG_TRACE("ChatBroadCast: challel=%d roleid=%d", channel, srcroleid);
		WorldChat chat;
		chat.channel = channel;
		chat.roleid  = srcroleid;
		chat.data = data;	
		if(chat.roleid>32 && channel!=GP_CHAT_SYSTEM){	
			Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
			//UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(srcroleid));
			PlayerInfo *pinfo = UserContainer::GetInstance().FindRole(srcroleid);
			if(NULL == pinfo)
				return;
			chat.name = pinfo->name;
		}
		chat.msg = msg;
		chat.srclevel = srclevel;
		LinkServer::GetInstance().BroadcastProtocol(&chat);
	}
};

};

#endif
