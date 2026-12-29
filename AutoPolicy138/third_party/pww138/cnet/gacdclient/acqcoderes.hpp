
#ifndef __GNET_ACQCODERES_HPP
#define __GNET_ACQCODERES_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "acq"
#include "accoderes"
#include "acusercoderes"
#include "queryproxy.hpp"

namespace GNET
{

class ACQCodeRes : public GNET::Protocol
{
	#include "acqcoderes"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		printf("got code res size %d\n", res.size());
		for(size_t i=0; i<res.size(); ++i)
		{
			ACCodeResVector v = res[i].res;
			short c = res[i].count;
			printf("count of this res %d\n", c);
			for(size_t j=0; j<v.size(); ++j)
			{
				printf("\t[%d]-->[%d]\n", v[j].codeid, v[j].res);		
			}
			printf("\n");
		}
		CHECK_QUERY;
	}
};

};

#endif
