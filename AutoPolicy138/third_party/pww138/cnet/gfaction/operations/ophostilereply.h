#ifndef __GNET_OPHOSTILEREPLY_H
#define __GNET_OPHOSTILEREPLY_H
#include "operation.h"
#include "operwrapper.h"
#include "factiondata.hxx"
#include "factiondb.h"

namespace GNET
{

class OpHostilereply : public Operation
{
#include "ophostilereply.inl"
private:
	bool ConditionCheck() 
	{
		if(!params.agree)
		{
			if(__SYNCDATA__.player_money < DISAGREE_HOSTILE_FEE || __SYNCDATA__.player_dp < DISAGREE_HOSTILE_DP)
				return false;
		}
		return true;
	}
public:
	int Execute()
	{
		int retcode=ERR_SUCCESS;
		if ( (retcode=CheckAll())!=ERR_SUCCESS)
		{
			DEBUG_PRINT("ophostilereply: checkall failed. retcode=%d. rid=%d dst_fid=%d agree=%d\n",retcode,oper_roleid,params.dst_fid,params.agree);
			gfs_send_hostilereply_re( oper_roleid,retcode );
			return retcode;
		}
		retcode = Factiondb::GetInstance()->HostileReply(player.faction_id, params.dst_fid, params.agree, WRAPPER_WREF);
		if(retcode != ERR_SUCCESS)
		{
			DEBUG_PRINT("ophostilereply: factiondb failed. retcode=%d. rid=%d dst_fid=%d agree=%d\n",retcode,oper_roleid,params.dst_fid,params.agree);
			gfs_send_hostilereply_re( oper_roleid,retcode );
		}
		return retcode;
	}
	void SetResult(void* pResult)
	{
		RpcRetcode * res = (RpcRetcode *)pResult;
		int retcode = res->retcode;
		DEBUG_PRINT("ophostilereply: roleid=%d, retcode=%d, fid=%d, dst_fid=%d, agree=%d\n",oper_roleid,retcode,player.faction_id,params.dst_fid,params.agree);
		if ( retcode==ERR_SUCCESS )
		{
			__SYNCDATA__.player_money -= (params.agree ? 0: DISAGREE_HOSTILE_FEE);
			__SYNCDATA__.player_sp=0;
			__SYNCDATA__.player_dp -= (params.agree ? 0: DISAGREE_HOSTILE_DP);
			if (__SYNCDATA__.player_money<0) __SYNCDATA__.player_money=0;
			if (__SYNCDATA__.player_dp<0) __SYNCDATA__.player_dp=0;
			gfs_broadcast_hostilereply_re( player.faction_id, params.dst_fid, params.agree );
			gfs_broadcast_recvrelationreply( params.dst_fid, HOSTILE_TO_OTHER, params.agree, player.faction_id );
		}
		else
		{
			__SYNCDATA__.player_sp=0;
			gfs_send_hostilereply_re( oper_roleid,retcode );
		}
	}
};

};//end of namespace
#endif
