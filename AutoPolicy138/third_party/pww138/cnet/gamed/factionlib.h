#ifndef __GNET_FACTIONLIB_H
#define __GNET_FACTIONLIB_H

namespace GNET
{
	//class FactionOPSyncInfo;
	struct syncdata_t
	{
		unsigned int money;
		int sp;
		int dp;
		syncdata_t(unsigned int _m,int _s,int _d) : money(_m),sp(_s),dp(_d) { }
	};
	bool ForwardFactionOP( int optype,int roleid,const void* pParams,size_t param_len,object_interface obj_if );
	bool QueryPlayerFactionInfo( int roleid );
	bool QueryPlayerFactionInfo( const int* list, int list_len );
	bool SendFactionLockResponse(int retcode,int tid,int roleid,const syncdata_t& syncdata);

	bool SendBattleEnd(int battle_id, int result, int defender, int attacker);
	bool SendServerRegister(int map_type, int server_id, int world_tag);
	bool ResponseBattleStart(int battle_id, int retcode);
	bool ForwardBattleOP(unsigned int type,const void* pParams,size_t param_len,object_interface obj_if );
	bool SendFactionFightResult(int roleid,int fid,int killer,int killer_fid);

	/* To implement the following interfaces */
	void ReceivePlayerFactionInfo(int roleid,unsigned int faction_id,char faction_role);
	void FactionLockPlayer(unsigned int tid,int roleid);
	void FactionUnLockPlayer(unsigned int tid,int roleid,const syncdata_t& syncdata);
	
};
#endif
