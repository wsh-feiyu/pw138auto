
#ifndef __GNET_ROLELIST_HPP
#define __GNET_ROLELIST_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "getuser.hrp"
#include "getrole.hrp"
//#include "getrolebasestatus.hrp"
//#include "gamedbclient.hpp"
#include "rolelist_re.hpp"
#include "gdeliveryserver.hpp"

#include "gauthclient.hpp"
#include "accountingrequest.hpp"
#include "mapuser.h"
#include "timer.h"
namespace GNET
{

class RoleList : public GNET::Protocol
{
	#include "rolelist"
	Manager* manager;
	Manager::Session::ID sid;
	void GetUserInfo(Manager::Session::ID sid,UserInfo *userinfo)
	{
		//DEBUG_PRINT("gdelivery::rolelist: rolelist not initialed, send getuser to DB.\n");
		GetUser* rpc=(GetUser*) Rpc::Call(RPC_GETUSER,UserIDExtra(userid,userinfo->ip,Timer::GetTime()));
		rpc->save_link_sid=sid;
		rpc->save_localsid=localsid;
		GameDBClient::GetInstance()->SendProtocol(rpc);
	}
	void GetNextRole(UserInfo* userinfo,Manager::Session::ID sid)
	{
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		int next_role=userinfo->rolelist.GetNextRole();
		if (next_role==_HANDLE_END)
		{
			//DEBUG_PRINT("gdelivery::rolelist: reach to last role, send rolelist_re to linkd.\n");
			dsm->Send(sid,RoleList_Re(ERR_SUCCESS,_HANDLE_END,userid,localsid,RoleInfoVector()));
			/*
			//<<<<start accounting>>>>
			time_t now=time(NULL);
			userinfo->accounting_start_time=now;
			userinfo->last_accounting_time=now;
			userinfo->last_sync_time=now;
			//send accounting start to authserver
			AccountingRequest accnt_rqst;
			accnt_rqst.Setup(userid,(unsigned int)_ACCOUNT_START,(unsigned int)now,
							userinfo->accounting_start_time,userinfo->last_accounting_time);
			GAuthClient::GetInstance()->SendProtocol(accnt_rqst);
			//DEBUG_PRINT("\t****gdelivery::send accounting start to gauthd. userid=%d ****\n",userid);
			*/
		}
		else
		{
			//DEBUG_PRINT("gdelivery::rolelist: find next role, send getrole RPC to DB.\n");
			GetRole* rpc=(GetRole*) Rpc::Call(RPC_GETROLE,RoleArg(RoleId(userinfo->logicuid+next_role)));
			rpc->save_link_sid=sid;
			rpc->save_localsid=localsid;
			GameDBClient::GetInstance()->SendProtocol(rpc);
		}
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		Thread::RWLock::WRScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo* userinfo=UserContainer::GetInstance().FindUser(userid,sid,localsid);
		if (NULL==userinfo) { return; }

		/* send request to game DB */
		if (!userinfo->rolelist.IsRoleListInitialed()) 
		{
			GetUserInfo(sid,userinfo);
		}
		else
		{
			GetNextRole(userinfo,sid);
		}
		return;
	}
};

};

#endif
