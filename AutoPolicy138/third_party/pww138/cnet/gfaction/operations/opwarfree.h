#ifndef __GNET_OPWARFREE_H
#define __GNET_OPWARFREE_H
#include "operation.h"
#include "operwrapper.h"
#include "factiondata.hxx"
#include "factiondb.h"

namespace GNET
{

class OpWarfree : public Operation
{
#include "opwarfree.inl"
private:
	bool ConditionCheck() { return	__SYNCDATA__.player_money >= WARFREE_FEE
							&& __SYNCDATA__.player_dp >= WARFREE_DP; }
public:
	int Execute()
	{
		int retcode=ERR_SUCCESS;
		if ( (retcode=CheckAll())!=ERR_SUCCESS)
		{
			DEBUG_PRINT("opwarfree: checkall failed. retcode=%d.rid=%d",retcode,oper_roleid);
			gfs_send_warfree_re(oper_roleid,retcode);
			return retcode;
		}
		retcode = Factiondb::GetInstance()->SetWarFree(player.faction_id,WRAPPER_WREF);
		if(retcode != ERR_SUCCESS)
		{
			DEBUG_PRINT("opwarfree: checkall failed. retcode=%d.rid=%d",retcode,oper_roleid);
			gfs_send_warfree_re(oper_roleid,retcode);
		}
		return retcode;
	}
	void SetResult(void* pResult)
	{
		RpcRetcode * res = (RpcRetcode *)pResult;
		int retcode = res->retcode;
		DEBUG_PRINT("opwarfree:roleid=%d, retcode=%d, fid=%d",oper_roleid,retcode,player.faction_id);
		if ( retcode==ERR_SUCCESS )
		{
			__SYNCDATA__.player_money -= WARFREE_FEE;
			__SYNCDATA__.player_sp=0;
			__SYNCDATA__.player_dp -= WARFREE_DP;
			if (__SYNCDATA__.player_money<0) __SYNCDATA__.player_money=0;
			if (__SYNCDATA__.player_dp < 0) __SYNCDATA__.player_dp = 0;
			gfs_broadcast_warfree_re(player.faction_id,WARFREE_TIME);
		}
		else
		{
			__SYNCDATA__.player_sp=0;
			gfs_send_warfree_re(oper_roleid,retcode);
		}
	}
};

};//end of namespace
#endif
