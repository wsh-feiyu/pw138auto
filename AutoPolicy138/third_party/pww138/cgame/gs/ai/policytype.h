#ifndef _AI_POLICY_TYPE_H_
#define _AI_POLICY_TYPE_H_


#define OP_TEXT_LENGTH 256

//----------------------------------------------------------------------------------------
//Condition
//----------------------------------------------------------------------------------------

struct C_TIME_COME
{
	unsigned int uID;
};

struct C_HP_LESS
{
	float fPercent;
};


struct C_RANDOM
{
	float fProbability;
};

struct C_VAR
{
	int iID;
};

struct C_CONSTANT
{
	int iValue;
};

struct C_TIME_POINT
{
	unsigned int uHour;
	unsigned int uMinute;
};

//----------------------------------------------------------------------------------------
//Operation
//----------------------------------------------------------------------------------------

struct O_ATTACK_TYPE
{
	unsigned int uType;
};

struct O_USE_SKILL
{
	unsigned int uSkill; //技能
	unsigned int uLevel; //级别
};

struct O_TALK_TEXT
{
	unsigned int uSize;
	unsigned short* szData;
};

struct O_RUN_TRIGGER
{
	unsigned int uID;
};

struct O_STOP_TRIGGER
{
	unsigned int uID;
};

struct O_ACTIVE_TRIGGER
{
	unsigned int uID;
};

struct O_CREATE_TIMER
{
	unsigned int uID;
	unsigned int uPeriod;
	unsigned int uCounter;
};

struct O_KILL_TIMER
{
	unsigned int uID;
};

struct O_ACTIVE_CONTROLLER
{
	unsigned int uID;
	bool         bStop;//是否是停止激活
};

struct O_SET_GLOBAL
{
	int  iID;
	int  iValue;
	bool bIsValue;	//是否是把直附给全局变量或是把全局变量值给全局变量
};

struct O_REVISE_GLOBAL
{
	int  iID;
	int  iValue;
};

struct O_SUMMON_MONSTER
{
	int	  iMonsterID;//被召唤的怪物ID
	int	  iRange;//与目标的的距离(m)
	int   iLife; //消失延迟时间(秒) , 0表示无穷
	int   iDispearCondition;//是否随目标死亡而消失。该项目判断被召唤的怪物是否随目标或者召唤者消失
					//0，1，2，3共4个选择。0是不随任何死亡死亡，1是随召唤者死亡，2是随召唤目标死亡，3是召唤者和召唤目标任意一个死亡即死亡

	int   iPathID; //路径ID
	int	  iMonsterNum;//怪物数量
};

struct O_WALK_ALONG
{
	int iWorldID;
	int iPathID;
	int iPatrolType;
	int iSpeedType;
};

//----------------------------------------------------------------------------------------
//Target Occupation
//----------------------------------------------------------------------------------------
struct T_OCCUPATION
{
	unsigned int uBit;
};

#endif
