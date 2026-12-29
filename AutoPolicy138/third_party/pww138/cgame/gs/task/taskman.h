#ifndef __ONLINEGAME_GS_TASK_MAN_H__
#define __ONLINEGAME_GS_TASK_MAN_H__

#include "TaskServer.h"
class elementdataman;
bool InitQuestSystem(const char * filename,const char * filename2, elementdataman * pMan);
void PublicQuestRunTick();

struct gplayer;

class gplayer_imp;
class PlayerTaskInterface : public TaskInterface
{
gplayer_imp * _imp;
public:
	virtual unsigned long GetPlayerLevel();
	virtual void* GetActiveTaskList();
	virtual void* GetFinishedTaskList();
	virtual void* GetFinishedTimeList();
	virtual unsigned long* GetTaskMask();
	virtual void DeliverGold(unsigned long ulGoldNum);
	virtual void DeliverExperience(unsigned long ulExp);
	virtual void DeliverSP(unsigned long ulSP);
	virtual void DeliverReputation(unsigned long ulReputation);
//	virtual bool HasTaskItem(unsigned long ulTaskItem); 	//xxxxx
//	virtual bool HasCommonItem(unsigned long ulCommonItem); //xxxx
	virtual int GetTaskItemCount(unsigned long ulTaskItem);
	virtual int GetCommonItemCount(unsigned long ulCommonItem);
	virtual bool IsInFaction(unsigned long ulFactionId);
	virtual unsigned long GetGoldNum();
	virtual void TakeAwayGold(unsigned long ulNum);
	virtual void TakeAwayTaskItem(unsigned long ulTemplId, unsigned long ulNum);
	virtual void TakeAwayCommonItem(unsigned long ulTemplId, unsigned long ulNum);
	virtual unsigned long GetReputation();
	virtual unsigned long GetCurPeriod();
	virtual void SetCurPeriod(unsigned long per);
	virtual unsigned long GetPlayerId();
	virtual unsigned long GetPlayerRace();
	virtual unsigned long GetPlayerOccupation();
	virtual bool CanDeliverCommonItem(unsigned long ulItemTypes);
	virtual bool CanDeliverTaskItem(unsigned long ulItemTypes);
//	virtual bool CanDeliverCommonItem(unsigned long ulItem,unsigned long count);
//	virtual bool CanDeliverTaskItem(unsigned long ulItem,unsigned long count);
	virtual void DeliverCommonItem(unsigned long ulItem,unsigned long count);
	virtual void DeliverTaskItem(unsigned long ulItem,unsigned long count);
	virtual void NotifyClient(const void* pBuf, size_t sz);
	virtual float UnitRand();
	virtual bool HasLivingSkill(unsigned long ulSkill); 
	virtual long GetLivingSkillProficiency(unsigned long ulSkill);
	virtual long GetLivingSkillLevel(unsigned long ulSkill);
	virtual void SetNewRelayStation(unsigned long ulStationId);
	virtual void SetStorehouseSize(unsigned long ulSize);
	virtual void SetStorehouseSize2(unsigned long ulSize);
	virtual void SetInventorySize(unsigned long ulSize);
	virtual void SetFuryUpperLimit(unsigned long ulValue);
	virtual void TransportTo(unsigned long ulWorldId, const float pos[3], long lController);

	virtual int GetTeamMemberNum();
	virtual void NotifyPlayer(unsigned long ulPlayerId, const void* pBuf, size_t sz);
	virtual void GetTeamMemberInfo(int nIndex, task_team_member_info* pInfo);
	virtual bool IsDeliverLegal();
	virtual unsigned long GetTeamMemberId(int nIndex);
	virtual bool IsInTeam();
	virtual bool IsCaptain();
	virtual bool IsMale();
	virtual unsigned long GetPos(float pos[3]);
	virtual unsigned long GetTeamMemberPos(int nIndex, float pos[3]);
	virtual void GetSpecailAwardInfo(special_award* p);
	virtual void SetPetInventorySize(unsigned long ulSize);
	virtual bool IsGM();
	virtual void SetMonsterController(long id, bool bTrigger);

	virtual bool IsMarried();
	virtual void CheckTeamRelationship(int nReason);
	virtual void Divorce();

	virtual void SendMessage(unsigned long task_id, int channel, int param);
	virtual int SummonMonster(int mob_id, int count, int distance, int remain_time, bool die_with_self);
	virtual void OpenSkyrimStorage();

	//全局key/value
	virtual long GetGlobalValue(long lKey);
	virtual void PutGlobalValue(long lKey, long lValue);
	virtual void ModifyGlobalValue(long lKey, long lValue);

	virtual bool CastSkill(int skill_id, int skill_level);
	virtual int GetTaskCondition(); 
	virtual void SetTaskFilter(int value,int time);
	virtual int GetInvEmptySlot();
	virtual	int GetLastLoginTime(); 
	virtual void DeliverDiplomacy(unsigned long ulDiplomacy);
	virtual unsigned int GetAlignment();
	virtual void AssignAlignment(unsigned int ulCampID);
	
	// 称号相关
	virtual bool HaveGotTitle(unsigned long id_designation);
	virtual void DeliverTitle(unsigned long id_designation, long lPeriod = 0);
	virtual bool CheckRefine(unsigned long level_refine, unsigned long num_equips);

	virtual bool CheckTaskForbid(unsigned long task_id);
	virtual bool CheckSimpleTaskFinshConditon(unsigned long task_id) const { return true;}
public:
	PlayerTaskInterface(gplayer_imp * imp):_imp(imp)
	{}

};

struct PlayerTaskTeamInterface : public TaskTeamInterface
{
	int marriage_op;
	int couple[2];
	PlayerTaskTeamInterface()
	{
		marriage_op = 0;
		couple[0] =  couple[1] = 0;
	}

	virtual void SetMarriage(int nPlayer);

	void Execute(gplayer ** list, size_t count);
};

//加入成员的包装函数 ;
inline void Task_OnTeamAddMember(TaskInterface* pTask, int index)
{
	task_team_member_info info;
	pTask->GetTeamMemberInfo(index,&info);
	OnTeamAddMember(pTask,&info);
}

#endif

