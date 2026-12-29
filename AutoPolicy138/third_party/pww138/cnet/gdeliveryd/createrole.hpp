
#ifndef __GNET_CREATEROLE_HPP
#define __GNET_CREATEROLE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "createrole_re.hpp"
#include "gdeliveryserver.hpp"
#include "gamedbclient.hpp"
#include "uniquenameclient.hpp"

#include "dbcreaterole.hrp"
#include "precreaterole.hrp"
#include "matcher.h"
#include "mapuser.h"
namespace GNET
{
	class CreateRole : public GNET::Protocol
	{
#include "createrole"
		void Send2UniqueNameSrv(GDeliveryServer* dsm,Manager::Session::ID sid)
		{
			if( !UniqueNameClient::GetInstance()->IsConnect() )
			{
				dsm->Send(sid,CreateRole_Re(ERR_COMMUNICATION,_ROLE_INVALID,localsid));
				return;
			}
			PreCreateRole* rpc=(PreCreateRole*) Rpc::Call(
					RPC_PRECREATEROLE,
					PreCreateRoleArg(dsm->zoneid,userid,0, roleinfo.name)
				);
			rpc->save_linksid=sid;
			rpc->save_localsid=localsid;
			rpc->roleinfo=roleinfo;
			DEBUG_PRINT("precreaterole::send to Uniqueserver. userid=%d,zoneid=%d,name(sz:%d)\n",
					userid,dsm->zoneid,roleinfo.name.size());
			if (!UniqueNameClient::GetInstance()->SendProtocol(rpc))
			{
				dsm->Send(sid,CreateRole_Re(ERR_CREATEROLE,_ROLE_INVALID,localsid));
			}
		}
		/*
		void SendCreateRole2DB(GDeliveryServer* dsm,Manager::Session::ID sid)
		{
			Thread::RWLock::WRScoped l(UserContainer::GetInstance().GetLocker());
			UserInfo* userinfo=UserContainer::GetInstance().FindUser(userid,sid,localsid);
			if (NULL==userinfo) { return; }
			
			UserInfo::RoleList rolelist(userinfo->rolelist.GetRoleList());
			int adviced_roleid=rolelist.AddRole();
			if ((roleinfo.occupation < MAX_OCCUPATION) && (-1 != adviced_roleid))
			{
				DBCreateRoleArg arg(adviced_roleid+userid,rolelist.GetRoleList());
				arg.roleinfo=roleinfo;
				DBCreateRole* rpc=(DBCreateRole*) Rpc::Call(RPC_DBCREATEROLE,&arg);
				rpc->save_localsid=localsid;
				rpc->save_link_sid=sid;
				rpc->nRexmitTime=0;
				if (!GameDBClient::GetInstance()->SendProtocol(rpc))
				{
					dsm->Send(sid,CreateRole_Re(ERR_CREATEROLE,_ROLE_INVALID,localsid));
				}
			}
			else
			{
				Log::log(LOG_ERR,"gdelivery::createrole: add role failed. userid=%d, occupation=%d, adviced_roleid=%d,rolelist=%x\n", userid,roleinfo.occupation,adviced_roleid, rolelist.GetRoleList());
				if ( !rolelist.IsRoleListInitialed() )
					dsm->Send(sid,CreateRole_Re(ERR_NOFREESPACE,_ROLE_INVALID,localsid));
				else
					dsm->Send(sid,CreateRole_Re(ERR_CREATEROLE,_ROLE_INVALID,localsid));
			}

		}
		*/
		bool ValidRolename(const Octets& rolename)
		{
			return rolename.size()<=20 && Matcher::GetInstance()->Match((char*)rolename.begin(),rolename.size())==0;
		}
		void Process(Manager *manager, Manager::Session::ID sid)
		{
			if(roleinfo.occupation > 9 || roleinfo.gender > 1)
				return;
			GDeliveryServer* dsm=GDeliveryServer::GetInstance();
			/* valid name */
			if (!ValidRolename(roleinfo.name))
			{
				dsm->Send(sid,CreateRole_Re(ERR_INVALIDCHAR,_ROLE_INVALID,localsid));
				return;
			}
			/* (unique roleid version)send RoleID request to Authd */
			Send2UniqueNameSrv(dsm,sid);	
			/* (multi roleid version)send DBCreateRole Rpc to gamedbd */
			//SendCreateRole2DB(dsm,sid);
			return;
		}
	};

};

#endif
