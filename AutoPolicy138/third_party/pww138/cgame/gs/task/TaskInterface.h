#ifndef _TASKINTERFACE_H_
#define _TASKINTERFACE_H_

#include <stddef.h>
#include "vector.h"

#ifdef	WIN32
	#define _TASK_CLIENT
#endif

// Task Prerequisite Error Code
#define TASK_PREREQU_FAIL_INDETERMINATE	1
#define TASK_PREREQU_FAIL_NOT_ROOT		2
#define TASK_PREREQU_FAIL_SAME_TASK		3
#define TASK_PREREQU_FAIL_NO_SPACE		4
#define TASK_PREREQU_FAIL_FULL			5
#define TASK_PREREQU_FAIL_CANT_REDO		6
#define TASK_PREREQU_FAIL_BELOW_LEVEL	7
#define TASK_PREREQU_FAIL_ABOVE_LEVEL	8
#define TASK_PREREQU_FAIL_NO_ITEM		9
#define TASK_PREREQU_FAIL_BELOW_REPU	10
#define TASK_PREREQU_FAIL_NOT_IN_CLAN	11
#define TASK_PREREQU_FAIL_WRONG_GENDER	12
#define TASK_PREREQU_FAIL_NOT_IN_OCCU	13
#define TASK_PREREQU_FAIL_WRONG_PERIOD	14
#define TASK_PREREQU_FAIL_PREV_TASK		15
#define TASK_PREREQU_FAIL_MAX_RCV		16
#define TASK_PREREQU_FAIL_NO_DEPOSIT	17
#define TASK_PREREQU_FAIL_NO_TASK		18
#define TASK_PREREQU_FAIL_NOT_CAPTAIN	19
#define TASK_PREREQU_FAIL_ILLEGAL_MEM	20
#define TASK_PREREQU_FAIL_WRONG_TIME	21
#define TASK_PREREQU_FAIL_NO_SUCH_SUB	22
#define TASK_PREREQU_FAIL_MUTEX_TASK	23
#define TASK_PREREQU_FAIL_NOT_IN_ZONE	24
#define TASK_PREREQU_FAIL_WRONG_SUB		25
#define TASK_PREREQU_FAIL_OUTOF_DIST	26
#define TASK_PREREQU_FAIL_GIVEN_ITEM	27
#define TASK_PREREQU_FAIL_LIVING_SKILL	28
#define TASK_PREREQU_FAIL_SPECIAL_AWARD	29
#define	TASK_PREREQU_FAIL_GM			30
#define TASK_PREREQU_FAIL_GLOBAL_KEYVAL 31
#define TASK_PREREQU_FAIL_MAX_ACC_CNT	32
#define TASK_PREREQU_FAIL_ALREADY_HAS_PQ 33
#define TASK_PREREQU_FAIL_STATEFUL_PACKET 34
#define TASK_PREREQU_FAIL_NOT_IVTRSLOTNUM 35
#define TASK_PREREQU_FAIL_NOCAMP		36
#define TASK_PREREQU_FAIL_TITLE			37
#define TASK_PREREQU_FAIL_NO_GIFTCARD_TASK 38
#define TASK_PREREQU_FAIL_TASK_FORBID 39

#define TASK_AWARD_FAIL_GIVEN_ITEM		50
#define TASK_AWARD_FAIL_NEW_TASK		51

// Task messages
#define TASK_MSG_NEW					1
#define TASK_MSG_SUCCESS				2
#define TASK_MSG_FAIL					3

#define TASK_ACTIVE_LIST_HEADER_LEN		8
#define TASK_ACTIVE_LIST_MAX_LEN		125
#define TASK_FINISHED_LIST_MAX_LEN		2040
#define TASK_DATA_BUF_MAX_LEN			32
#define TASK_FINISH_TIME_MAX_LEN		1700
#define TASK_FINISH_COUNT_MAX_LEN		730

// 当前激活的任务列表缓冲区大小
#define TASK_ACTIVE_LIST_BUF_SIZE		(TASK_ACTIVE_LIST_MAX_LEN * TASK_DATA_BUF_MAX_LEN + TASK_ACTIVE_LIST_HEADER_LEN)
// 已完成的任务列表缓冲区大小
#define TASK_FINISHED_LIST_BUF_SIZE		4096
// 任务全局数据大小
#define TASK_GLOBAL_DATA_SIZE			256
// 任务完成时间
#define TASK_FINISH_TIME_LIST_BUF_SIZE	(TASK_FINISH_TIME_MAX_LEN * 14 + 2)//10240


// Masks
#define	TASK_MASK_KILL_MONSTER			0x00000001
#define TASK_MASK_COLLECT_ITEM			0x00000002
#define TASK_MASK_TALK_TO_NPC			0x00000004
#define TASK_MASK_REACH_SITE			0x00000008
#define TASK_MASK_ANSWER_QUESTION		0x00000010
#define TASK_MASK_TINY_GAME				0x00000020
#define TASK_MASK_KILL_PQ_MONSTER		0x00000040

#define MAX_MONSTER_WANTED				3	// 受ActiveTaskEntry大小限制，最大3
#define MAX_ITEM_WANTED					8
#define MAX_ITEM_AWARD					32
#define MAX_MONSTER_SUMMONED			32	// 最大召唤出的怪物数量

#define TASK_MSG_CHANNEL_LOCAL			0
#define TASK_MSG_CHANNEL_WORLD			1
#define TASK_MSG_CHANNEL_BROADCAST		9

#define TASK_TEAM_RELATION_MARRIAGE		1

struct task_team_member_info
{
	unsigned long	m_ulId;
	unsigned long	m_ulLevel;
	unsigned long	m_ulOccupation;
	bool			m_bMale;
	unsigned long	m_ulWorldId;
	float			m_Pos[3];
};

struct special_award
{
	unsigned long	id;
	unsigned long	param;
	unsigned long	special_mask;
};

#ifdef _TASK_CLIENT

struct Task_State_info
{
	unsigned long	m_ulTimeLimit;
	unsigned long	m_ulTimePassed;
	unsigned long	m_ulNPCToProtect;
	unsigned long	m_ulProtectTime;
	unsigned long	m_ulWaitTime;
	unsigned long	m_ulErrCode;

	struct
	{
		unsigned long	m_ulMonsterId;
		unsigned long	m_ulMonstersToKill;
		unsigned long	m_ulMonstersKilled;
	} m_MonsterWanted[MAX_MONSTER_WANTED];

	struct
	{
		unsigned long	m_ulItemId;
		unsigned long	m_ulItemsToGet;
		unsigned long	m_ulItemsGained;
		unsigned long	m_ulMonsterId;
	} m_ItemsWanted[MAX_ITEM_WANTED];

	abase::vector<wchar_t*> m_TaskCharArr;

	~Task_State_info() {
		size_t s = m_TaskCharArr.size();
		for (size_t i = 0; i < s; ++i)
			delete m_TaskCharArr[i];
	}
};

struct AWARD_DATA;

struct Task_Award_Preview
{
	unsigned long	m_ulGold;
	unsigned long	m_ulExp;
	unsigned long	m_ulSP;
	bool			m_bHasItem;
	bool			m_bItemKnown;
	unsigned long	m_ulItemTypes;
	unsigned long	m_ItemsId[MAX_ITEM_AWARD];
	unsigned long	m_ItemsNum[MAX_ITEM_AWARD];
};

#endif

#ifdef _TASK_CLIENT

	struct talk_proc;

#else

	struct TaskTeamInterface
	{
		virtual void SetMarriage(int nPlayer) = 0;
	};

#endif

struct TaskInterface
{
#ifdef _TASK_CLIENT
	enum
	{
		CMD_EMOTION_BINDBUDDY = 1024, //如果有其他非表情的动作，则依次为1025,1026....
		CMD_EMOTION_SITDOWN,	// 打坐
		CMD_JUMP_TRICKACTION,	// 跳起翻滚
		CMD_RUN_TRICKACTION,	// 跑动翻滚
	};
#endif
	virtual unsigned long GetPlayerLevel() = 0;
	virtual void* GetActiveTaskList() = 0;
	virtual void* GetFinishedTaskList() = 0;
	virtual void* GetFinishedTimeList() = 0;
	virtual unsigned long* GetTaskMask() = 0;
	virtual void DeliverGold(unsigned long ulGoldNum) = 0;
	virtual void DeliverExperience(unsigned long ulExp) = 0;
	virtual void DeliverSP(unsigned long ulSP) = 0;
	virtual void DeliverReputation(unsigned long ulReputation) = 0;
	virtual int GetTaskItemCount(unsigned long ulTaskItem) = 0;
	virtual int GetCommonItemCount(unsigned long ulCommonItem) = 0;
	virtual bool IsInFaction(unsigned long ulFactionId) = 0;
	virtual unsigned long GetGoldNum() = 0;
	virtual void TakeAwayGold(unsigned long ulNum) = 0;
	virtual void TakeAwayTaskItem(unsigned long ulTemplId, unsigned long ulNum) = 0;
	virtual void TakeAwayCommonItem(unsigned long ulTemplId, unsigned long ulNum) = 0;
	virtual unsigned long GetReputation() = 0;
	virtual unsigned long GetCurPeriod() = 0;
	virtual unsigned long GetPlayerId() = 0;
	virtual unsigned long GetPlayerRace() = 0;
	virtual unsigned long GetPlayerOccupation() = 0;
	virtual bool IsDeliverLegal() = 0;
	virtual bool CanDeliverCommonItem(unsigned long ulItemTypes) = 0;
	virtual bool CanDeliverTaskItem(unsigned long ulItemTypes) = 0;
	virtual void DeliverCommonItem(unsigned long ulItemId, unsigned long ulCount) = 0;
	virtual void DeliverTaskItem(unsigned long ulItemId, unsigned long ulCount) = 0;
	virtual unsigned long GetPos(float pos[3]) = 0;
	virtual bool HasLivingSkill(unsigned long ulSkill) = 0;
	virtual long GetLivingSkillLevel(unsigned long ulSkill) = 0;
	virtual long GetLivingSkillProficiency(unsigned long ulSkill) = 0;
	virtual void GetSpecailAwardInfo(special_award* p) = 0;
	virtual bool IsGM() = 0;

	virtual bool CastSkill(int skill_id, int skill_level) = 0; // version 60

	virtual int GetTaskCondition() = 0;
	virtual void SetTaskFilter(int value, int time) = 0;
	virtual int GetInvEmptySlot() = 0;

	/* 组队任务信息*/
	virtual int GetTeamMemberNum() = 0;
	virtual void GetTeamMemberInfo(int nIndex, task_team_member_info* pInfo) = 0;
	virtual unsigned long GetTeamMemberId(int nIndex) = 0;
	virtual bool IsCaptain() = 0;
	virtual bool IsInTeam() = 0;
	virtual bool IsMale() = 0;
	virtual bool IsMarried() = 0;

	void InitActiveTaskList();
	unsigned long GetActLstDataSize();
	unsigned long GetFnshLstDataSize();
	unsigned long GetFnshTimeLstDataSize();
	bool CanDoMining(unsigned long ulTaskId);

	bool CheckVersion();

	// static funcs
	static unsigned long GetCurTime();
	static void WriteLog(int nPlayerId, int nTaskId, int nType, const char* szLog);
	static void WriteKeyLog(int nPlayerId, int nTaskId, int nType, const char* szLog);

	//全局key/value
	virtual long GetGlobalValue(long lKey) = 0;

	// 进入世界时检查PQ任务初始信息
	void CheckPQEnterWorldInit();

	virtual unsigned int GetAlignment() = 0;

	// 称号相关
	virtual bool HaveGotTitle(unsigned long id_title) = 0;
	virtual void DeliverTitle(unsigned long id_title, long lPeriod = 0) = 0;
	virtual bool CheckRefine(unsigned long level_refine, unsigned long num_equips) = 0;

	virtual bool CheckTaskForbid(unsigned long task_id) = 0; // 检查任务是否被屏蔽
	virtual bool CheckSimpleTaskFinshConditon(unsigned long task_id) const = 0; // 简单任务只客户端检查，服务器可直接 返回ture。

#ifdef _TASK_CLIENT
	static long m_tmFinishDlgShown;
	static void UpdateTaskUI();
	static void UpdateTitleUI(unsigned long ulTask);
	static void PopupTaskFinishDialog(unsigned long ulTaskId, const talk_proc* pTalk);
	static void ShowMessage(const wchar_t* szMsg);
	static void ShowTaskMessage(unsigned long ulTask, int reason);
	static long GetFinishDlgShowTime() { return m_tmFinishDlgShown; }
	static void SetFinishDlgShowTime(long t) { m_tmFinishDlgShown = t; }
	static int GetTimeZoneBias();

	void OnUIDialogEnd(unsigned long ulTask);
	virtual void NotifyServer(const void* pBuf, size_t sz) = 0;
	unsigned long GetTaskCount();
	unsigned long GetTaskId(unsigned long ulIndex);

	// 无返回-1
	int GetFirstSubTaskPosition(unsigned long ulParentTaskId);
	unsigned long GetNextSub(int& nPosition);
	unsigned long GetSubAt(int nPosition);

	unsigned long CanDeliverTask(unsigned long ulTaskId);
	bool CanShowTask(unsigned long ulTaskId);
	bool HasTask(unsigned long ulTaskId);
	bool CanFinishTask(unsigned long ulTaskId);
	void GiveUpTask(unsigned long ulTaskId);

	void GetTaskStateInfo(unsigned long ulTaskId, Task_State_info* pInfo, bool bActiveTask = true);
	bool GetAwardCandidates(unsigned long ulTaskId, AWARD_DATA* pAward);
	void GetTaskAwardPreview(unsigned long ulTaskId, Task_Award_Preview* p, bool bActiveTask = true);

	unsigned long GetTaskFinishedTime(unsigned long) { return 0; }
	virtual bool IsTitleDataReady() {return false;}

	static void PopEmotionUI(unsigned int task_id,unsigned int uiEmotion,bool bShow);
	virtual void OnEmotionTaskComplete(unsigned int task_id) = 0;

#else
	virtual void NotifyClient(const void* pBuf, size_t sz) = 0;
	virtual void NotifyPlayer(unsigned long ulPlayerId, const void* pBuf, size_t sz) = 0;
	virtual float UnitRand() = 0;
	virtual unsigned long GetTeamMemberPos(int nIndex, float pos[3]) = 0;
	virtual void SetCurPeriod(unsigned long ulPeriod) = 0;
	virtual void SetNewRelayStation(unsigned long ulStationId) = 0;
	virtual void SetStorehouseSize(unsigned long ulSize) = 0;
	virtual void SetStorehouseSize2(unsigned long ulSize) = 0;	// 星运仓库
	virtual void SetInventorySize(unsigned long lSize) = 0;
	virtual void SetFuryUpperLimit(unsigned long ulValue) = 0;
	virtual void TransportTo(unsigned long ulWorldId, const float pos[3], long lController) = 0;
	virtual void SetPetInventorySize(unsigned long ulSize) = 0;
	virtual void SetMonsterController(long id, bool bTrigger) = 0;
	virtual void CheckTeamRelationship(int nReason) = 0;
	virtual void Divorce() = 0;
	virtual void SendMessage(unsigned long task_id, int channel, int param) = 0;
	virtual int SummonMonster(int mob_id, int count, int distance, int remain_time, bool die_with_self) = 0;
	virtual void OpenSkyrimStorage() = 0;
	

	void PlayerLeaveScene();
	void PlayerLeaveWorld();
	void PQEnterWorldInit(unsigned long task_id);

	void BeforeSaveData();
	void TakeAwayItem(unsigned long ulTemplId, unsigned long ulNum, bool bCmnItem)
	{
		if (bCmnItem) TakeAwayCommonItem(ulTemplId, ulNum);
		else TakeAwayTaskItem(ulTemplId, ulNum);
	}
	void PlayerSwitchScene();

	bool OnCheckTeamRelationship(int nReason, TaskTeamInterface* pTeam);
	void OnCheckTeamRelationshipComplete(int nReason, TaskTeamInterface* pTeam);

	//全局key/value	
	virtual void PutGlobalValue(long lKey, long lValue) = 0;
	virtual void ModifyGlobalValue(long lKey, long lValue) = 0;

	virtual int GetLastLoginTime() = 0;

	virtual void DeliverDiplomacy(unsigned long ulDiplomacy) = 0;

	virtual void AssignAlignment(unsigned int uiCampID) = 0;
	virtual bool OnGiftCardTask(int type);

#endif
};

class PublicQuestInterface
{
public:
	PublicQuestInterface(){}
	
	static bool InitAddQuest(int task_id, int child_task_id, int* global_value, int size);
	
	//QuestSetStart：参数 bNotChangeRanking: true， 不更改玩家排名， false, 更改玩家排名。
	static bool QuestSetStart(int task_id, int* first_child_global_value, int size,bool bNotChangeRanking);		//	开始一个PQ任务
	static bool QuestSetFinish(int task_id);	//	PQ任务结束
	//QuestSetNextChildTask： 参数 bNotChangeRanking: true， 不更改玩家排名， false, 更改玩家排名。
	static bool QuestSetNextChildTask(int task_id,  int child_task_id, int* child_global_value, int size,bool bNotChangeRanking);
	
	static int GetCurSubTask(int task_id);		// 获取PQ任务的当前子任务id
	static int GetCurTaskStamp(int task_id);	// 获取PQ任务的时戳
	static int GetCurContrib(int task_id, int role_id);	// 获取PQ任务当前贡献度
	
	static int GetCurAllPlace(int task_id, int role_id);	// 获取当前总体排名
	static int GetCurClsPlace(int task_id, int role_id);	// 获取当前职业排名
	
	static bool QuestAddPlayer(int task_id, int role_id);
	static bool QuestRemovePlayer(int task_id, int role_id);
	static bool QuestUpdatePlayerContrib(int task_id, int roleid, int inc_contrib);
	
	static long QuestGetGlobalValue(long lKey);	// 获取PQ任务全局变量
	
	static void QuestEnterWorldInit(int task_id, int role_id); // 进入世界初始化link相关数据
	
	static bool QuestSetRandContrib(int task_id, int fixed_contrib, int max_rand_contrib, int lowest_contrib); // 设置PQ随机贡献度
	
	static void SetMonsterController(long ctrl_id, bool trigger);	// 设置怪物控制器
	
	static void QuestLeaveWorld(int task_id, int role_id);
};
#endif
