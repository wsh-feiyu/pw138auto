
#ifndef __GNET_GMSHUTUP_HPP
#define __GNET_GMSHUTUP_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gauthclient.hpp"
#include "gdeliveryserver.hpp"
#include "maplinkserver.h"
namespace GNET
{

class GMShutup : public GNET::Protocol
{
	#include "gmshutup"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		dstuserid=UserContainer::Roleid2Userid(dstuserid);
		LinkServer::GetInstance().BroadcastProtocol( this );
		// send to Auth
		GAuthClient::GetInstance()->SendProtocol(this);
	}
};

};

#endif
