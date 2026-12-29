#ifndef __GNET_OPEXPELMEMBER_H
#define __GNET_OPEXPELMEMBER_H
#include "operation.h"
#include "operwrapper.h"
#include "factiondata.hxx"
#include "factiondb.h"
#include "gfactionserver.hpp"

namespace GNET
{

class OpExpelmember : public Operation
{
#include "opexpelmember.inl"
private:
	bool ConditionCheck() { return true; }
public:
	int Execute()
	{
		int retcode=ERR_SUCCESS;
		if ( (retcode=CheckAll())!=ERR_SUCCESS)
		{
			gfs_send_factionexpelmember_re(oper_roleid,retcode,params.memberid);
			return retcode;
		}
		Factiondb::GetInstance()->DismissMember( player.faction_id,params.memberid, WRAPPER_WREF );
		return retcode;
	}
	void SetResult(void* pResult)
	{
		int retcode=( (DefFactionRes*) pResult )->retcode;
		DEBUG_PRINT("opexpel:: roleid=%d,dstrole %d,fid %d,retcode=%d\n",params.memberid,player.faction_id,retcode);
		if ( retcode == ERR_SUCCESS )
		{
			gfs_broadcast_factionexpelmember_re(player.faction_id,oper_roleid,params.memberid);
			GFactionServer::GetInstance()->UpdatePlayer(params.memberid,_FACTION_ID_INVALID,_R_UNMEMBER);
		}
		else
		{
			gfs_send_factionexpelmember_re(oper_roleid,retcode,params.memberid);
		}
	}
};

};//end of namespace
#endif
