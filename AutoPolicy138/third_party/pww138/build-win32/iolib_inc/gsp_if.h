#ifndef __GS_PROTO_IF_H__
#define __GS_PROTO_IF_H__

#include <string>
#include <vector>

#include "privilege.hxx"

void user_login(int cs_index,int sid,int uid,const void * auth_buf, size_t auth_size);
void report_cheater(int roleid, int cheattype, const void *cheatinfo, size_t size);
void acquestion_ret(int roleid, int ret); // ret: 0 ?yè·, 1 ′í?ó, 2 3?ê±

namespace GNET
{
class Protocol;
}

namespace GMSV
{
	enum
	{
		PLAYER_LOGOUT_FULL  =  0,
		PLAYER_LOGOUT_HALF  =  1,
	};
	enum
	{
		CHAT_CHANNEL_LOCAL = 0,
		CHAT_CHANNEL_FARCRY ,
		CHAT_CHANNEL_TEAM ,
		CHAT_CHANNEL_FACTION ,
		CHAT_CHANNEL_WISPER ,
		CHAT_CHANNEL_DAMAGE,
		CHAT_CHANNEL_FIGHT,
		CHAT_CHANNEL_TRADE ,
		CHAT_CHANNEL_SYSTEM,
		CHAT_CHANNEL_BROADCAST,
		CHAT_CHANNEL_MISC,
		CHAT_CHANNEL_INSTANCE,
		CHAT_CHANNEL_SUPERFARCRY,
		CHAT_CHANNEL_ALIGNMENT,
	};

	struct city_entry
	{
		int level;
		int owner;
	};

	
	void SetCityOwner(int id, int level,int owner);
	int GetCityOwner(unsigned int id);
	int GetCityLevel(unsigned int id);
	int GetFactionBonus(int faction);
	void RefreshCityBonus();
	
//	typedef std::vector< > player_list;
	typedef std::pair<int /*userid*/,int /*sid*/>  puser;

	void StartPollIO();	//开始处理PollIO，这个函数会阻塞住，一直执行
	bool InitGSP(const char* conf,int gid, int worldtag, float x_min, float x_max, float z_min, float z_max);
	bool SendClientData(int lid, int userid,int sid,const void * buf, size_t size);
	bool MultiSendClientData(int lid, const puser * first, const puser * last,const void * buf, size_t size,int except_id);
	bool MultiSendClientData(int lid, const puser * first, const puser * last,const void * buf, size_t size);
	bool SendLoginRe(int lid, int userid, int sid,int result);
	bool SendKickoutRe(int userid, int sid , int result);
	bool SendDisconnect(int lid, int userid,int sid, int result);
	bool SendLogout(int lid, int userid, int sid,int type=PLAYER_LOGOUT_FULL);
	bool SendOfflineRe(int lid,int userid,int sid, int result);
	void DiscardTrade(int trade_id, int userid);
	void ReplyTradeRequest(int trade_id, int userid,int localsid,bool isSuccess);

	struct chat_msg
	{
		int speaker;
		const void * msg;
		size_t size;
		const void * data;
		size_t dsize;
		char channel;
		int speaker_level;
	};
	bool MultiChatMsg(int lid,const puser * first, const puser * last, const chat_msg & chat,int except_id);
	bool SendChatMsg(int lid, int userid, int sid,const chat_msg & chat);
	bool BroadChatMsg(const chat_msg &chat);
	bool SystemChatMsg(const void * msg, size_t size, char channel);
	bool SendPlayerHeartbeat(int lid, int userid, int localsid);
	bool SendSwitchServerSuccess(int lid, int userid, int localsid,int gs_id);
	bool SendSwitchServerTimeout(int lid, int userid, int localsid);
	bool SendSwitchServerCancel(int lid, int userid, int localsid);
	bool SendSwitchServerStart(int lid, int userid, int localsid,int src_gsid, int dst_gsid,const void * key,size_t key_size);
	void SendCosmeticRequest(int userid, int ticket_index, int ticket_id);
	void CancelCosmeticRequest(int userid);
	void SendDebugCommand(int roleid, int type, const char * buf, size_t size);
	void SetCouple(int id1, int id2, int op); //op = 1 marry op = 0 unmarry
	void SendSynMutaData(int roleid,int level); 
	bool SendFactionCongregateRequest(int faction_id, int sponsor, void* data, size_t size);
	bool QueryTouchPoint(int roleid);
	bool CostTouchPoint(int roleid,int64_t orderid,unsigned int cost);
	bool SendUseGiftCardRequest(int roleid,const void * buf,size_t len);
	void SendTrickBattleServerRegister(int world_index,int world_tag);
	void SendTrickBattleApply(int roleid);
	void SendTrickBattleEnter(int roleid,int battle_id,int world_tag);
	void ResponseTrickBattleStart(int battle_id,int world_tag,int retcode);
	void ResponseTrickBattleCheckPlayerReady(int roleid,int retcode);
	void SendTrickBattleLeave(int roleid,int battle_id,int world_tag);
	struct TBPersonalScore
	{
		int roleid;
		int kill_count;
		int death_count;
		int infect_count;
		int beinfected_count;
		int assist_score;
		int state;
	};
	void SendTrickBattleEnd(int battle_id,int world_tag,TBPersonalScore* list,size_t size);
	/*
		下面的函数一般不需要调用
	*/
	bool SendToLS(int lid, GNET::Protocol * p);

	void SetTaskData(int taskid, const void * buf, size_t size);
	void GetTaskData(int taskid, int uid, const void * env_data, size_t env_size);

	void ReportCheater2Gacd(int roleid, int cheattype, const void *buf, size_t size);
	void TriggerQuestion2Gacd(int roleid);
}

#endif

