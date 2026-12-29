
#ifndef __GNET_DBFRIENDEXTLIST_HPP
#define __GNET_DBFRIENDEXTLIST_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "friendextgain.h"

namespace GNET
{

class DBFriendExtList : public GNET::Protocol
{
	#include "dbfriendextlist"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		std::vector<int> _v(roleidlist.begin(), roleidlist.end()); FriendExtGainManager::GetInstance()->InsertFriendExtGain2Vec(rid,_v);
	}
};

};

#endif
