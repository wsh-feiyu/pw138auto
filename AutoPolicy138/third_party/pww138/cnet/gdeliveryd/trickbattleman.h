#ifndef __GNET_TRICK_BATTLE_MAN_H__
#define __GNET_TRICK_BATTLE_MAN_H__

#include "itimer.h"
#include "trickbattleplayerscoreinfo"

namespace GNET
{

class TrickBattleMan: public IntervalTimer::Observer
{
private:
	enum 
	{
		MAX_BATTLE_CNT = 200,
		BATTLE_PREPARE_TIMEOUT = 20,
		SERVER_CREATE_TIMEOUT = 30,
		SERVER_ERROR_TIMEOUT = 60,
		WEEK_DAY_CNT = 7,
		TEN_MINUTES = 600,
		PUNISH_TIMEOUT = 180,
		BLACK_LIST_TIMEOUT = 1800, // 30min
		ENTER_COOLDOWN = 180,	// 3min
		TRICKBATTLE_START_TIME_MIN = 0, //00:00 最早00:00开启战场
		TRICKBATTLE_BONUS_TIME_MAX = (22 * 3600 + 31 * 60), //最晚22:31 战场结束开始发奖
	};
	
	enum 
	{
		REASON_SERVER_CREATE_TIMEOUT = 0,
		REASON_SERVER_ERROR_TIMEOUT,
		REASON_SERVER_REGISTER,
		REASON_SERVER_DISCONNECT,
		REASON_SERVER_BATTLE_START,
		REASON_SERVER_BATTLE_END,
	};
	
	enum 
	{
		REASON_PLAYER_PREPARE_BATTLE = 0,
		REASON_PLAYER_PREPARE_BATTLE_FAILED,
		REASON_PLAYER_ENTER_BATTLE,
		REASON_PLAYER_LEAVE_BATTLE,
		REASON_PLAYER_OFFLINE,
		REASON_PLAYER_REFUSE,
	};
	
	enum
	{
		ERR_ALREADY_APPLY = 1,
		ERR_PUNISH = 2,
        ERR_INVALID_TIME = 3,
		ERR_RECRUIT_FAILED = -1,
	};
	
	enum SERVER_STAT 
	{
		SERVER_STAT_NORMAL,		//正常状态，可以开辟新的战场副本
		SERVER_STAT_CREATE,		//正在开辟新的副本过程中
		SERVER_STAT_DISCONNECT,	//服务器已经断线，先不分配新的战场
		SERVER_STAT_ERROR,		//服务器发生错误
		SERVER_STAT_FULL,		//服务器已经副本数量上限
	};

	enum BATTLE_MAN_STAT 
	{
		BATTLE_MAN_STAT_CLOSE,		//活动没有开启
		BATTLE_MAN_STAT_OPEN,		//活动处于开启状态
		BATTLE_MAN_STAT_BONUS,		//所有房间都已经结束，开始结算和发奖
	};
	
	enum BATTLE_STAT
	{
		BATTLE_STAT_PREPARE = 0,
		BATTLE_STAT_CREATE,
	};

	enum PLAYER_STAT
	{
		PLAYER_STAT_APPLY,		//玩家申请加入战场
		PLAYER_STAT_PREPARE,
		PLAYER_STAT_ENTER,		//玩家已经进入了战场
		PLAYER_STAT_LEAVE,		//玩家离开了战场
	};
	
	enum
	{
		BATTLE_END_STATE_DEAD = 0,
		BATTLE_END_STATE_ZOMBIE,
		BATTLE_END_STATE_HUMAN,
        BATTLE_END_STATE_DESERTER,
	};
	
	struct ServerInfo
	{
		int world_tag;
		int server_id;
		int battle_count;   //当前开了多少个战场
		int time_stamp;		//server操作的一个时间戳
		SERVER_STAT stat;	//当前的开启状态

		ServerInfo()
		{
			world_tag = 0;
			server_id = 0;
			battle_count = 0;
			time_stamp = 0;
			stat = SERVER_STAT_NORMAL;
		}
	};
	
	struct PlayerScore
	{
		int roleid;
		int kill_count;
		int death_count;
		int infect_count;
		int beinfected_count;
		int score;

		void Init(int roleid_, int kill_count_, int death_count_, int infect_count_, int beinfected_count_, int score_)
		{
			roleid = roleid_;
			kill_count = kill_count_;
			death_count = death_count_;
			infect_count = infect_count_;
			beinfected_count = beinfected_count_;
			score = score_;
		}
	};
	
	struct PlayerEntry
	{
		int roleid;
		int battle_id;
		int battle_worldtag;
		time_t time_stamp;
		char is_punish;
		PLAYER_STAT stat;

		PlayerEntry()
		{
			roleid = 0;
			battle_id = 0;
			battle_worldtag = 0;
			time_stamp = 0;
			is_punish = 0;
			stat = PLAYER_STAT_APPLY;
		}
	};

	struct PlayerBonus
	{
		int roleid;
		int bonus;
	};

	struct BattleInfo
	{
		int battle_id;
		int world_tag;
		int end_time;
		int time_stamp;
		char is_notify;
		BATTLE_STAT status;

		struct BattlePlayerEntry
		{
			enum
			{
				STATUS_PREPARE = 0,
				STATUS_NOTIFY = 1,
				STATUS_READY = 2,
			};
			
			int roleid;
			int status;
		};
		std::vector<BattlePlayerEntry> players;

		bool RemovePlayer(int roleid)
		{
			for(std::vector<BattlePlayerEntry>::iterator it = players.begin(); it != players.end(); ++it) {
				if(it->roleid == roleid) {
					it = players.erase(it);
					return true;
				}
			}

			return false;
		}
	};
	
	typedef std::vector<ServerInfo> SERVER_LIST;
	typedef std::vector<int> CANDICATE_POOL;
	typedef std::map<int/*roleid*/, PlayerEntry> PLAYER_ENTRY_MAP;
	typedef std::map<int/*roleid*/, PlayerScore> PLAYER_SCORE_MAP;
	typedef std::map<int/*battle_id*/, BattleInfo> BATTLE_INFO_MAP;
	typedef std::vector<PlayerBonus> PLAYER_BONUS_LIST;
	typedef std::map<int/*userid*/,int/*timestamp*/> BLACK_LIST_MAP;
	typedef std::map<int/*userid*/,int/*timestamp*/> COOL_DOWN_MAP;
private:
	BATTLE_MAN_STAT _status;	//当前状态
	int _battle_index;	//当前战场索引,递增值
	int _start_time;	//活动当天开始时间，从0点计时的秒数
	int _end_time;		//活动当天结束时间，从0点计时的秒数
	int _clear_time;    //清空战场数据时间，从0点计时的秒数
	int _adjust_time;	//时间的修正值，用来调试(秒)
	int _single_battle_time; //一场战斗的时间
	int _single_battle_player;//战场的最大人数
	int _second_of_day;		//当前时间是从0点开始的多少秒,每次Update更新
	unsigned int _db_send_bonus_per_sec;
	unsigned char _open_days[WEEK_DAY_CNT];	//活动每周周几开启(0 当天不开启 1当天开启)
	int _bonus_item_id;		//活动奖励物品的id
	int _bonus_max_count;	//奖励物品的叠加数量上限
	int _bonus_proctype;	//物品的绑定类型
	int _battle_id_counter;
	SERVER_LIST _servers;
	CANDICATE_POOL _candicates;
	PLAYER_ENTRY_MAP _players;
	PLAYER_SCORE_MAP _player_scores;
	PLAYER_BONUS_LIST _player_bonus_list;
	BATTLE_INFO_MAP _battles;
	BLACK_LIST_MAP _black_list;
	COOL_DOWN_MAP _enter_cooldown;
private:
	TrickBattleMan(): _status(BATTLE_MAN_STAT_CLOSE), _battle_index(1), _start_time(0),_end_time(0), _clear_time(0), _adjust_time(0), _single_battle_time(0),
		_single_battle_player(0), _second_of_day(0), _db_send_bonus_per_sec(0), _bonus_item_id(0), _bonus_max_count(0), _bonus_proctype(0)
	{
		memset(_open_days, 0, sizeof(_open_days));
	}
	
	ServerInfo*	GetServerInfoByWorldTag(int world_tag);
	int GetCurBattleCount();
	int GetTime() const;
	//获取空闲battle_id
	inline int GetFreeBattleID() { return _battle_index++; }
	int GetBattleWorldTag();
	void Clear();
	bool StartBattle(BattleInfo& info, time_t now);
	bool HandlePreparedBattle(BattleInfo& battle, time_t now);
	//更新战场服务器状态信息
	void UpdateServerInfo(time_t nowtime);
	//更新战场副本信息
	void UpdateBattleInfo(time_t nowtime);
	//更新玩家信息
	void UpdateCandicates(time_t nowtime);
	void ServerChangeState(ServerInfo& server, SERVER_STAT new_status, int reason);
	void PlayerChangeState(PlayerEntry& player, PLAYER_STAT new_status, int reason);
	void NotifyPlayerPreEnter(int battleid, const std::vector<BattleInfo::BattlePlayerEntry>& players, int result);
	int HandleUnusualApply(const PlayerEntry& player);
	void PutPlayerInCandicatePool(int roleid);
	void SetPlayerReadyToBattle(int roleid, int battle_id);
	void RemovePlayerFromCandicatePool(int roleid);
	void RemovePlayerFromBattlePool(int roleid, int battle_id);
	bool RecruitPlayerFromCandicatesPool(std::vector<BattleInfo::BattlePlayerEntry>& player_list, int need_count);
	void ReturnPlayerToCandicatesPool(int roleid);
	void ReturnPlayerListToCandicatesPool(std::vector<BattleInfo::BattlePlayerEntry>& player_list);
	void CalcBonus();
	void SendBonus();
	void DBSendBattleBonus(int roleid, int player_bonus);

public:
	static TrickBattleMan* GetInstance() 
	{
		static TrickBattleMan instance;
		return &instance; 
	}

	bool Initialize();	
	bool Update();
	//战场副本gs发送注册消息
	void RegisterServerInfo(int world_tag, int server_id);
	//gs断开连接，在函数里检测是否战场
	void DisableServerInfo(int world_tag);
	//玩家报名参加战场
	void PlayerApply(int roleid, int sid);
	//战场开启之后gs发送返回的回调
	void OnBattleStart(int retcode, int battleid, int world_tag);
	void OnPlayerPreEnter(int battle_id, int roleid);
	void OnBattleEnd(int battle_id, int world_tag, const TrickBattlePlayerScoreInfoVector& player_score_list);
	//玩家成功进入战场
	void PlayerEnterBattle(int roleid, int battle_id, int world_tag);
	//玩家离开战场，包含下线
	void PlayerLeaveBattle(int roleid, int battle_id, int world_tag);
	void OnPlayerLogout(int roleid,int userid);
	void OnGsCheckPlayerReady(int roleid, int check_result);
	void OnPlayerReadyToBattle(int roleid, int result);
};

}

#endif
