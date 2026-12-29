#ifndef __ONLINEGAME_GS_PUBLICQUEST_H__
#define __ONLINEGAME_GS_PUBLICQUEST_H__

#include <amemory.h>
#include <vector.h>
#include <hashmap.h>
#include <map>

//公共任务,由于任务进度使用了全局变量，所以只能在BIG_WORLD中使用
#define 	PQ_COMMONVALUE_NOTIFY_INTERVAL	5	//公共任务相关的全局变量5秒钟广播一次
#define		PQ_RANKS_SORT_INTERVAL 		60	//排行榜60秒排序一次	
#define		PQ_RANKS_NOTIFY_CLIENT		20	//将排行榜的前20名通知给客户端

class public_quest
{
public:
	enum
	{
		PQ_STATE_INVALID = -1,
		PQ_STATE_INITIALED,		//pq任务初始化完毕
		PQ_STATE_RUNNING,		//pq任务正在进行
		PQ_STATE_FINISHED,		//pq任务已经完成等待玩家领取奖励
	};

	struct player_pq_info
	{
		int roleid;
		int link_id;
		int link_sid;
		bool is_active;
		int race;	//职业加性别
		int level;	//等级
		int score;	//贡献值
		int cls_place;//在职业中的排名
		int all_place;//总排名
		int rand;	//-1代表未随机
	};

	typedef abase::hash_map<int /*roleid*/,struct player_pq_info*,abase::_hash_function,abase::fast_alloc<> > SCORE_MAP;
	typedef std::multimap<int /*score*/,struct player_pq_info*> CLS_RANKS;
	typedef abase::vector<CLS_RANKS,abase::fast_alloc<> > CLS_RANKS_LIST;

public:
	public_quest():_lock(0),_pq_state(PQ_STATE_INVALID),_heartbeat_counter(0),
				_task_id(0),_first_child_task_id(0),_cur_child_task_id(0),
				_cur_task_stamp(0),_score_changed(false),_no_change_rank(false),
				_ranks(USER_CLASS_COUNT+1,CLS_RANKS())
				{
				}
	~public_quest();
	void Init(int task_id, int child_task_id, int *common_value, int size);		//初始化任务
	void Heartbeat(int tick);													
	bool SetStart(int * common_value, int size, bool no_change_rank);			//任务开始
	bool SetFinish();															//任务结束
	bool SetNextChildTask(int child_task_id,int * common_value, int size, bool nochange_rank);	//得到下一个任务
	bool SetRandContrib(int fixed_contrib,int max_rand_contrib,int lowest_contrib);	//设置贡献度（随机）
	int GetState(); //得到当前pq任务状态
	int GetSubTask();//得到当前子任务
	int GetTaskStamp();//得到当前任务的时间戳
	int GetContrib(int roleid);//得到某角色的贡献值
	
	int GetAllPlace(int roleid);//得到某角色的总排名
	int GetClsPlace(int roleid);//得到某角色的职业排名

	bool AddPlayer(int roleid); //新角色加入pq任务
	bool RemovePlayer(int roleid);//移除角色
	bool UpdatePlayerContrib(int roleid, int inc_contrib);//更新某玩家的贡献值
	bool ClearPlayerContrib();//清空贡献值

	void EnterWorldInit(int roleid); //角色进入世界的处理
	void LeaveWorld(int roleid); //角色离开世界的处理

private:
	void RestartClear(); //清空

	void SortRanks(); //排序
	void BroadcastRanks();//广播排行榜数据
	void BroadcastInfo();//广播玩家的具体数据
	void BroadcastCommonvalue();//广播全局变量

	void SendRanks(int link_id,int roleid,int link_sid);
	void SendInfo(int link_id,int roleid,int link_sid,int score,int cls_place,int all_place);
	void SendEmptyInfo(int link_id,int roleid,int link_sid);
	void SendCommonvalue(int link_id,int roleid,int link_sid);

protected:
	int _lock;

	int _pq_state;
	int _heartbeat_counter;

	int _task_id;
	int _first_child_task_id;
	int _cur_child_task_id;
	int _cur_task_stamp;
	std::map<int,int> _common_value;

	bool _score_changed;
	bool _no_change_rank;
	SCORE_MAP _score;
	//_ranks[0,USER_CLASS_COUNT - 1]是各职业的排行榜
	//_ranks[USER_CLASS_COUNT]是总排行榜
	CLS_RANKS_LIST _ranks;
};

class public_quest_manager
{
public:
	typedef abase::hash_map<int /*task_id*/,public_quest*,abase::_hash_function,abase::fast_alloc<> > PUBLIC_QUEST_MAP;

public:
	public_quest_manager():_lock_map(0) {}
	~public_quest_manager();

//以下都是提供给任务的接口
	void Heartbeat(int tick);
	
	bool InitAddQuest(int task_id,int child_task_id,int* common_value,int size);
	bool QuestSetStart(int task_id,int* common_value,int size,bool no_change_rank);
	bool QuestSetFinish(int task_id);
	bool QuestSetNextChildTask(int task_id,int child_task_id,int* common_value,int size,bool no_change_rank);
	bool QuestSetRandContrib(int task_id,int fixed_contrib,int max_rand_contrib,int lowest_contrib);
	
	int GetQuestState(int task_id);
	int GetCurSubTask(int task_id);
	int GetCurTaskStamp(int task_id);
	int GetCurContrib(int task_id,int role_id);
	int GetCurAllPlace(int task_id,int role_id);
	int GetCurClsPlace(int task_id,int role_id);

	bool QuestAddPlayer(int task_id,int role_id);
	bool QuestRemovePlayer(int task_id,int role_id);
	bool QuestUpdatePlayerContrib(int task_id,int role_id,int inc_contrib);

	void QuestEnterWorldInit(int task_id,int role_id);
	void QuestLeaveWorld(int task_id,int role_id);

private:
	public_quest * GetPublicQuest(int task_id);

protected:
	int _lock_map;
	PUBLIC_QUEST_MAP _pq_map;
};

#endif
