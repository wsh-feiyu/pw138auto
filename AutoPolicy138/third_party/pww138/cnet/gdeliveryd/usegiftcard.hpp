
#ifndef __GNET_USEGIFTCARD_HPP
#define __GNET_USEGIFTCARD_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class UseGiftCard : public GNET::Protocol
{
	#include "usegiftcard"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(roleid));
		if(!pinfo) return;	
		
		Game2AU proto;
		proto.userid = pinfo->userid;
		proto.qtype = Game2AU::USE_GIFT_CARD;
		proto.info = Marshal::OctetsStream() << (int64_t)roleid << cardnum << pinfo->ip; 	
		
		if(!GAuthClient::GetInstance()->SendProtocol( proto ))
		{
			Log::log(LOG_ERR, "role%d use giftcard game2au send fail",roleid);
		}
	}
};

};

#endif
