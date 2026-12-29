
#ifndef __GNET_ONLINEANNOUNCE_HPP
#define __GNET_ONLINEANNOUNCE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "linkclient.hpp"
#include "gamezonelist.hrp"
namespace GNET
{
class OnlineAnnounce : public GNET::Protocol
{
	#include "onlineannounce"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		((LinkClient*)manager)->userid=userid;
		DEBUG_PRINT("receive onlineannounce.\n");	
		GameZoneList* xrpc=(GameZoneList*) Rpc::Call(RPC_GAMEZONELIST,GameZoneListArg(_HANDLE_BEGIN));
		((LinkClient*)manager)->SendProtocol(xrpc);	
		DEBUG_PRINT("\nclient::Send GameZoneList RPC to linkserver. \n");
	}
};

};

#endif
