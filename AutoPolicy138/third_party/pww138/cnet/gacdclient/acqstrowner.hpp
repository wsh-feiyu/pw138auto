
#ifndef __GNET_ACQSTROWNER_HPP
#define __GNET_ACQSTROWNER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "queryproxy.hpp"
#include "gaccontrolserver.hpp"
#include "intdata"

namespace GNET
{

class ACQStrOwner : public GNET::Protocol
{
	#include "acqstrowner"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		printf("str owners, area %d\n" , ((GAntiCheaterClient*)manager)->GetZoneID());
		printf("type=%d, total %d\n", acq.query_type, owners.size());
		for(IntDataVector::const_iterator it = owners.begin(); it != owners.end(); ++it)
			printf("[%d]\t", (*it).int_value);
		printf("\n");
		if( acq.query_type == AC_QUERY_HARDINFO_OWNER )
		{ 
            GACControlServer::GetInstance()->Send(acq.roleid, this);\
			return;
		}
		CHECK_QUERY;
	}
};

};

#endif
