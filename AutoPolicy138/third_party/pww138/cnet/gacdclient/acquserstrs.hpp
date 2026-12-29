
#ifndef __GNET_ACQUSERSTRS_HPP
#define __GNET_ACQUSERSTRS_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "acconstants.h"
#include "ganticheaterclient.hpp"
#include "queryproxy.hpp"

namespace GNET
{

class ACQUserStrs : public GNET::Protocol
{
	#include "acquserstrs"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		printf("user modules, processes and windows, area %d, roleid %d\n"
            , ((GAntiCheaterClient*)manager)->GetZoneID(), acq.roleid);
		/*
		size_t totalbytes = 0;
		printf("\tWindows count %d\n", windows.size());
		for(IntOctetsVector::const_iterator it = windows.begin(); it != windows.end(); ++it)
		{
			const Octets &od = (*it).m_octets;
			totalbytes += (od.size()+4);
			printf("%d [%s]\t", (*it).m_int, std::string((char*)od.begin(), od.size()).c_str());
		}
		printf("\n");
		printf("\tModules count %d\n", modules.size());
		for(IntOctetsVector::const_iterator it = modules.begin(); it != modules.end(); ++it)
		{
			const Octets &od = (*it).m_octets;
			totalbytes += (od.size()+4);
			printf("%d [%s]\t", (*it).m_int, std::string((char*)od.begin(), od.size()).c_str());
		}
		printf("\n");
		printf("\tProcesses count %d\n", processes.size());
		for(IntOctetsVector::const_iterator it = processes.begin(); it != processes.end(); ++it)
		{
			const Octets &od = (*it).m_octets;
			totalbytes += (od.size()+4);
			printf("%d[%s]\t", (*it).m_int, std::string((char*)od.begin(), od.size()).c_str());
		}
		printf("\n");
		printf("total bytes %d\n", totalbytes);
		*/
		CHECK_QUERY;
	}
};

};

#endif
