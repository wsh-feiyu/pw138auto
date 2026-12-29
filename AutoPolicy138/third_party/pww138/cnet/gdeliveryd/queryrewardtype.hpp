
#ifndef __GNET_QUERYREWARDTYPE_HPP
#define __GNET_QUERYREWARDTYPE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "maprewardtype.h"
#include "queryrewardtype_re.hpp"
#include "mappasswd.h"
namespace GNET
{

class QueryRewardType : public GNET::Protocol
{
	#include "queryrewardtype"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		int userid = UserContainer::Roleid2Userid(roleid);
		struct RewardType::reward_t r=RewardType::GetRewardType(userid);
		int rewardmask = Passwd::GetInstance().GetUserReward(userid);
		manager->Send( 
				sid, QueryRewardType_Re( roleid,r.type,r.params,rewardmask ) 
			);
	}
};

};

#endif
