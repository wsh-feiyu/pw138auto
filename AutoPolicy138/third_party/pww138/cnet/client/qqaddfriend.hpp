
#ifndef __GNET_QQADDFRIEND_HPP
#define __GNET_QQADDFRIEND_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "linkclient.hpp"
#include "qqaddfriend_re.hpp"
namespace GNET
{

class QQAddFriend : public GNET::Protocol
{
	#include "qqaddfriend"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		int retcode;
		if (((LinkClient*)manager)->userid==16)
			retcode=ERR_ADDFRD_AGREE; //test version
		else
			retcode=ERR_ADDFRD_REFUSE;
		LinkClient::GetInstance()->SendProtocol(QQAddFriend_Re(retcode,srcroleid,srczoneid,srcrolename,dstroleid,dstzoneid,dstrolename,localsid));

	}
};

};

#endif
