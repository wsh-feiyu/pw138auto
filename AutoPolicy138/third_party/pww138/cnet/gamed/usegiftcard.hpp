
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
		// TODO
	}
};

};

#endif
