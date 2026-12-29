
#ifndef __GNET_GETFRIENDS_HPP
#define __GNET_GETFRIENDS_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "getfriends_re.hpp"
#include "mapuser.h"
namespace GNET
{

class GetFriends : public GNET::Protocol
{
	#include "getfriends"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		GetFriends_Re re;
		GDeliveryServer* dsm = GDeliveryServer::GetInstance();
		Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());	
		PlayerInfo * pinfo = UserContainer::GetInstance().FindRole(roleid);
		if( NULL == pinfo  || roleid != pinfo->roleid)
			return;
		if(pinfo->friend_ver<0)
		{
			DEBUG_PRINT("gdelivery::getfriends: roleid=%d.\n", roleid);
			GetFriendList* rpc = (GetFriendList*) Rpc::Call(RPC_GETFRIENDLIST,RoleId(roleid));
			rpc->roleid = roleid;
			GameDBClient::GetInstance()->SendProtocol(rpc);
			return;
		}
		else
		{
			re.groups = pinfo->groups;
			re.friends = pinfo->friends;
			GFriendInfoVector* plist = &(pinfo->friends);
			char counter = 0;
			for(GFriendInfoVector::iterator i = plist->begin();i!=plist->end();i++)
			{
				PlayerInfo * ruser = UserContainer::GetInstance().FindRoleOnline((i->rid));
				if(ruser)
				{
					for(GFriendInfoVector::iterator k=ruser->friends.begin(),ke=ruser->friends.end();k!=ke;++k)
					{
						if(k->rid==roleid)
						{
							re.status.push_back(counter);
							break;
						}
					}
				}
				counter++;
			}
		}	
		re.roleid = roleid;
		re.localsid = localsid;
		dsm->Send(sid, re);
		//取好友最近上线时间
		FriendextinfoManager::GetInstance()->SearchAllExt(pinfo);	
	}
};

};

#endif
