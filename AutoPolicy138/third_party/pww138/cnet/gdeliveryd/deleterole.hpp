
#ifndef __GNET_DELETEROLE_HPP
#define __GNET_DELETEROLE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gdeliveryserver.hpp"
#include "gamedbclient.hpp"
#include "delrole.hrp"
#include "deleterole_re.hpp"
#include "dbdeleterole.hrp"
#include "mapuser.h"
namespace GNET
{

class DeleteRole : public GNET::Protocol
{
	#include "deleterole"
	void Permanent_Delete(GDeliveryServer* dsm, Manager::Session::ID sid)
	{
		Thread::RWLock::WRScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo* userinfo=UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(roleid),sid,localsid);
		if (NULL==userinfo) { return; }
		/* send request to game DB */
		if (userinfo->rolelist.IsRoleExist(roleid))
		{
			DBDeleteRole* rpc=(DBDeleteRole*) Rpc::Call(RPC_DBDELETEROLE,DBDeleteRoleArg(roleid,false));
			if (!GameDBClient::GetInstance()->SendProtocol(rpc))
			{
				dsm->Send(sid,DeleteRole_Re(ERR_DELETEROLE,roleid,localsid));
			}
		}
		else
		{
			Log::log(LOG_ERR,"gdelivery::deleterole:delete role(roleid=%d) failed.(roleid not exist)\n",roleid);
			dsm->Send(sid,DeleteRole_Re(ERR_DELETEROLE,roleid,localsid));
		}
	}
	/* this will not delete the role in DB, only mark the role should be delete*/
	void Mark_Delete(GDeliveryServer* dsm, Manager::Session::ID sid)  
	{
		Thread::RWLock::WRScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo* userinfo=UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(roleid),sid,localsid);
		if (NULL==userinfo) { return; }
		if(!userinfo->CheckDeleteRole(roleid))
			return;
		DelRole* rpc=(DelRole*) Rpc::Call(RPC_DELROLE,RoleId(roleid));
		rpc->save_link_sid=sid;
		rpc->save_localsid=localsid;
		if (!GameDBClient::GetInstance()->SendProtocol(rpc))
		{
			dsm->Send(sid,DeleteRole_Re(ERR_DELETEROLE,roleid,localsid));
		}
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		/* permanent delete role */	
		//Permanent_Delete(dsm,sid);

		/* Mark the delete flag only*/
		Mark_Delete(dsm,sid);
	}
};

};

#endif
