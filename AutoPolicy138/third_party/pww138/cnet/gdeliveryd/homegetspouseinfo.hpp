
#ifndef __GNET_HOMEGETSPOUSEINFO_HPP
#define __GNET_HOMEGETSPOUSEINFO_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "mapuser.h"
#include "homegetspouseinfore.hpp"
#include "dbhomegetspouseinfo.hrp"
#include "gamedbclient.hpp"

namespace GNET
{

class HomeGetSpouseInfo : public GNET::Protocol
{
	#include "homegetspouseinfo"

	void CheckDB(Manager::Session::ID sid)
	{
		DBHomeGetSpouseInfoArg arg;
		arg.roleid = roleid;
		DBHomeGetSpouseInfo* rpc=(DBHomeGetSpouseInfo*) Rpc::Call( RPC_DBHOMEGETSPOUSEINFO, arg);
		rpc->save_clientdata = clientdata;
		rpc->save_localsid = localsid;
		rpc->save_sid = sid;
        GameDBClient::GetInstance()->SendProtocol( rpc );
	}

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		PlayerInfo * pinfo = UserContainer::GetInstance().FindRoleOnline( roleid );
    	if ( NULL == pinfo )
		{
			CheckDB(sid);
		}
		else
		{
			HomeGetSpouseInfoRe re;
			re.retcode = 0;
			re.roleid = roleid;
			re.rolename = pinfo->name;
			re.spouseid = pinfo->spouse;
			re.localsid = localsid;
			re.clientdata = clientdata;
			if( pinfo->spouse == 0 || UserContainer::GetInstance().FindRoleName(re.spouseid, re.spousename) ) 
			{
				manager->Send(sid, re);
			}
			else
			{
				CheckDB(sid);
			}
		}
	}
};

};

#endif
