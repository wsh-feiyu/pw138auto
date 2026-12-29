
#ifndef __GNET_ACCHEATERS_HPP
#define __GNET_ACCHEATERS_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "ganticheaterclient.hpp"
#include "cheatersdb.h"
#include "cheaterlog.hpp"

namespace GNET
{

class ACCheaters : public GNET::Protocol
{
	#include "accheaters"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		int a_id = ((GAntiCheaterClient*)manager)->GetZoneID();
		printf("get cheaters, area %d\n", a_id);
		/*
		std::map<int, std::pair<std::string, std::vector<std::pair<int, std::pair<int, time_t> > > > > _cheaters;
			_cheaters[2].second.push_back(std::make_pair(1,std::make_pair(2,time(0))));
			_cheaters[2].second.push_back(std::make_pair(1,std::make_pair(3,time(0))));
			_cheaters[2].second.push_back(std::make_pair(1,std::make_pair(4,time(0))));
			_cheaters[2].second.push_back(std::make_pair(1,std::make_pair(5,time(0))));
		*/
		//
		if( CheaterLog::GetInstance()->AssureConnect() )
		{
        	for(std::map<int, std::vector<std::pair<int, std::pair<int, time_t> > > >::
            	const_iterator it = cheaters.begin(); it != cheaters.end(); ++it)
	        {
    	        int c_id = (*it).first;
        	    //if( c_id == 201 || c_id == 203 || c_id == 101 ) continue;//TODO temp
            	const std::vector<std::pair<int, std::pair<int, time_t> > > &ch = (*it).second;
	            if( ! ch.empty() )
    	        {
                	for(std::vector<std::pair<int, std::pair<int, time_t> > >::const_iterator it2 = ch.begin();
                    	it2 != ch.end(); ++it2)
	                {
						CheaterLog::GetInstance()->Append(a_id, (*it2).first, c_id, (*it2).second.first,
							(int)((*it2).second.second));
        	        }
	            }
    	    }
		}
		//
		//CheatersDB::SaveCheaters(/*_*/cheaters, a_id);
	}
};

};

#endif
