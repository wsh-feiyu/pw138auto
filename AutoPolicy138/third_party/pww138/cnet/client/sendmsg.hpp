
#ifndef __GNET_SENDMSG_HPP
#define __GNET_SENDMSG_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

namespace GNET
{

class SendMsg : public GNET::Protocol
{
	#include "sendmsg"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		DEBUG_PRINT ("Receive msg from (roleid=%d,zoneid=%d) to my role(roleid=%d,zoneid=%d): %.*s\n",srcroleid,srczoneid,dstroleid,dstzoneid,msg.size(),(char*)msg.begin());
	}
};

};

#endif
