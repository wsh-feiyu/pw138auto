
#ifndef __GNET_PLAYERBASEINFO_HPP
#define __GNET_PLAYERBASEINFO_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "gdeliveryserver.hpp"
#include "playerbaseinfo_re.hpp"

#include "getrolebase.hrp"
#include "gamedbclient.hpp"
#include "mapuser.h"
namespace GNET
{

class PlayerBaseInfo : public GNET::Protocol
{
	#include "playerbaseinfo"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		//DEBUG_PRINT("gdelivery::receive playerbaseinfo: roleid=%d,localsid=%d\n",roleid,localsid);
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		{
			Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
			UserInfo* ui=UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(roleid),sid,localsid);
			if (ui== NULL)
			{
				//DEBUG_PRINT("PlayerBaseInfo::Fail to get user info of roleid=%d\n", roleid);
				return;
			}
			else
			{
				//DEBUG_PRINT("PlayerBaseInfo::Success to get user info of roleid=%d\n", roleid);
			}
		}
		cache_stamp stamp;
		PlayerBaseInfo_Re pbi_re(ERR_SUCCESS,roleid,localsid,GRoleBase());
		for (size_t i=0;i<playerlist.size();i++)
		{
			if (dsm->rbcache.get(playerlist[i],pbi_re.player,stamp))
			{
				pbi_re.player.userid = playerlist[i];
				//DEBUG_PRINT("PlayerBaseInfo:: rbcache successfully get roleid=%d\n", playerlist[i]);
				if (pbi_re.player.userid!=(unsigned)UserContainer::Roleid2Userid(roleid)) pbi_re.player.config_data.clear();
				manager->Send(sid,pbi_re);
			}
			else
			{
				//DEBUG_PRINT("PlayerBaseInfo:: rbcache fail get roleid=%d\n", playerlist[i]);
				GetRoleBase* rpc = (GetRoleBase*) Rpc::Call(RPC_GETROLEBASE,RoleId(playerlist[i]));
				rpc->response_type = _RESPONSE_BASEINFO;
				rpc->need_send2client = true;
				rpc->save_roleid = roleid;
				rpc->save_link_sid = sid;
				rpc->save_localsid = localsid;
				if (!GameDBClient::GetInstance()->SendProtocol(rpc))
				{
					pbi_re.retcode=ERR_COMMUNICATION;
					manager->Send(sid,pbi_re);
					break;
				}
			}
		}
	}
};

};

#endif
