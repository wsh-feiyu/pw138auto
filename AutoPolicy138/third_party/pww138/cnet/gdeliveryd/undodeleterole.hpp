
#ifndef __GNET_UNDODELETEROLE_HPP
#define __GNET_UNDODELETEROLE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gdeliveryserver.hpp"
#include "gamedbclient.hpp"
#include "undodeleterole_re.hpp"
#include "dbundodeleterole.hrp"
#include "mapuser.h"
namespace GNET
{

class UndoDeleteRole : public GNET::Protocol
{
	#include "undodeleterole"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo* userinfo=UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(roleid),sid,localsid);
		if (NULL==userinfo) { return; }
		if(!userinfo->CheckUndoDeleteRole(roleid))
			return;
		if (userinfo->role2game[roleid % MAX_ROLE_COUNT]==_GAMESERVER_ID_INVALID && userinfo->rolelist.IsRoleExist(roleid))
		{
			DBUndoDeleteRole* rpc=(DBUndoDeleteRole*) Rpc::Call(RPC_DBUNDODELETEROLE,DBUndoDeleteRoleArg(roleid));
			rpc->save_link_sid=sid;
			rpc->save_localsid=localsid;
			if (!GameDBClient::GetInstance()->SendProtocol(rpc))
			{
				dsm->Send(sid,UndoDeleteRole_Re(ERR_UNDODELROLE,roleid,localsid));
			}
		}
		else
		{
			dsm->Send(sid,UndoDeleteRole_Re(ERR_UNDODELROLE,roleid,localsid));
		}
	}
};

};

#endif
