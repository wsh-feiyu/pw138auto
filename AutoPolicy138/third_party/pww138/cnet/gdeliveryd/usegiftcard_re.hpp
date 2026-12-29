
#ifndef __GNET_USEGIFTCARD_RE_HPP
#define __GNET_USEGIFTCARD_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class UseGiftCard_Re : public GNET::Protocol
{
	#include "usegiftcard_re"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
