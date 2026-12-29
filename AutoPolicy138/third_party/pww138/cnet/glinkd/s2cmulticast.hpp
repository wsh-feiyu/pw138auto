
#ifndef __GNET_S2CMULTICAST_HPP
#define __GNET_S2CMULTICAST_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "player"
#include "gamedatasend.hpp"
#include "glinkserver.hpp"

#include <algorithm>
#include <sys/time.h>
namespace GNET
{

class S2CMulticast : public GNET::Protocol
{
	#include "s2cmulticast"
	struct GetPlayerID
	{
		unsigned int operator () (const Player& player) const{
			return player.localsid;
		}
	};
	/*
	class DispatchData
	{
		const GamedataSend* p;
	public:
		DispatchData(const GamedataSend* _p):p(_p) {}
		~DispatchData() {}
		void operator() (Player& player)
		{
			//if (!GLinkServer::GetInstance()->Send(player.localsid,p))
			if (!GLinkServer::GetInstance()->AccumulateSend(player.localsid,p))
			{
				GLinkServer::GetInstance()->Close(player.localsid);
			}
		}	
	};
	*/
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GamedataSend gds(data);
		/*
		if ( playerlist.GetVector().size() )
			std::for_each(playerlist.GetVector().begin(),playerlist.GetVector().end(),DispatchData(&gds));
		*/
		if ( playerlist.GetVector().size() )
			GLinkServer::GetInstance()->AccumulateSend(
				playerlist.GetVector().begin(),
				playerlist.GetVector().end(),
				gds,
				GetPlayerID());
	}
};

};

#endif
