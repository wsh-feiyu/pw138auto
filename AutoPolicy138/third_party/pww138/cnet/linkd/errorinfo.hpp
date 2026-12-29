
#ifndef __GNET_ERRORINFO_HPP
#define __GNET_ERRORINFO_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

namespace GNET
{

class ErrorInfo : public GNET::Protocol
{
	#include "errorinfo"

	ErrorInfo (int l_errcode, const char *info)
		: Protocol(PROTOCOL_ERRORINFO),errcode(l_errcode),info(info, strlen(info))
	{
	}

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
