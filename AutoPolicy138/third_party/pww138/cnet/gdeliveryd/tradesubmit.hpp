
#ifndef __GNET_TRADESUBMIT_HPP
#define __GNET_TRADESUBMIT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "groleinventory"

#include "gdeliveryserver.hpp"
#include "trade.h"
#include "tradesubmit_re.hpp"
#include "mapuser.h"
namespace GNET
{

class TradeSubmit : public GNET::Protocol
{
	#include "tradesubmit"
	int problem_roleid;
	void display(GRoleInventoryVector& goodslist,unsigned int money,int roleid)
	{
		DEBUG_PRINT("TradeSubmit:roleid-%d Exchange Obj:\n",roleid);
		for (size_t i=0;i<goodslist.size();i++)
			DEBUG_PRINT("\tid=%3d  pos=%3d  count=%3d max_count=%3d property=%3d\n",goodslist[i].id,goodslist[i].pos,goodslist[i].count,goodslist[i].max_count,goodslist[i].data.size(),(char*)goodslist[i].data.begin());
		DEBUG_PRINT("\tmoney=%d\n",money);
	}

	void SendResult(GNET::Transaction* t,int retcode,GRoleInventoryVector& goodslist,unsigned int exchg_money)
	{
		//send result to both traders
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
		int _roleid;
		_roleid= (retcode== ERR_TRADE_SPACE) ? problem_roleid : roleid;
		for (int j=0;j<2;j++)
		{
			Trader::id_t* id;
			if (j==0) id=t->GetAlice();
			else id=t->GetBob();
			if (id!=NULL)
			{
				UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(id->roleid));
				if (NULL!=pinfo)
					dsm->Send(pinfo->sid,TradeSubmit_Re(retcode,tid,_roleid,id->roleid,id->localsid));
			}
		}

	}
	
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO

		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		GNET::Transaction* t=GNET::Transaction::GetTransaction(tid);
		if (t == NULL) return;

		//std::vector<Goods> goodslist;
		GRoleInventoryVector goodslist;
		unsigned int exchg_money;

		int retcode=t->Submit(Trader::id_t(dsm->zoneid,roleid),*((std::vector<Goods>*)&(goodslist.GetVector())),&exchg_money,&problem_roleid);
		Log::formatlog("trade_debug","tradesubmit,rid=%d,A:%d,B:%d,retcode=%d,tid=%d\n",roleid,
				t->GetAlice()->roleid,t->GetBob()->roleid,retcode,tid);
		if (retcode==ERR_TRADE_READY_HALF || retcode==ERR_TRADE_READY)
		{
			//display(goodslist,exchg_money,roleid);
			/*remove property from goods*/
			for (size_t i=0;i<goodslist.size(); goodslist[i].data=Octets(0), i++);
			SendResult(t,retcode,goodslist,exchg_money);
		}
		else
		{
			//send error to roleid who want to submit
			if (retcode == ERR_TRADE_SPACE)
			{
				Log::log(LOG_WARNING,"gdelivery::tradesubmit: failed. %d's inventory is spare of space. tid=%d.\n",problem_roleid,tid);
				SendResult(t,retcode,goodslist,exchg_money);
			}
			else	
				dsm->Send(sid,TradeSubmit_Re(retcode,tid,roleid,roleid,localsid));
		}
	}
};

};

#endif
