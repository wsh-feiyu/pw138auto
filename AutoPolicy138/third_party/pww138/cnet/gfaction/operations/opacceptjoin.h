#ifndef __GNET_OPACCEPTJOIN_H
#define __GNET_OPACCEPTJOIN_H
#include "operation.h"
#include "operwrapper.h"
#include "factiondata.hxx"
#include "factiondb.h"

#include "gfs_io.h"
namespace GNET
{

class OpAcceptjoin : public Operation
{
#include "opacceptjoin.inl"
private:
	bool ConditionCheck() { return params.blAgree!=0 && player.faction_id!=0; }
public:
	int Execute()
	{
		int retcode=CheckAll();
		if (retcode==ERR_SUCCESS)
			retcode=Factiondb::GetInstance()->AcceptJoin(player.faction_id,params.applicant,WRAPPER_WREF);
		if (retcode!=ERR_SUCCESS)
		{
			gfs_send_factionacceptjoin_re(oper_roleid,retcode,params.applicant,oper_roleid);
			gfs_send_factionacceptjoin_re(params.applicant,retcode,params.applicant,oper_roleid);
		}
		return retcode;
	}
	void SetResult(void* pResult)
	{
		AddMemberRes* res=(AddMemberRes*) pResult;
		int retcode=( (AddMemberRes*) pResult )->retcode;
		DEBUG_PRINT("opacceptjoin:: fid=%d,retcode=%d,inviter=%d,new member=%d\n",player.faction_id,retcode,
				oper_roleid,params.applicant);
		if (retcode==ERR_SUCCESS)
		{
			GFactionServer::GetInstance()->AddMember(player.faction_id,oper_roleid,params.applicant,
				res->level, res->cls, res->name);
		}
		else
		{
			gfs_send_factionacceptjoin_re(oper_roleid,retcode,params.applicant,oper_roleid);
			gfs_send_factionacceptjoin_re(params.applicant,retcode,params.applicant,oper_roleid);
		}
	}
};

};//end of namespace
#endif
