
#ifndef __GNET_QQADDFRIEND_RE_HPP
#define __GNET_QQADDFRIEND_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

namespace GNET
{

class QQAddFriend_Re : public GNET::Protocol
{
	#include "qqaddfriend_re"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		printf("\nClient QQAddFriend_Re::");
		switch(result) 
		{
			case ERR_ADDFRD_REFUSE:
				printf("User %.*s %d(z:%d,r:%d) refused you.\n",dstrolename.size(),(char*)dstrolename.begin(),ROLEID2USERID(dstroleid),dstzoneid,dstroleid);
				break;
			case ERR_ADDFRD_AGREE:
				printf("Add User %.*s %d(z:%d,r:%d) to myrole(z:%d,r:%d) successfully.\n",dstrolename.size(),(char*)dstrolename.begin(),ROLEID2USERID(dstroleid),dstzoneid,dstroleid,srczoneid,srcroleid);
				break;
			default:
				printf("Add User %.*s %d(z:%d,r:%d) to myrole(z:%d,r:%d) failed.\n",dstrolename.size(),(char*)dstrolename.begin(),ROLEID2USERID(dstroleid),dstzoneid,dstroleid,srczoneid,srcroleid);
				break;
		}
	}
};

};

#endif
