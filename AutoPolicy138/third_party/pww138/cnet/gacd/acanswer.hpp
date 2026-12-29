
#ifndef __GNET_ACANSWER_HPP
#define __GNET_ACANSWER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "questionmanager.hpp"

namespace GNET
{

/*

struct AnswerInfo
{
    int m_iRes;
    int m_iSeq;
    AnswerInfo(int res, int seq) : m_iRes(res), m_iSeq(seq) { }
    void operator() (UserSessionData *data)
	{
		data->CheckQuestionRes(iSeq, iRes);
	}
};
*/

class ACAnswer : public GNET::Protocol
{
	#include "acanswer"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		QuestionManager::OnCheckRes(roleid, seq, answer);
		/*
		if( !QuestionManager::IsWorking() ) return;
		AnswerInfo info(res, seq);
		UserDataManager::GetInstance()->VisitOnline(roleid, &info);
		*/
	}
};

};

#endif
