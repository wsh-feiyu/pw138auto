
#ifndef __GNET_GAME2AU_HPP
#define __GNET_GAME2AU_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"


namespace GNET
{

class Game2AU : public GNET::Protocol
{
	#include "game2au"
	enum
	{
		USE_GIFT_CARD = 3,
		QUERY_TOUCH_POINT = 8,
		COST_TOUCH_POINT = 9,
		QUERY_ADDUP_MONEY = 12,
	};


	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
