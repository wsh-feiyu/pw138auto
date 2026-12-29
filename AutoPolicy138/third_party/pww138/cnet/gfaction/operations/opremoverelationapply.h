#ifndef __GNET_OPREMOVERELATIONAPPLY_H
#define __GNET_OPREMOVERELATIONAPPLY_H
#include "operation.h"
#include "operwrapper.h"
#include "factiondata.hxx"
#include "factiondb.h"

namespace GNET
{

class OpRemoverelationapply : public Operation
{
#include "opremoverelationapply.inl"
private:
	bool ConditionCheck() { return __SYNCDATA__.player_money >= REMOVE_RELATION_FEE 
									&& __SYNCDATA__.player_dp >= REMOVE_RELATION_DP
									&& params.dst_fid != player.faction_id;}
public:
	int Execute()
	{
		int retcode=ERR_SUCCESS;
		if ( (retcode=CheckAll())!=ERR_SUCCESS)
		{
			DEBUG_PRINT("opremoverelationapply: checkall failed. retcode=%d. rid=%d dst_fid=%d",retcode,oper_roleid,params.dst_fid);
			gfs_send_removerelationapply_re( oper_roleid,retcode );
			return retcode;
		}
		
		retcode = Factiondb::GetInstance()->RemoveRelationApply(player.faction_id, params.dst_fid, WRAPPER_WREF);
		if(retcode != ERR_SUCCESS)
		{
			DEBUG_PRINT("opremoverelationapply: factiondb failed. retcode=%d. rid=%d dst_fid=%d",retcode,oper_roleid,params.dst_fid);
			gfs_send_removerelationapply_re( oper_roleid,retcode );
		}
		return retcode;
	}
	void SetResult(void* pResult)
	{
		RpcRetcode * res = (RpcRetcode *)pResult;
		int retcode = res->retcode;
		DEBUG_PRINT("opremoverelationapply: roleid=%d, retcode=%d, fid=%d, dst_fid=%d",oper_roleid,retcode,player.faction_id,params.dst_fid);
		if ( retcode==ERR_SUCCESS )
		{
			__SYNCDATA__.player_money -= REMOVE_RELATION_FEE;
			__SYNCDATA__.player_sp=0;
			__SYNCDATA__.player_dp -= REMOVE_RELATION_DP;
			if (__SYNCDATA__.player_money<0) __SYNCDATA__.player_money=0;
			if (__SYNCDATA__.player_dp < 0) __SYNCDATA__.player_dp = 0;
			gfs_broadcast_removerelationapply_re( player.faction_id, params.dst_fid );
			gfs_broadcast_removerelationapply_re( params.dst_fid, player.faction_id );
		}
		else
		{
			__SYNCDATA__.player_sp=0;
			gfs_send_removerelationapply_re( oper_roleid,retcode );
		}
	}
};

};//end of namespace
#endif
