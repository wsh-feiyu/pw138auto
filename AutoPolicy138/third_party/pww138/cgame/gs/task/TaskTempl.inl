#ifndef _TASKTEMPL_INL_
#define _TASKTEMPL_INL_

// Process Part

#define MONSTER_PLAYER_LEVEL_MAX_DIFF 8

#ifdef _ELEMENTCLIENT
extern void TaskShowErrMessage(int nIndex);
#endif


inline bool ATaskTempl::IsAutoDeliver() const
{
	return m_bDeathTrig || m_bAutoDeliver;
}

inline unsigned long ATaskTempl::CheckBudget(ActiveTaskList* pList) const
{
	// 任务达到上限
	bool bReachLimit(false);
	if (m_bHidden)
		bReachLimit = pList->m_uTopHideTaskCount >= TASK_HIDDEN_COUNT;
	else if (m_bDisplayInTitleTaskUI)
		bReachLimit = bReachLimit || pList->m_uTitleTaskCount >= TASK_TITLE_TASK_COUNT;
	else bReachLimit = bReachLimit || pList->m_uTopShowTaskCount >= TASK_MAX_SIMULTANEOUS_COUT;

	if (bReachLimit)
		return TASK_PREREQU_FAIL_FULL;

	// Check Task List Empty Space
	if (pList->m_uUsedCount + m_uDepth > TASK_ACTIVE_LIST_MAX_LEN) return TASK_PREREQU_FAIL_NO_SPACE;

	// 是否已有相同任务
	if (pList->GetEntry(m_ID)) return TASK_PREREQU_FAIL_SAME_TASK;

	return 0;
}

inline unsigned long ATaskTempl::GetMemTaskByInfo(const task_team_member_info* pInfo) const
{
	if (!m_ulTeamMemsWanted) return m_ID; // 无成员要求则返回本身

	unsigned long i;

	for (i = 0; i < m_ulTeamMemsWanted; i++)
	{
		const TEAM_MEM_WANTED& tmw = m_TeamMemsWanted[i];

		if (!tmw.IsMeetBaseInfo(pInfo))
			continue;

		return tmw.m_ulTask == 0 ? m_ID : tmw.m_ulTask; // 成员任务为0则返回队长任务
	}

	return 0;
}

inline unsigned long _get_item_count(TaskInterface* pTask, unsigned long ulItemId, bool bCommon)
{
	return bCommon ? pTask->GetCommonItemCount(ulItemId) : pTask->GetTaskItemCount(ulItemId);
}

inline bool ATaskTempl::HasAllItemsWanted(TaskInterface* pTask) const
{
	if (m_ulGoldWanted && pTask->GetGoldNum() < m_ulGoldWanted)
		return false;

	unsigned long i = 0;

	for (; i < m_ulItemsWanted; i++)
	{
		const ITEM_WANTED& iw = m_ItemsWanted[i];
		unsigned long ulNum = _get_item_count(
			pTask,
			iw.m_ulItemTemplId,
			iw.m_bCommonItem);

		if (!ulNum || ulNum < iw.m_ulItemNum) return false;
	}

	return true;
}

inline bool ATaskTempl::HasAllMonsterWanted(TaskInterface* pTask, const ActiveTaskEntry* pEntry) const
{
	bool bHasOne = false;

	for (unsigned long i = 0; i < m_ulMonsterWanted; i++)
	{
		const MONSTER_WANTED& mw = m_MonsterWanted[i];

		if (mw.m_ulDropItemId)
		{
			unsigned long ulCount = _get_item_count(pTask, mw.m_ulDropItemId, mw.m_bDropCmnItem);
			if (ulCount < mw.m_ulDropItemCount) return false;
			if (ulCount) bHasOne = true;
		}
		else if (pEntry->m_wMonsterNum[i] < mw.m_ulMonsterNum)
			return false;
		else if (pEntry->m_wMonsterNum[i])
			bHasOne = true;
	}

	return bHasOne;
}

inline unsigned long ATaskTempl::HasAllTeamMemsWanted(TaskInterface* pTask, bool bStrict) const
{
	if (m_ulTeamMemsWanted)
	{
		unsigned long pMemEligibleNum[MAX_TEAM_MEM_WANTED];
		memset(pMemEligibleNum, 0, sizeof(pMemEligibleNum));

		const int nMemNum = pTask->GetTeamMemberNum();
		int i;
		unsigned long j;
		task_team_member_info MemInfo;

		std::set<unsigned long> setOccupation;
		pTask->GetTeamMemberInfo(0,&MemInfo);
		setOccupation.insert(MemInfo.m_ulOccupation);

		float pos[3];
		unsigned long ulWorldId = pTask->GetPos(pos);

		// 检查基本信息
		for (i = 1; i < nMemNum; i++) // 跳过队长
		{
			pTask->GetTeamMemberInfo(i, &MemInfo);
			setOccupation.insert(MemInfo.m_ulOccupation);

#ifndef	_TASK_CLIENT
			if (m_bRcvChckMem)
			{
				if (ulWorldId != MemInfo.m_ulWorldId)
					return TASK_PREREQU_FAIL_OUTOF_DIST;

				float x = pos[0] - MemInfo.m_Pos[0];
				float y = pos[1] - MemInfo.m_Pos[1];
				float z = pos[2] - MemInfo.m_Pos[2];
				float fDist = x * x + y * y + z * z;

				if (fDist > m_fRcvMemDist)
					return TASK_PREREQU_FAIL_OUTOF_DIST;
			}
#endif

			for (j = 0; j < m_ulTeamMemsWanted; j++)
			{
				if (m_TeamMemsWanted[j].IsMeetBaseInfo(&MemInfo))
				{
					pMemEligibleNum[j]++;
					break;
				}
			}

			if (bStrict && j == m_ulTeamMemsWanted) return TASK_PREREQU_FAIL_ILLEGAL_MEM;
		}

		//组队任务中不能有相同的职业
		if (m_bDistinguishedOcc)
		{
			if (setOccupation.size() != static_cast<unsigned int>(nMemNum))
			{
				return TASK_PREREQU_FAIL_ILLEGAL_MEM;
			}
		}

		// 检查人数
		for (j = 0; j < m_ulTeamMemsWanted; j++)
			if (!m_TeamMemsWanted[j].IsMeetCount(pMemEligibleNum[j]))
				return TASK_PREREQU_FAIL_ILLEGAL_MEM;
	}
#ifndef	_TASK_CLIENT
	else if (m_bRcvChckMem)
	{
		const int nMemNum = pTask->GetTeamMemberNum();
		int i;
		float pos[3], MemPos[3];
		unsigned long ulWorldId = pTask->GetPos(pos);

		for (i = 1; i < nMemNum; i++)
		{
			if (pTask->GetTeamMemberPos(i, MemPos) != ulWorldId)
				return TASK_PREREQU_FAIL_OUTOF_DIST;

			float x = pos[0] - MemPos[0];
			float y = pos[1] - MemPos[1];
			float z = pos[2] - MemPos[2];
			float fDist = x * x + y * y + z * z;

			if (fDist > m_fRcvMemDist) return TASK_PREREQU_FAIL_OUTOF_DIST;
		}
	}
#endif

	return 0;
}

inline bool ATaskTempl::CanFinishTask(
	TaskInterface* pTask,
	const ActiveTaskEntry* pEntry,
	unsigned long ulCurTime) const
{
	if (!pTask->IsDeliverLegal()) return false;
	if (pEntry->IsFinished()) return true;

	switch (m_enumMethod)
	{
	case enumTMCollectNumArticle:
		return HasAllItemsWanted(pTask);
	case enumTMWaitTime:
		return pEntry->m_ulTaskTime + m_ulWaitTime < ulCurTime;
	case enumTMTalkToNPC:
		return true;
	case enumTMGlobalValOK:
		return (CheckGlobalKeyValue(pTask, true) == 0);
	case enumTMStatefulPacket:
		return pTask->GetTaskCondition() == m_iStatefulPacketWanted;
	case enumTMSimpleClientTask:
		return pTask->CheckSimpleTaskFinshConditon(m_ID);
	}

	return false;
}

inline unsigned long ATaskTempl::CheckTeamTask(TaskInterface* pTask) const
{
	if (m_bTeamwork && m_bRcvByTeam) // 组队接收
	{
		if (!pTask->IsCaptain()) return TASK_PREREQU_FAIL_NOT_CAPTAIN;
		return HasAllTeamMemsWanted(pTask, true);
	}

	return 0;
}

inline unsigned long ATaskTempl::CheckMarriage(TaskInterface* pTask) const
{
	if (m_bMarriage)
	{
		if (pTask->IsMarried())
			return TASK_PREREQU_FAIL_ILLEGAL_MEM;

		if (!pTask->IsInTeam())
			return TASK_PREREQU_FAIL_ILLEGAL_MEM;

		if (pTask->GetTeamMemberNum() != 2)
			return TASK_PREREQU_FAIL_ILLEGAL_MEM;

		task_team_member_info m1, m2;
		pTask->GetTeamMemberInfo(0, &m1);
		pTask->GetTeamMemberInfo(1, &m2);

		if (m1.m_bMale == m2.m_bMale)
			return TASK_PREREQU_FAIL_ILLEGAL_MEM;
	}

	return 0;
}

inline unsigned long ATaskTempl::CheckInZone(TaskInterface* pTask) const
{
	if (m_bDelvInZone)
	{
		float pos[3];
		unsigned long ulWorldId = pTask->GetPos(pos);

		if (ulWorldId != m_ulDelvWorld ||
		   !is_in_zone(
			m_DelvMinVert,
			m_DelvMaxVert,
			pos))
			return TASK_PREREQU_FAIL_NOT_IN_ZONE;
	}

	return 0;
}

inline unsigned long ATaskTempl::CheckGivenItems(TaskInterface* pTask) const
{
	if (m_ulGivenItems)
	{
		if (!pTask->IsDeliverLegal()) return TASK_PREREQU_FAIL_GIVEN_ITEM;

		if (m_ulGivenCmnCount && !pTask->CanDeliverCommonItem(m_ulGivenCmnCount)
		 || m_ulGivenTskCount && !pTask->CanDeliverTaskItem  (m_ulGivenTskCount))
			return TASK_PREREQU_FAIL_GIVEN_ITEM;
	}

	return 0;
}

inline bool _is_same_week(const tm* t1, const tm* t2, long l1, long l2)
{
	long d = abs(l1 - l2);

	if (d >= (7 * 24 * 3600))
		return false;

	int w1 = task_week_map[t1->tm_wday];
	int w2 = task_week_map[t2->tm_wday];

	if (w1 == w2)
		return d <= 24 * 3600;
	else if (w1 > w2)
		return l1 > l2;
	else
		return l1 < l2;
}

inline unsigned long ATaskTempl::CheckFnshLst(TaskInterface* pTask, unsigned long ulCurTime) const
{
	// 判断失败成功条件
	/*
	 *	!!!IMPORTANT, 成功或失败后不能重复的任务的种类不能超过TASK_FINISHED_LIST_MAX_LEN
	 */
	if (!m_bCanRedo || !m_bCanRedoAfterFailure)
	{
		FinishedTaskList* pFinished = (FinishedTaskList*)pTask->GetFinishedTaskList();
		int nRet = pFinished->SearchTask(m_ID);

		// 成功后不能接此任务，或失败后不能重新接此任务
		if (nRet == 0 && !m_bCanRedo || nRet == 1 && !m_bCanRedoAfterFailure)
			return TASK_PREREQU_FAIL_CANT_REDO;
	}

	return 0;
}

inline unsigned long ATaskTempl::CheckTimetable(unsigned long ulCurTime) const
{
	if (!m_ulTimetable) return 0;

	unsigned long i;

	for (i = 0; i < m_ulTimetable; i++)
		if (judge_time_date(&m_tmStart[i], &m_tmEnd[i], ulCurTime, (task_tm_type)m_tmType[i]))
			return 0;

	return TASK_PREREQU_FAIL_WRONG_TIME;
}

inline unsigned long ATaskTempl::CheckDeliverTime(TaskInterface* pTask, unsigned long ulCurTime) const
{
	if (m_lAvailFrequency == enumTAFNormal)
		return 0;
	
	TaskFinishTimeList* pTimeList = (TaskFinishTimeList*)pTask->GetFinishedTimeList();

	if (pTimeList->m_uCount >= TASK_FINISH_TIME_MAX_LEN)
		return TASK_PREREQU_FAIL_FULL;

	unsigned long ulTaskTime;
	if (m_bRoleTaskLimit)
	{
		if (pTimeList->SearchForFshCnt(m_ID,ulTaskTime) == 0)
		{
			return 0;
		}	
	}
	else
	{
		ulTaskTime = pTimeList->Search(m_ID);

		if (ulTaskTime == 0)
			return 0;
	}

	tm tmCur, tmTask;

#ifdef _TASK_CLIENT
	ulCurTime -= unsigned long(TaskInterface::GetTimeZoneBias() * 60);
	ulTaskTime -= unsigned long(TaskInterface::GetTimeZoneBias() * 60);

	if ((long)(ulCurTime) < 0)
		ulCurTime = 0;

	if ((long)(ulTaskTime) < 0)
		ulTaskTime = 0;

	tmCur = *gmtime((time_t*)&ulCurTime);
	tmTask = *gmtime((time_t*)&ulTaskTime);

#else
	tmCur = *localtime((time_t*)&ulCurTime);
	tmTask = *localtime((time_t*)&ulTaskTime);
#endif

	if (m_lAvailFrequency == enumTAFEachDay)
	{
		if (tmCur.tm_year == tmTask.tm_year
		 && tmCur.tm_yday == tmTask.tm_yday)
		{

			if(!m_bRoleTaskLimit)
				return TASK_PREREQU_FAIL_WRONG_TIME;
			else if (CheckDeliverCount(pTask))
				return TASK_PREREQU_FAIL_WRONG_TIME;
		}
		else if(m_bRoleTaskLimit)
		{
			pTimeList->ResetAt(m_ID);
		}
	}
	else if (m_lAvailFrequency == enumTAFEachWeek)
	{
		if (_is_same_week(&tmCur, &tmTask, ulCurTime, ulTaskTime))
		{
			if(!m_bRoleTaskLimit)
				return TASK_PREREQU_FAIL_WRONG_TIME;
			else if (CheckDeliverCount(pTask))
				return TASK_PREREQU_FAIL_WRONG_TIME;
		}
		else if(m_bRoleTaskLimit)
		{
			pTimeList->ResetAt(m_ID);
		}
	}
	else if (m_lAvailFrequency == enumTAFEachMonth)
	{
		if (tmCur.tm_year == tmTask.tm_year
		 && tmCur.tm_mon  == tmTask.tm_mon)
		{
			if(!m_bRoleTaskLimit)
				return TASK_PREREQU_FAIL_WRONG_TIME;
			else if (CheckDeliverCount(pTask))
				return TASK_PREREQU_FAIL_WRONG_TIME;
		}
		else if(m_bRoleTaskLimit)
		{
			pTimeList->ResetAt(m_ID);
		}
	}
	else if (m_lAvailFrequency == enumTAFEachYear)
	{
		if (tmCur.tm_year == tmTask.tm_year)
		{			
			if(!m_bRoleTaskLimit)
				return TASK_PREREQU_FAIL_WRONG_TIME;
			else if (CheckDeliverCount(pTask))
				return TASK_PREREQU_FAIL_WRONG_TIME;
		}
		else if(m_bRoleTaskLimit)
		{
			pTimeList->ResetAt(m_ID);
		}
	}
	else
		return TASK_PREREQU_FAIL_WRONG_TIME;

	return 0;
}

inline unsigned long ATaskTempl::CheckLevel(TaskInterface* pTask) const
{
	unsigned long ulLevel = pTask->GetPlayerLevel();

	if (m_ulPremise_Lev_Min && ulLevel < m_ulPremise_Lev_Min) return TASK_PREREQU_FAIL_BELOW_LEVEL;
	if (m_ulPremise_Lev_Max && ulLevel > m_ulPremise_Lev_Max) return TASK_PREREQU_FAIL_ABOVE_LEVEL;

	return 0;
}

inline unsigned long ATaskTempl::CheckRepu(TaskInterface* pTask) const
{
	if (m_ulPremise_Reputation && pTask->GetReputation() < m_ulPremise_Reputation) return TASK_PREREQU_FAIL_BELOW_REPU;
	return 0;
}

inline unsigned long ATaskTempl::CheckDeposit(TaskInterface* pTask) const
{
	if (m_ulPremise_Deposit && pTask->GetGoldNum() < m_ulPremise_Deposit) return TASK_PREREQU_FAIL_NO_DEPOSIT;
	return 0;
}

inline unsigned long ATaskTempl::CheckItems(TaskInterface* pTask) const
{
	unsigned long i = 0;

	for (; i < m_ulPremItems; i++)
	{
		const ITEM_WANTED& wi = m_PremItems[i];

		if (_get_item_count(pTask, wi.m_ulItemTemplId, wi.m_bCommonItem) < wi.m_ulItemNum)
			return TASK_PREREQU_FAIL_NO_ITEM;
	}

	return 0;
}

inline unsigned long ATaskTempl::CheckFaction(TaskInterface* pTask) const
{
	if (m_ulPremise_Faction && !pTask->IsInFaction(m_ulPremise_Faction)) return TASK_PREREQU_FAIL_NOT_IN_CLAN;
	return 0;
}

inline unsigned long ATaskTempl::CheckGender(TaskInterface* pTask) const
{
	bool bMale = pTask->IsMale();

	if (m_ulGender == TASK_GENDER_MALE && !bMale
	 || m_ulGender == TASK_GENDER_FEMALE && bMale)
		return TASK_PREREQU_FAIL_WRONG_GENDER;

	return 0;
}

inline unsigned long ATaskTempl::CheckOccupation(TaskInterface* pTask) const
{
	if (!m_ulOccupations) return 0;

	unsigned long i;
	unsigned long ulOccup = pTask->GetPlayerOccupation();

	for (i = 0; i < m_ulOccupations; i++)
		if (m_Occupations[i] == ulOccup)
			return 0;

	return TASK_PREREQU_FAIL_NOT_IN_OCCU;
}

inline unsigned long ATaskTempl::CheckPeriod(TaskInterface* pTask) const
{
	unsigned long cur = pTask->GetCurPeriod();

	// 当前修真级别大于或等于所需级别
	if (cur < m_ulPremise_Period) return TASK_PREREQU_FAIL_WRONG_PERIOD;

	// 0 - 19
	if (m_ulPremise_Period < 20)
		return 0;

	// 20 - 29
	if (m_ulPremise_Period < 30)
		return cur < 30 ? 0 : TASK_PREREQU_FAIL_WRONG_PERIOD;

	// 30 - 39
	if (m_ulPremise_Period < 40)
		return cur < 40 ? 0 : TASK_PREREQU_FAIL_WRONG_PERIOD;

	return TASK_PREREQU_FAIL_WRONG_PERIOD;
}

inline unsigned long ATaskTempl::CheckGM(TaskInterface* pTask) const
{
	return m_bGM ? (pTask->IsGM() ? 0 : TASK_PREREQU_FAIL_GM) : 0;
}

inline unsigned long ATaskTempl::CheckSpouse(TaskInterface* pTask) const
{
	if (m_bPremise_Spouse && !pTask->IsMarried())
		return TASK_PREREQU_FAIL_INDETERMINATE;

	return 0;
}

inline unsigned long ATaskTempl::CheckPreTask(TaskInterface* pTask) const
{
	unsigned long i;
	FinishedTaskList* pFinished = (FinishedTaskList*)pTask->GetFinishedTaskList();

	for (i = 0; i < m_ulPremise_Task_Count; i++)
		if (pFinished->SearchTask(m_ulPremise_Tasks[i]) != 0)
			return TASK_PREREQU_FAIL_PREV_TASK;

	return 0;
}

extern unsigned long _living_skill_ids[];

inline unsigned long ATaskTempl::CheckLivingSkill(TaskInterface* pTask) const
{
	unsigned long i;

	for (i = 0; i < MAX_LIVING_SKILLS; i++)
	{
		if (m_lSkillLev[i] == 0)
			continue;

		if (!pTask->HasLivingSkill(_living_skill_ids[i])
		  || pTask->GetLivingSkillLevel(_living_skill_ids[i]) < m_lSkillLev[i])
			return TASK_PREREQU_FAIL_LIVING_SKILL;
	}

	return 0;
}

inline bool _compare_key_value(TaskInterface* pTask, const COMPARE_KEY_VALUE& CompKeyVal)
{
	long lleftValue = CompKeyVal.lLeftNum;
	if (CompKeyVal.nLeftType == 0)
	{
		lleftValue = pTask->GetGlobalValue(CompKeyVal.lLeftNum);
	}
	
	long lRightValue = CompKeyVal.lRightNum;
	if (CompKeyVal.nRightType == 0)
	{
		lRightValue = pTask->GetGlobalValue(CompKeyVal.lRightNum);
	}
	
	switch(CompKeyVal.nCompOper)
	{
	case 0:
		{
			if (lleftValue > lRightValue)
				return true;
		}
		break;
	case 1:
		{
			if (lleftValue == lRightValue)
				return true;
		}
		break;
	case 2:
		{
			if (lleftValue < lRightValue)
				return true;
		}
		break;
	default:
		break;
	}
	
	return false;
}

inline unsigned long ATaskTempl::CheckGlobalKeyValue(TaskInterface* pTask, bool bFinCheck) const
{
	if (bFinCheck && !m_bFinNeedComp
		||!bFinCheck && !m_bPremNeedComp)
		return 0;
	
	
	bool bFlag1 = false;
	bool bFlag2 = false;
	
	if (bFinCheck)
	{
		bFlag1 = _compare_key_value(pTask, m_Fin1KeyValue);
		bFlag2 = _compare_key_value(pTask, m_Fin2KeyValue);	
		
		if (m_nFinExp1AndOrExp2 == 0 && (bFlag1 || bFlag2)  //或
			|| m_nFinExp1AndOrExp2 == 1 && (bFlag1 && bFlag2)) //与
			return 0;
	}
	else
	{		
		bFlag1 = _compare_key_value(pTask, m_Prem1KeyValue);
		bFlag2 = _compare_key_value(pTask, m_Prem2KeyValue);
		
		if (m_nPremExp1AndOrExp2 == 0 && (bFlag1 || bFlag2)  //或
			|| m_nPremExp1AndOrExp2 == 1 && (bFlag1 && bFlag2)) //与
			return 0;
	}		
	
	return TASK_PREREQU_FAIL_GLOBAL_KEYVAL;	
}

inline bool _compare_pq_key_value(const COMPARE_KEY_VALUE& CompKeyVal)
{
	long lleftValue = CompKeyVal.lLeftNum;
	if (CompKeyVal.nLeftType == 0)
	{
		lleftValue = PublicQuestInterface::QuestGetGlobalValue(CompKeyVal.lLeftNum);
	}
	
	long lRightValue = CompKeyVal.lRightNum;
	if (CompKeyVal.nRightType == 0)
	{
		lRightValue = PublicQuestInterface::QuestGetGlobalValue(CompKeyVal.lRightNum);
	}
	
	switch(CompKeyVal.nCompOper)
	{
	case 0:
		{
			if (lleftValue > lRightValue)
				return true;
		}
		break;
	case 1:
		{
			if (lleftValue == lRightValue)
				return true;
		}
		break;
	case 2:
		{
			if (lleftValue < lRightValue)
				return true;
		}
		break;
	default:
		break;
	}
	
	return false;
}

inline unsigned long ATaskTempl::CheckGlobalPQKeyValue(bool bFinCheck) const
{
	if (bFinCheck && !m_bFinNeedComp
		||!bFinCheck && !m_bPremNeedComp)
		return 0;
	
	
	bool bFlag1 = false;
	bool bFlag2 = false;
	
	if (bFinCheck)
	{
		bFlag1 = _compare_pq_key_value(m_Fin1KeyValue);
		bFlag2 = _compare_pq_key_value(m_Fin2KeyValue);	
		
		if (m_nFinExp1AndOrExp2 == 0 && (bFlag1 || bFlag2)  //或
			|| m_nFinExp1AndOrExp2 == 1 && (bFlag1 && bFlag2)) //与
			return 0;
	}
	else
	{		
		bFlag1 = _compare_pq_key_value(m_Prem1KeyValue);
		bFlag2 = _compare_pq_key_value(m_Prem2KeyValue);
		
		if (m_nPremExp1AndOrExp2 == 0 && (bFlag1 || bFlag2)  //或
			|| m_nPremExp1AndOrExp2 == 1 && (bFlag1 && bFlag2)) //与
			return 0;
	}		
	
	return TASK_PREREQU_FAIL_GLOBAL_KEYVAL;	
}

inline unsigned long ATaskTempl::CheckStatefulPacket(TaskInterface* pTask) const
{
	if (m_iPremStatefulPacketID == 0 || pTask->GetTaskCondition() == m_iPremStatefulPacketID)
	{
		return 0;
	}
	return TASK_PREREQU_FAIL_STATEFUL_PACKET;
}

inline unsigned long ATaskTempl::CheckDeliverCount(TaskInterface* pTask) const
{
	if (m_bRoleTaskLimit && m_lPeriodLimit)
	{
		TaskFinishTimeList* pFnshList = (TaskFinishTimeList*)pTask->GetFinishedTimeList();
		unsigned long ulTemp;
		unsigned long nRet = pFnshList->SearchForFshCnt(m_ID,ulTemp);

		if (nRet >= static_cast<unsigned long>(m_lPeriodLimit))
			return TASK_PREREQU_FAIL_MAX_ACC_CNT;
	}

	return 0;
}

inline unsigned long ATaskTempl::CheckIvtrEmptySlot(TaskInterface* pTask) const
{
	if (m_bCheckInventoryEmptySlot && pTask->GetInvEmptySlot() < m_iPremEmptySlotNum)
	{
		return TASK_PREREQU_FAIL_NOT_IVTRSLOTNUM;
	}
	
	return 0;
}
inline unsigned long ATaskTempl::CheckAlignment(TaskInterface* pTask) const
{
	if (m_bPremAlignment && pTask->GetAlignment() != m_uiPremAlignmentID)
	{
		return TASK_PREREQU_FAIL_NOCAMP;
	}

	return 0;
}

inline unsigned long ATaskTempl::CheckTitle(TaskInterface* pTask) const
{
	if (m_iPremTitleNumTotal) {
		int iNumRequired(m_iPremTitleNumTotal);
		if (m_iPremTitleNumRequired > 0 && m_iPremTitleNumRequired < m_iPremTitleNumTotal) 
			iNumRequired = m_iPremTitleNumRequired;
		int iTitleCount(0);
		for (unsigned long i = 0; i < m_iPremTitleNumTotal; ++i) {
			if (pTask->HaveGotTitle(m_PremTitles[i]))
				iTitleCount++;
		}
		if (iTitleCount < iNumRequired)
			return TASK_PREREQU_FAIL_TITLE;
	}

	if (m_Award_S->m_ulTitleNum) {
		for (unsigned long i = 0; i < m_Award_S->m_ulTitleNum; ++i) {
			if (pTask->HaveGotTitle(m_Award_S->m_pTitleAward[i].m_ulTitleID))
				return TASK_PREREQU_FAIL_TITLE;
		}
	}
	if (m_Award_F->m_ulTitleNum) {
		for (unsigned long i = 0; i < m_Award_F->m_ulTitleNum; ++i) {
			if (pTask->HaveGotTitle(m_Award_F->m_pTitleAward[i].m_ulTitleID))
				return TASK_PREREQU_FAIL_TITLE;
		}
	}

	return 0;
}

inline void ATaskTempl::CalcAwardItemsCount(
	TaskInterface* pTask,
	const AWARD_ITEMS_CAND* pAward,
	unsigned long& ulCmnCount,
	unsigned long& ulTskCount) const
{
	if (pAward->m_bRandChoose)
	{
		for (unsigned long i = 0; i < pAward->m_ulAwardItems; i++)
		{
			const ITEM_WANTED& iw = pAward->m_AwardItems[i];

			if (iw.m_fProb < 1.0f) continue;
			if (iw.m_bCommonItem) ulCmnCount++;
			else ulTskCount++;
		}

		ulCmnCount++;
		ulTskCount++;
	}
	else
	{
		ulCmnCount += pAward->m_ulAwardCmnItems;
		ulTskCount += pAward->m_ulAwardTskItems;
	}
}

inline bool ATaskTempl::CanAwardItems(TaskInterface* pTask, const AWARD_ITEMS_CAND* pAward) const
{
	unsigned long ulCmnCount = 0;
	unsigned long ulTskCount = 0;

	CalcAwardItemsCount(pTask, pAward, ulCmnCount, ulTskCount);
	return pTask->CanDeliverCommonItem(ulCmnCount) && pTask->CanDeliverTaskItem(ulTskCount);
}

inline void ATaskTempl::CalcAwardData(
	TaskInterface* pTask,
	AWARD_DATA* pAward,
	ActiveTaskEntry* pEntry,
	unsigned long ulTaskTime,
	unsigned long ulCurTime) const
{
	memset(pAward, 0, sizeof(AWARD_DATA));
	unsigned ulType = (pEntry->IsSuccess() ? m_ulAwardType_S : m_ulAwardType_F);

	switch (ulType)
	{
	case enumTATNormal:
	case enumTATEach:
		*pAward = (pEntry->IsSuccess() ? *m_Award_S : *m_Award_F);
		break;
	case enumTATRatio:
		CalcAwardDataByRatio(pAward, pEntry, ulTaskTime, ulCurTime);
		break;
	case enumTATItemCount:
		CalcAwardDataByItems(pTask, pAward, pEntry);
		break;
	default:
		assert(false);
		break;
	}
}

inline void ATaskTempl::CalcAwardDataByRatio(
	AWARD_DATA* pAward,
	ActiveTaskEntry* pEntry,
	unsigned long ulTaskTime,
	unsigned long ulCurTime) const
{
	if (!m_ulTimeLimit) return;

	const AWARD_RATIO_SCALE* p = (pEntry->IsSuccess() ? m_AwByRatio_S : m_AwByRatio_F);
	float ratio = (float)(ulCurTime - ulTaskTime) / m_ulTimeLimit;
	unsigned long i;

	for (i = 0; i < p->m_ulScales; i++)
	{
		if (ratio <= p->m_Ratios[i])
		{
			*pAward = p->m_Awards[i];
			return;
		}
	}
}

inline void ATaskTempl::CalcAwardDataByItems(
	TaskInterface* pTask,
	AWARD_DATA* pAward,
	ActiveTaskEntry* pEntry) const
{
	const AWARD_ITEMS_SCALE* p = (pEntry->IsSuccess() ? m_AwByItems_S : m_AwByItems_F);
	unsigned long ulCount = pTask->GetTaskItemCount(p->m_ulItemId), i;

	for (i = 0; i < p->m_ulScales; i++)
	{
		if (ulCount >= p->m_Counts[i])
		{
			*pAward = p->m_Awards[i];
			return;
		}
	}
}

inline unsigned long ATaskTempl::CalcAwardMulti(
	TaskInterface* pTask,
	ActiveTaskEntry* pEntry,
	unsigned long ulTaskTime,
	unsigned long ulCurTime) const
{
	unsigned ulType = (pEntry->IsSuccess() ? m_ulAwardType_S : m_ulAwardType_F);
	if (ulType != enumTATEach) return 1;

	if (m_enumMethod == enumTMCollectNumArticle)
	{
		unsigned long ulCount = 0, i;

		// 计算收集的物品数量
		for (i = 0; i < m_ulItemsWanted; i++)
		{
			ulCount += _get_item_count(
				pTask,
				m_ItemsWanted[i].m_ulItemTemplId,
				m_ItemsWanted[i].m_bCommonItem);
		}

		return ulCount;
	}
	else if (m_enumMethod == enumTMKillNumMonster)
	{
		unsigned long ulCount = 0;

		for (unsigned long i = 0; i < m_ulMonsterWanted; i++)
		{
			const MONSTER_WANTED& mw = m_MonsterWanted[i];

			if (mw.m_ulDropItemId)
				ulCount += _get_item_count(pTask, mw.m_ulDropItemId, mw.m_bDropCmnItem);
			else
				ulCount += pEntry->m_wMonsterNum[i];
		}

		return ulCount;
	}

	return 0;
}

#ifdef _TASK_CLIENT

inline void _notify_svr(TaskInterface* pTask, unsigned char uReason, unsigned short uTaskID)
{
	task_notify_base notify;
	notify.reason = uReason;
	notify.task = uTaskID;
	pTask->NotifyServer(&notify, sizeof(notify));
}

inline bool ATaskTempl::HasShowCond() const
{
	if (!m_bShowByDeposit
	|| !m_bShowByGender
	|| !m_bShowByItems
	|| !m_bShowByLev
	|| !m_bShowByOccup
	|| !m_bShowByPreTask
	|| !m_bShowByRepu
	|| !m_bShowByTeam
	|| !m_bShowByFaction
	|| !m_bShowByPeriod)
		return true;
	return false;
}

inline bool ATaskTempl::CanShowTask(TaskInterface* pTask) const
{
	unsigned long ulCurTime = TaskInterface::GetCurTime();

	if (m_pParent
	 || static_cast<ActiveTaskList*>(pTask->GetActiveTaskList())->GetEntry(GetID())
	 || CheckTimetable(TaskInterface::GetCurTime())
	 || CheckDeliverTime(pTask, ulCurTime)
	 || CheckFnshLst(pTask, ulCurTime)
	 || CheckMutexTask(pTask, ulCurTime)
	 || CheckLivingSkill(pTask)
	 || CheckSpecialAward(pTask)
	 || CheckGlobalKeyValue(pTask))
		return false;

	unsigned long ulRet;

	if (m_bShowByDeposit && CheckDeposit(pTask)) return false;
	if (m_bShowByGender && CheckGender(pTask)) return false;
	if (m_bShowByItems && CheckItems(pTask)) return false;
	ulRet = CheckLevel(pTask);
	if (ulRet == TASK_PREREQU_FAIL_ABOVE_LEVEL || (m_bShowByLev && ulRet)) return false;
	if (m_bShowByOccup && CheckOccupation(pTask)) return false;
	if (m_bShowByPreTask && CheckPreTask(pTask)) return false;
	if (m_bShowByRepu && CheckRepu(pTask)) return false;
	if (m_bShowByTeam && CheckTeamTask(pTask)) return false;
	if (m_bShowByFaction && CheckFaction(pTask)) return false;
	if (m_bShowByPeriod && CheckPeriod(pTask)) return false;
	return true;
}

inline void ATaskTempl::OnServerNotify(
	TaskInterface* pTask,
	ActiveTaskEntry* pEntry,
	const task_notify_base* pNotify,
	size_t sz) const
{
	unsigned long ulTime, ulCaptainTask;
	ActiveTaskList* pLst;
	const ATaskTempl* pSub;
	task_sub_tags sub_tags;
	memset(&sub_tags, 0, sizeof(sub_tags));
	unsigned long i;
	const svr_monster_killed* pKilled;
	const svr_treasure_map* pTreasure;

	switch (pNotify->reason)
	{
	case TASK_SVR_NOTIFY_TREASURE_MAP:
		if (m_enumMethod == enumTMReachTreasureZone)
		{
			pTreasure = static_cast<const svr_treasure_map*>(pNotify);
			pEntry->m_iUsefulData1 = pTreasure->treasure_index;
		}
		break;
	case TASK_SVR_NOTIFY_MONSTER_KILLED:
		if (sz != sizeof(svr_monster_killed)) break;
		if (m_enumMethod != enumTMKillNumMonster) break;

		pKilled = static_cast<const svr_monster_killed*>(pNotify);

		for (i = 0; i < m_ulMonsterWanted; i++)
		{
			const MONSTER_WANTED& mw = m_MonsterWanted[i];

			if (mw.m_ulMonsterTemplId == pKilled->monster_id)
			{
				pEntry->m_wMonsterNum[i] = pKilled->monster_num;
				break;
			}
		}

		break;
	case TASK_SVR_NOTIFY_NEW:
		if (!static_cast<const svr_new_task*>(pNotify)->valid_size(sz)) break;
		pLst = static_cast<ActiveTaskList*>(pTask->GetActiveTaskList());
		static_cast<const svr_new_task*>(pNotify)->get_data(
			ulTime,
			ulCaptainTask,
			sub_tags
			);

		if (sub_tags.sub_task)
		{
			pSub = GetConstSubById(sub_tags.sub_task);
			if (!pSub) break;
		}
		else
			pSub = NULL;

		if (CheckBudget(pLst)) break;

		DeliverTask(
			pTask,
			pLst,
			NULL,
			ulCaptainTask,
			*pTask->GetTaskMask(),
			ulTime,
			pSub,
			&sub_tags,
			NULL);

		if (m_lAvailFrequency != enumTAFNormal && !m_bRoleTaskLimit)
		{
			static_cast<TaskFinishTimeList*>(pTask->GetFinishedTimeList())->AddOrUpdate(
				m_ID,
				ulTime);
		}
		
		if (CanShowPrompt() && !m_bDisplayInTitleTaskUI) TaskInterface::ShowTaskMessage(m_ID, TASK_MSG_NEW);
		TaskInterface::UpdateTaskUI();
		if (m_bDisplayInTitleTaskUI)
			TaskInterface::UpdateTitleUI(m_ID);
		if ((m_enumMethod == enumTMSimpleClientTask) && m_uiEmotion)
			TaskInterface::PopEmotionUI(m_ID,m_uiEmotion,true);
		break;
	case TASK_SVR_NOTIFY_COMPLETE:
		if (!static_cast<const svr_task_complete*>(pNotify)->valid_size(sz)) break;
		static_cast<const svr_task_complete*>(pNotify)->get_data(
			ulTime,
			sub_tags
			);

		pEntry->m_uState = static_cast<const svr_task_complete*>(pNotify)->sub_tags.state;

		if (CanShowPrompt() && !m_bDisplayInTitleTaskUI) TaskInterface::ShowTaskMessage(
			m_ID,
			(pEntry->IsSuccess() && !pEntry->IsGiveUp()) ? TASK_MSG_SUCCESS : TASK_MSG_FAIL);

		RecursiveAward(
			pTask,
			static_cast<ActiveTaskList*>(pTask->GetActiveTaskList()),
			pEntry,
			ulTime,
			-1,
			&sub_tags);

		TaskInterface::UpdateTaskUI();
		if (m_bDisplayInTitleTaskUI)
			TaskInterface::UpdateTitleUI(m_ID);

		pTask->OnEmotionTaskComplete(m_ID);	
		if ((m_enumMethod == enumTMSimpleClientTask) && m_uiEmotion)
			TaskInterface::PopEmotionUI(m_ID,m_uiEmotion,false);
		break;
	case TASK_SVR_NOTIFY_GIVE_UP:
		pLst = static_cast<ActiveTaskList*>(pTask->GetActiveTaskList());
		pLst->ClearTask(pTask, pEntry, false);
		TaskInterface::UpdateTaskUI();
		if (m_bDisplayInTitleTaskUI) TaskInterface::UpdateTitleUI(m_ID);
		if ((m_enumMethod == enumTMSimpleClientTask) && m_uiEmotion)
			TaskInterface::PopEmotionUI(m_ID,m_uiEmotion,false);
		break;
	case TASK_SVR_NOTIFY_FINISHED:
		pEntry->SetFinished();
		break;
	default:
		assert(false);
	}
}

inline void ATaskTempl::GetGlobalTaskChar(TaskInterface* pTask, abase::vector<wchar_t*>& TaskCharArr) const
{
	for (int i=0; i<(int)m_ulTaskCharCnt; i++)
	{		
		wchar_t *pszNewchar = new wchar_t[TASK_AWARD_MAX_DISPLAY_CHAR_LEN];
		memset(pszNewchar, 0, sizeof(wchar_t)*TASK_AWARD_MAX_DISPLAY_CHAR_LEN);
		
		wchar_t *pSrc  = (wchar_t*)m_pTaskChar[i]; 
		wchar_t *pDest = NULL;	
		wchar_t pChar[2] = {0x0025, 0x0000}; //符号%
		int nPos = 0;
		
		do 
		{	
			pDest = wcsstr(pSrc, pChar);
			if (pDest)
			{
				nPos = (int)(pDest - pSrc);
				wcsncat(pszNewchar, pSrc, nPos);
				
				pDest++;
				int nVal = _wtoi(pDest);
				if (nVal) //获取引用的全局表达式行号
				{
					//计算全局表达式
					int nRet = (int)CalcOneGlobalExp(pTask, nVal-1);
					
					//转换成字符放入新字符串
					wchar_t szRet[10] = {0};
					_itow(nRet, szRet, 10);
					wcsncat(pszNewchar, szRet, 10);
					
					while(iswdigit(*pDest))
					{
						pDest++;
					}	
				}
				else
				{
					wcsncat(pszNewchar, pChar, 1);
				}
			}
			else	// 未找到全局变量表达式，则直接显示描述文字
			{	
				wcsncat(pszNewchar, pSrc, wcslen(pSrc));
			}
			
			pSrc = pDest;
			
		} while(pSrc != NULL);
		
		if (wcslen(pszNewchar))
		{			
			TaskCharArr.push_back(pszNewchar);
		}
		else
		{
			delete pszNewchar;
		}
	}
}
inline float ATaskTempl::CalcOneGlobalExp(TaskInterface*pTask, int nIndex) const
{
	TaskExpAnalyser Analyser;
	TaskExpressionArr ExpArrMulti;
	
	if (nIndex < 0 || nIndex >= (int)m_ulExpCnt)
	{
		return 0;
	}
	
	TASK_EXPRESSION *pExpArr = (TASK_EXPRESSION *)(m_pExpArr[nIndex]);	
	
	int i=0;
	while (pExpArr[i].type != -1)
	{
		ExpArrMulti.push_back(pExpArr[i]);
		i++;
	}
	
	float fRetValue = 0.0f;
	try
	{
		fRetValue = Analyser.Run(pTask, ExpArrMulti);
	}
	catch (char* szErr)
	{
		char log[1024];
		sprintf(log, "CalcOneGlobalExp, Expression run err: %s", szErr);
		TaskInterface::WriteLog(pTask->GetPlayerId(), m_ID, 0, log);
		
		return 0;
	}
	
	return fRetValue;
}

#else // Linux Part

inline const ATaskTempl* ATaskTempl::RandOneChild(TaskInterface* pTask, int& nSub) const
{
	if (!m_nSubCount)
		return NULL;

	nSub = static_cast<int>(pTask->UnitRand() * m_nSubCount);
	if (nSub >= m_nSubCount) nSub = m_nSubCount - 1;
	return GetSubByIndex(nSub);
}

inline void ATaskTempl::DeliverGivenItems(TaskInterface* pTask) const
{
	if (CheckGivenItems(pTask) != 0) return;
	unsigned long i;

	for (i = 0; i < m_ulGivenItems; i++)
	{
		const ITEM_WANTED& iw = m_GivenItems[i];

		if (iw.m_bCommonItem) pTask->DeliverCommonItem(iw.m_ulItemTemplId, iw.m_ulItemNum);
		else pTask->DeliverTaskItem(iw.m_ulItemTemplId, iw.m_ulItemNum);
	}
}

inline void ATaskTempl::TakeAwayGivenItems(TaskInterface* pTask) const
{
	unsigned long i, ulCount;

	for (i = 0; i < m_ulGivenItems; i++)
	{
		const ITEM_WANTED& wi = m_GivenItems[i];

		if (wi.m_bCommonItem)
		{
			ulCount = pTask->GetCommonItemCount(wi.m_ulItemTemplId);
			if (ulCount > wi.m_ulItemNum) ulCount = wi.m_ulItemNum;
			if (ulCount) pTask->TakeAwayCommonItem(wi.m_ulItemTemplId, ulCount);
		}
		else
		{
			ulCount = pTask->GetTaskItemCount(wi.m_ulItemTemplId);
			if (ulCount) pTask->TakeAwayTaskItem(wi.m_ulItemTemplId, ulCount);
		}
	}
}

inline void ATaskTempl::RemovePrerequisiteItem(TaskInterface* pTask) const
{
	unsigned long i;

	if (m_ulPremise_Deposit)
		pTask->TakeAwayGold(m_ulPremise_Deposit);

	for (i = 0; i < m_ulPremItems; i++)
	{
		const ITEM_WANTED& wi = m_PremItems[i];

		if (wi.m_ulItemTemplId && wi.m_ulItemNum)
			pTask->TakeAwayItem(wi.m_ulItemTemplId, wi.m_ulItemNum, wi.m_bCommonItem);
	}
}

inline void ATaskTempl::RemoveAcquiredItem(TaskInterface* pTask, bool bClearTask, bool bSuccess) const
{
	if (m_enumMethod == enumTMCollectNumArticle)
	{
		for (unsigned char i = 0; i < m_ulItemsWanted; i++)
		{
			const ITEM_WANTED& wi = m_ItemsWanted[i];
			unsigned long ulCount;

			if (wi.m_bCommonItem)
			{
				if (bClearTask) continue;
				ulCount = pTask->GetCommonItemCount(wi.m_ulItemTemplId);
				if (!ulCount) continue;
				if (wi.m_ulItemNum && ulCount > wi.m_ulItemNum) ulCount = wi.m_ulItemNum;
				pTask->TakeAwayCommonItem(wi.m_ulItemTemplId, ulCount);
			}
			else
			{
				ulCount = pTask->GetTaskItemCount(wi.m_ulItemTemplId);
				if (ulCount) pTask->TakeAwayTaskItem(wi.m_ulItemTemplId, ulCount);
			}
		}

		// 成功后把钱收走
		if (m_ulGoldWanted && !bClearTask && bSuccess)
		{
			unsigned long ulGold = pTask->GetGoldNum();
			if (ulGold > m_ulGoldWanted) ulGold = m_ulGoldWanted;
			pTask->TakeAwayGold(ulGold);
		}
	}
	else if (m_enumMethod == enumTMKillNumMonster)
	{
		for (unsigned long i = 0; i < m_ulMonsterWanted; i++)
		{
			const MONSTER_WANTED& mw = m_MonsterWanted[i];
			if (!mw.m_ulDropItemId) continue;

			unsigned long ulCount;

			if (mw.m_bDropCmnItem)
			{
				ulCount = pTask->GetCommonItemCount(mw.m_ulDropItemId);
				if (mw.m_ulDropItemCount && ulCount > mw.m_ulDropItemCount) ulCount = mw.m_ulDropItemCount;
				if (ulCount) pTask->TakeAwayCommonItem(mw.m_ulDropItemId, ulCount);
			}
			else
			{
				ulCount = pTask->GetTaskItemCount(mw.m_ulDropItemId);
				if (ulCount) pTask->TakeAwayTaskItem(mw.m_ulDropItemId, ulCount);
			}
		}
	}
}

inline void ATaskTempl::CheckMask()
{
	if (m_enumMethod == enumTMKillNumMonster)
		m_ulMask = TASK_MASK_KILL_MONSTER;
	else if (m_enumMethod == enumTMCollectNumArticle)
		m_ulMask = TASK_MASK_COLLECT_ITEM;
	else if (m_enumMethod == enumTMTalkToNPC)
		m_ulMask = TASK_MASK_TALK_TO_NPC;
	if(m_bPQSubTask)
		m_ulMask = TASK_MASK_KILL_PQ_MONSTER;
}

inline bool ATaskTempl::CheckKillMonster(
	TaskInterface* pTask,
	ActiveTaskList* pList,
	ActiveTaskEntry* pEntry,
	unsigned long ulTemplId,
	unsigned long ulLev,
	bool bTeam,
	float fRand) const
{
	if (m_enumMethod != enumTMKillNumMonster)
		return false;

	const ATaskTempl* pTempl = pEntry->GetTempl();
	if (bTeam != ((pTempl->m_bTeamwork || pTempl->GetTopTask()->m_bTeamwork) && pTask->IsInTeam()))
		return false;

	bool bRet = false;
	unsigned long ulPlayerLev = pTask->GetPlayerLevel();

	for (unsigned long i = 0; i < m_ulMonsterWanted; i++)
	{
		const MONSTER_WANTED& mw = m_MonsterWanted[i];

		if (mw.m_ulMonsterTemplId && mw.m_ulMonsterTemplId != ulTemplId)
			continue;

		if (mw.m_bKillerLev && ulPlayerLev > ulLev + MONSTER_PLAYER_LEVEL_MAX_DIFF)
			continue;

		if (mw.m_ulDropItemId)
		{
			if (!pTask->IsDeliverLegal())
				continue;

			unsigned long ulCount = _get_item_count(pTask, mw.m_ulDropItemId, mw.m_bDropCmnItem);

			if (mw.m_ulDropItemCount && ulCount >= mw.m_ulDropItemCount)
			{
				if (!pEntry->IsFinished() && HasAllMonsterWanted(pTask, pEntry))
				{
					OnSetFinished(pTask, pList, pEntry);
					return true;
				}

				continue;
			}

			bRet = true;

			if (mw.m_fDropProb < fRand)
			{
				fRand -= mw.m_fDropProb;
				continue;
			}

			if (mw.m_bDropCmnItem)
			{
				if (pTask->CanDeliverCommonItem(1))
					pTask->DeliverCommonItem(mw.m_ulDropItemId, 1);
			}
			else
			{
				if (pTask->CanDeliverTaskItem(1))
					pTask->DeliverTaskItem(mw.m_ulDropItemId, 1);
			}

			if (HasAllMonsterWanted(pTask, pEntry)) OnSetFinished(pTask, pList, pEntry);
			return true;
		}
		else
		{
			if (mw.m_ulMonsterNum && pEntry->m_wMonsterNum[i] >= mw.m_ulMonsterNum)
			{
				if (!pEntry->IsFinished() && HasAllMonsterWanted(pTask, pEntry))
				{
					OnSetFinished(pTask, pList, pEntry);
					return true;
				}

				continue;
			}

			pEntry->m_wMonsterNum[i]++;
			NotifyClient(pTask, pEntry, TASK_SVR_NOTIFY_MONSTER_KILLED, 0, i);

			if (HasAllMonsterWanted(pTask, pEntry)) OnSetFinished(pTask, pList, pEntry);
			return true;
		}
	}

	return bRet;
}

inline void ATaskTempl::CheckCollectItem(
	TaskInterface* pTask,
	ActiveTaskList* pList,
	ActiveTaskEntry* pEntry,
	bool bAtNPC,
	int nChoice) const
{
	if (m_pFirstChild || !HasAllItemsWanted(pTask)) return;

	if (bAtNPC || m_enumFinishType == enumTFTDirect)
	{
		pEntry->SetFinished();
		DeliverAward(pTask, pList, pEntry, nChoice);
	}
	else
		TaskInterface::WriteLog(pTask->GetPlayerId(), m_ID, 0, "CollectItem Must At NPC, Not Direct");
}

inline void ATaskTempl::CheckMonsterKilled(
	TaskInterface* pTask,
	ActiveTaskList* pList,
	ActiveTaskEntry* pEntry,
	bool bAtNPC,
	int nChoice) const
{
	if (!pEntry->IsFinished() || m_pFirstChild || !HasAllMonsterWanted(pTask, pEntry)) return;

	if (bAtNPC || m_enumFinishType == enumTFTDirect)
		DeliverAward(pTask, pList, pEntry, nChoice);
	else
		TaskInterface::WriteLog(pTask->GetPlayerId(), m_ID, 0, "Kill Monster Must At NPC, Not Direct");
}

inline void ATaskTempl::CheckMining(
	TaskInterface* pTask,
	ActiveTaskList* pList,
	ActiveTaskEntry* pEntry) const
{
	if (m_enumMethod != enumTMCollectNumArticle
	 ||	m_ulItemsWanted == 0
	 || !pTask->IsDeliverLegal())
		return;

	const ITEM_WANTED& iw = m_ItemsWanted[0];
	unsigned long ulNum = _get_item_count(pTask, iw.m_ulItemTemplId, iw.m_bCommonItem);

	if (iw.m_ulItemNum && ulNum >= iw.m_ulItemNum)
		return;

	bool bDeliver = false;

	if (iw.m_bCommonItem)
	{
		if (pTask->CanDeliverCommonItem(1))
		{
			pTask->DeliverCommonItem(iw.m_ulItemTemplId, 1);
			bDeliver = true;
		}
	}
	else
	{
		if (pTask->CanDeliverTaskItem(1))
		{
			pTask->DeliverTaskItem(iw.m_ulItemTemplId, 1);
			bDeliver = true;
		}
	}

	if (bDeliver)
	{
		char log[1024];
		sprintf(log, "DeliverMineItem: Item id = %d", iw.m_ulItemTemplId);
		TaskInterface::WriteKeyLog(pTask->GetPlayerId(), m_ID, 1, log);
	}

	if (HasAllItemsWanted(pTask)) OnSetFinished(pTask, pList, pEntry);
}

inline void ATaskTempl::CheckWaitTime(
	TaskInterface* pTask,
	ActiveTaskList* pList,
	ActiveTaskEntry* pEntry,
	unsigned long ulCurTime,
	bool bAtNPC,
	int nChoice) const
{
	if (m_pFirstChild || pEntry->m_ulTaskTime + m_ulWaitTime >= ulCurTime)
		return;

	if (bAtNPC || m_enumFinishType == enumTFTDirect)
	{
		pEntry->SetFinished();
		DeliverAward(pTask, pList, pEntry, nChoice);
	}
	else
		TaskInterface::WriteLog(pTask->GetPlayerId(), m_ID, 0, "WaitTime Must At NPC, Not Direct");
}

inline void ATaskTempl::GiveUpOneTask(
	TaskInterface* pTask,
	ActiveTaskList* pList,
	ActiveTaskEntry* pEntry,
	bool bForce) const
{
	if (m_pParent || !m_bCanGiveUp) return;
	pEntry->ClearSuccess();
	pEntry->SetGiveUp();
	OnSetFinished(pTask, pList, pEntry);
	TaskInterface::WriteLog(pTask->GetPlayerId(), m_ID, 1, "GiveUpTask");
	TaskInterface::WriteKeyLog(pTask->GetPlayerId(), m_ID, 1, "GiveUpTask");
}

inline void ATaskTempl::OnSetFinished(
	TaskInterface* pTask,
	ActiveTaskList* pList,
	ActiveTaskEntry* pEntry,
	bool bNotifyMem) const
{
	pEntry->SetFinished();

	if (!pEntry->IsSuccess())
	{
		if (pTask->GetTaskCondition() == m_iStatefulPacketID)
		{
			pTask->SetTaskFilter(0,0);
		}
	}

	// 通知客户端已完成
	NotifyClient(
		pTask,
		pEntry,
		TASK_SVR_NOTIFY_FINISHED,
		0);

	if(pEntry->GetTempl()->m_bPQTask)
		PublicQuestInterface::QuestRemovePlayer(pEntry->GetTempl()->m_ID, pTask->GetPlayerId());

	if (m_enumFinishType == enumTFTDirect || !pEntry->IsSuccess())
		DeliverAward(pTask, pList, pEntry, -1, bNotifyMem);
}

inline void ATaskTempl::NotifyClient(
	TaskInterface* pTask,
	const ActiveTaskEntry* pEntry,
	unsigned char uReason,
	unsigned long ulCurTime,
	unsigned long ulParam) const
{
	char log[1024];
	unsigned char buf[512];
	task_notify_base* pNotify = reinterpret_cast<task_notify_base*>(buf);
	size_t sz;

	pNotify->reason = uReason;
	pNotify->task = static_cast<unsigned short>(m_ID);
	bool bWriteLog = true;

	switch (uReason)
	{
	case TASK_SVR_NOTIFY_MONSTER_KILLED:
		static_cast<svr_monster_killed*>(pNotify)->monster_id = m_MonsterWanted[ulParam].m_ulMonsterTemplId;
		static_cast<svr_monster_killed*>(pNotify)->monster_num = pEntry->m_wMonsterNum[ulParam];
		sz = sizeof(svr_monster_killed);
		bWriteLog = false;
		break;
	case TASK_SVR_NOTIFY_NEW:
		static_cast<svr_new_task*>(pNotify)->set_data(
			ulCurTime,
			reinterpret_cast<unsigned long>(pEntry),
			*(reinterpret_cast<const task_sub_tags*>(ulParam))
			);
		sz = static_cast<svr_new_task*>(pNotify)->get_size();
		break;
	case TASK_SVR_NOTIFY_COMPLETE:
		static_cast<svr_task_complete*>(pNotify)->set_data(
			ulCurTime,
			*(reinterpret_cast<const task_sub_tags*>(ulParam))
			);
		sz = static_cast<svr_task_complete*>(pNotify)->get_size();
		break;
	case TASK_SVR_NOTIFY_GIVE_UP:
	case TASK_SVR_NOTIFY_FINISHED:
		sz = sizeof(task_notify_base);
		break;
	case TASK_SVR_NOTIFY_ERROR_CODE:
		static_cast<svr_task_err_code*>(pNotify)->err_code = ulParam;
		sz = sizeof(svr_task_err_code);
		break;
	default:
		sprintf(log, "NotifyClient, Unknown Reason = %d", uReason);
		TaskInterface::WriteLog(pTask->GetPlayerId(), m_ID, 0, log);
		return;
	}

	if (bWriteLog)
	{
		sprintf(log, "svr: Reason = %d, Param = 0x%x", uReason, ulParam);
		TaskInterface::WriteLog(pTask->GetPlayerId(), m_ID, 1, log);
	}

	assert(sz <= sizeof(buf));
	pTask->NotifyClient(buf, sz);
}

inline void TaskNotifyPlayer(
	TaskInterface* pTask,
	unsigned long ulPlayerId,
	unsigned long ulTaskId,
	unsigned char uReason,
	unsigned long ulParam = 0)
{
	task_player_notify notify;
	notify.reason = uReason;
	notify.task = static_cast<unsigned short>(ulTaskId);
	notify.param = ulParam;
	pTask->NotifyPlayer(ulPlayerId, &notify, sizeof(notify));
}

extern void TaskUpdateGlobalData(unsigned long ulTaskId, const unsigned char pData[TASK_GLOBAL_DATA_SIZE]);

inline void ATaskTempl::DeliverTeamMemTask(
	TaskInterface* pTask,
	TaskGlobalData* pGlobal,
	unsigned long ulCurTime) const
{
	const int nMemNum = pTask->GetTeamMemberNum();
	int i;

	for (i = 1; i < nMemNum; i++) // 跳过队长
	{
		TaskNotifyPlayer(
			pTask,
			pTask->GetTeamMemberId(i),
			m_ID,
			TASK_PLY_NOTIFY_NEW_MEM_TASK,
			true);
	}
}

inline unsigned long ATaskTempl::CalMultiByGlobalKeyValue(TaskInterface* pTask, const AWARD_DATA* pAward) const
{
	long lMulti = pAward->m_lNum;
	
	if (!pAward->m_bMulti)
		return 1;
	
	if (pAward->m_nNumType == 0)
	{
		lMulti = pTask->GetGlobalValue(pAward->m_lNum);
	}
	
	return lMulti;
}

inline bool ATaskTempl::HasGlobalData() const {	return m_ulMaxReceiver || m_ulPremise_Cotask; }

#endif

#endif
