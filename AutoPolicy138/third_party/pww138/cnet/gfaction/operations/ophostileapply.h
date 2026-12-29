#ifndef __GNET_OPHOSTILEAPPLY_H
#define __GNET_OPHOSTILEAPPLY_H
#include "operation.h"
#include "operwrapper.h"
#include "factiondata.hxx"
#include "factiondb.h"

namespace GNET
{

class OpHostileapply : public Operation
{
#include "ophostileapply.inl"
private:
	bool ConditionCheck() { return 	params.duration < 3 && params.duration >= 0 
									&&__SYNCDATA__.player_money >= FactionConfig::GetHostileMoney(params.duration)
									&& params.dst_fid > 0 && params.dst_fid != player.faction_id
									&& __SYNCDATA__.player_dp >= FactionConfig::GetHostileDp(params.duration); }
public:
	int Execute()
	{
		int retcode=ERR_SUCCESS;
		if ( (retcode=CheckAll())!=ERR_SUCCESS)
		{
			DEBUG_PRINT("ophostileapply: checkall failed. retcode=%d. rid=%d dst_fid=%d\n",retcode,oper_roleid,params.dst_fid);
			gfs_send_hostileapply_re( oper_roleid,retcode );
			return retcode;
		}
		retcode = Factiondb::GetInstance()->HostileApply(player.faction_id, params.dst_fid, params.duration, WRAPPER_WREF);
		if(retcode != ERR_SUCCESS)
		{
			DEBUG_PRINT("opallianceapply: factiondb failed. retcode=%d. rid=%d dst_fid=%d\n",retcode,oper_roleid,params.dst_fid);
			gfs_send_hostileapply_re( oper_roleid,retcode );
		}
		return retcode;
	}
	void SetResult(void* pResult)
	{
		RpcRetcode * res = (RpcRetcode *)pResult;
		int retcode = res->retcode;
		DEBUG_PRINT("ophostileapply: roleid=%d, retcode=%d, fid=%d, dst_fid=%d\n",oper_roleid,retcode,player.faction_id,params.dst_fid);
		if ( retcode==ERR_SUCCESS )
		{
			__SYNCDATA__.player_money -= FactionConfig::GetHostileMoney(params.duration);
			__SYNCDATA__.player_sp=0;
			__SYNCDATA__.player_dp -= FactionConfig::GetHostileDp(params.duration);
			if (__SYNCDATA__.player_money<0) __SYNCDATA__.player_money=0;
			if (__SYNCDATA__.player_dp < 0) __SYNCDATA__.player_dp = 0;
			gfs_broadcast_hostileapply_re( player.faction_id, params.dst_fid );
			gfs_broadcast_recvrelationapply( params.dst_fid, HOSTILE_FROM_OTHER, player.faction_id,FactionConfig::GetHostileTime(params.duration));
		}
		else
		{
			__SYNCDATA__.player_sp=0;
			gfs_send_hostileapply_re( oper_roleid,retcode );
		}
	}
};

};//end of namespace
#endif
