
#ifndef __GNET_GTRADEEND_HPP
#define __GNET_GTRADEEND_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "trade.h"
#include "gdeliveryserver.hpp"
#include "gproviderserver.hpp"
#include "tradeend.hpp"
#include "mapuser.h"
namespace GNET
{

class GTradeEnd : public GNET::Protocol
{
	#include "gtradeend"
	static void OnTransactionDestroy(unsigned int tid,bool bl_timeout,bool blModified1,bool blModified2)
	{
		DEBUG_PRINT("******Enter OnTransactionDestroy.... tid=%d,timeout=%d,AModified=%d,BModified=%d*******\n",tid,
				bl_timeout,blModified1,blModified2);
		GNET::Transaction* t=GNET::Transaction::GetTransaction(tid);
		if (t==NULL) return;	
		GProviderServer::GetInstance()->DispatchProtocol(t->gs_id,GTradeEnd(tid,t->GetAlice()->roleid,blModified1,t->GetBob()->roleid,blModified2));
		//Send TradeEnd to player
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
		for (int i=0;i<2;i++)
		{
			Trader::id_t* id=NULL;
			if (i==0) id=t->GetAlice();
			if (i==1) id=t->GetBob();
			if (id==NULL) continue;
			UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(id->roleid));
			if (NULL != pinfo && pinfo->roleid==id->roleid && pinfo->status == _STATUS_ONGAME)
				dsm->Send(pinfo->sid,TradeEnd(tid,bl_timeout ? _TRADE_END_TIMEOUT:_TRADE_END_NORMAL ,id->roleid,id->localsid));
		}
		PollIO::WakeUp();
		return;
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
