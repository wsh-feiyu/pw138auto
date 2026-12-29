
#ifndef __GNET_ACVERSION_HPP
#define __GNET_ACVERSION_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "xmlconfigdb.h"
#include "commander.hpp"
#include "ganticheaterclient.hpp"

namespace GNET
{

class ACVersion : public GNET::Protocol
{
	#include "acversion"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		int aid = ((GAntiCheaterClient*)manager)->GetZoneID();
        XmlConfigDB config;
        config.Load();
        printf("server %-4d, client version [%s], server version [%s]\n", aid, config.GetVersion().c_str(), version.c_str());
		if( version.size() > 8 )
		{
			std::string tag = version.substr(version.size()-8, 5);
			if( tag == std::string("_exe_") )
			{
				version = version.substr(0, version.size()-8);
			}
		}

        char buffer[25];
        sprintf(buffer, "reload %d", aid);
        if( config.GetVersion().size() > 0 && config.GetVersion() != version )
            Commander::GetInstance()->ParseCommandLine(buffer);
	}
};

};

#endif
