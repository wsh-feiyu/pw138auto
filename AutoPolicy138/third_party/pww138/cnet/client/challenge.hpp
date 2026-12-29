
#ifndef __GNET_CHALLENGE_HPP
#define __GNET_CHALLENGE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "response.hpp"

#include "linkclient.hpp"
namespace GNET
{

class Challenge : public GNET::Protocol
{
	#include "challenge"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		LinkClient * cm=(LinkClient*) manager;
		Response response(PROTOCOL_RESPONSE);
		response.Setup(cm->identity,cm->password,nonce);
		cm->SendProtocol(response);
		cm->password.swap(response.response);
		return;
	}
};

};

#endif
