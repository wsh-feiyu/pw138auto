
#ifndef __GNET_NOTIFYFACTIONWARTITLE_HPP
#define __GNET_NOTIFYFACTIONWARTITLE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class NotifyFactionWarTitle : public GNET::Protocol
{
	#include "notifyfactionwartitle"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		std::vector<int> tmp_list = localsid_list;
		localsid_list.clear();
		std::vector<int>::iterator it = tmp_list.begin();
		for(;it != tmp_list.end(); it++)
		{
			GLinkServer::GetInstance()->Send(*it,this);
		}
	}
};

};

#endif
