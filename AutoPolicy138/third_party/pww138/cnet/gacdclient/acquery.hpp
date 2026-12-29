
#ifndef __GNET_ACQUERY_HPP
#define __GNET_ACQUERY_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "acconstants.h"
#include "ganticheaterclient.hpp"
#include "acq"
#include "acqloginfo.hpp"
#include "queryproxy.hpp"
#include "zonestatusmanager.hpp"
#include "acquseronline.hpp"
#include "commander.hpp"


namespace GNET
{

class ACQuery : public GNET::Protocol
{
	#include "acquery"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		/*
		printf("got acquery from web\n");
		printf("zoneid %d\n", acq.zoneid);
		printf("roleid %d\n", acq.roleid);
		printf("query_type %d\n", acq.query_type);
		printf("timeout %d\n", acq.timeout);
		printf("xid %d\n", acq.xid);
		*/
		if( acq.query_type == AC_QUERY_CONTROL_RELOAD )
		{
			ACQuery query;
	        query.acq.query_type = AC_QUERY_VERSION;
    	    GAntiCheaterClient::SendProtocol(query, 0);
		}
		else if( acq.query_type == AC_QUERY_LOGINOUT 
			|| ( acq.query_type == AC_QUERY_WHO && acq.zoneid != 0 )
			|| acq.query_type == AC_QUERY_PLATFORM_INFO
			|| acq.query_type == AC_QUERY_STR_OWNER
			|| acq.query_type == AC_QUERY_PATTERN_OWNER
			|| acq.query_type == AC_QUERY_IP_OWNER
			|| acq.query_type == AC_QUERY_PATTERN
			|| acq.query_type == AC_QUERY_MOUSEINFO
			|| acq.query_type == AC_QUERY_THREADTIMES
			|| acq.query_type == AC_QUERY_PROTOSTATS
			|| acq.query_type == AC_QUERY_INTER_STR
			|| acq.query_type == AC_QUERY_HARDINFO
			|| acq.query_type == AC_QUERY_STR )
		{
			//printf("params size %d\n", params.size());
			/*
			if( acq.query_type == AC_QUERY_INTER_STR )
			{
				for(IntOctetsVector::const_iterator it = params.begin(), ie = params.end(); it != ie; ++it)
				{
					const IntOctets &oio = *it;
					printf("query inter str %d\n", oio.m_int);
				}
			}
			*/
			if( acq.xid != 0 )
				QueryProxy::GetInstance()->SendQuery(acq, sid, params);
			//
		}
		else if( acq.query_type == AC_QUERY_WHO && acq.zoneid == 0 )
		{
			std::vector<int> rv = ZoneStatusManager::GetInstance()->GetZoneUserNumber();
			ACQUserOnline acquo;
			acquo.acq = acq;
			for(std::vector<int>::const_iterator it = rv.begin(), ie = rv.end(); it != ie; ++it)
			{
				acquo.users.push_back(IntData((*it)));
			}
			manager->Send(sid, acquo);
		}
		else if( acq.query_type == AC_QUERY_CLIENT_FORBID )
		{	
			if( params.size() == 1 )
			{
				Commander::GetInstance()->ForbidUser(acq.zoneid,acq.roleid, params.begin()->m_int);
			}
			else if( params.size() == 2 )
			{
				ACQuery acql;
            	acql.acq.xid = 0;
	            acql.acq.query_type = AC_QUERY_FORBID;
    	        acql.acq.roleid = acq.roleid;
            	acql.params.push_back(params[1]);
				std::string strreason = std::string((const char*)params[1].m_octets.begin(), params[1].m_octets.size());
				printf("kick user: zoneid=%4d, roleid=%13d, time=%8d, reason=%s\n",
					acq.zoneid, acq.roleid, params[1].m_int, strreason.c_str());
            	GAntiCheaterClient::SendProtocol(acql, acq.zoneid);
			}
		}
		else if( acq.query_type == AC_QUERY_HARDINFO_OWNER )
		{
				acq.roleid = sid;
            	GAntiCheaterClient::SendProtocol(this, acq.zoneid);
		}
		else if( acq.query_type == AC_QUERY_CLIENT_RELOAD )
		{
			if( params.size() == 0 )
			{
				Commander::GetInstance()->ReloadGacdConfig(acq.zoneid);
			}
		}
	}
};

};

#endif
