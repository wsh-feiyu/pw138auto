#ifndef __GNET_QUESTIONMANAGER_HPP
#define __GNET_QUESTIONMANAGER_HPP

#include <map>
#include <vector>
#include <list>
#include <set>
#include "octets.h"
#include "xmlconfig.h"


namespace GNET
{

class  UserSessionData;

class QuestionManager
{

	struct Question
	{
		Octets question;
		std::vector<std::pair<Octets, bool> > answers;
	};

	struct Config
	{
		int enable;
		int reload;
		int shuffle;
		int timeout;
		int from;
		int updateinterval;
		int reward;
		int acctimes;
		int accwindow;
		int accpunish;
		Config() : enable(1), reload(0), shuffle(0), timeout(600), from(0), updateinterval(60),reward(0)
						,acctimes(0), accwindow(0), accpunish(0){ }
	};


	typedef std::vector<Question> QuestionLibrary;

	static QuestionLibrary s_library;
	static Config s_config;

	static int tick;
	static int current_question;

	typedef std::map<int, std::multiset<time_t> > CheaterMap;
	static CheaterMap s_cheatermap;
	// 以上是全局数据
	
	// 以下是每个角色的数据
	int seq;		// 发出的序号			
	int res;		// 期望的返回值
	int timeleft;	// 剩余的时间		每秒递增
	int times;		// 第几次发出

	UserSessionData *m_pUser;

	bool QuestionLog();

public:

	static bool IsWorking();
	static bool LoadQuestions();
	static void SetCurrentQuestion(int i);

	static void OnUpdateConfig(const XmlConfig::Node *pRoot, bool bInit);
	static void UpdateQuesSeq();

	static void TriggerQuestion(int iRoleid);
	static void OnCheckRes(int iRoleid, int iSeq, int iRes);

	static bool MakeQuestion(std::vector<Octets> &questions, int &iRes);

	//
	//

	QuestionManager(UserSessionData *pUser = NULL);
	void OnTimer();
	void Clear(bool bStop);
	void Init();
	void CheckRes(int iSeq, int iRes);
	void SendQuestion(int _times = 1);
};

};

#endif
