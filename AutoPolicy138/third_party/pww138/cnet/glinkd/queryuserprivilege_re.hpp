
#ifndef __GNET_QUERYUSERPRIVILEGE_RE_HPP
#define __GNET_QUERYUSERPRIVILEGE_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "glinkserver.hpp"
namespace GNET
{

class QueryUserPrivilege_Re : public GNET::Protocol
{
	#include "queryuserprivilege_re"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		GLinkServer* lsm=GLinkServer::GetInstance();
		lsm->SetUserPrivilege(userid, auth);
		RoleData *roledata = lsm->GetRoleInfo(userid);
		if (roledata && roledata->status==_STATUS_ONGAME)
			lsm->Send(roledata->sid,this);
	}
};

};

#endif
