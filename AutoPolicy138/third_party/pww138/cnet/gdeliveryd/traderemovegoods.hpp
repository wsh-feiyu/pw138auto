
#ifndef __GNET_TRADEREMOVEGOODS_HPP
#define __GNET_TRADEREMOVEGOODS_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "groleinventory"

#include "gdeliveryserver.hpp"
#include "trade.h"
#include "traderemovegoods_re.hpp"
#include "mapuser.h"
namespace GNET
{

class TradeRemoveGoods : public GNET::Protocol
{
	#include "traderemovegoods"
	void SendResult(GNET::Transaction* t,int retcode)
	{
		//send result to both traders
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
		for (int j=0;j<2;j++)
		{
			Trader::id_t* id;
			if (j==0) id=t->GetAlice();
			else id=t->GetBob();
			if (id!=NULL)
			{
				UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(id->roleid));
				if (NULL!=pinfo)
					dsm->Send(pinfo->sid,TradeRemoveGoods_Re(retcode,tid,roleid,id->roleid,id->localsid,goods,money));
			}
		}

	}

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		GNET::Transaction* t=GNET::Transaction::GetTransaction(tid);
		if (t == NULL) return;
		
		int retcode;
		Log::formatlog("trade_debug","traderemovegoods: roleid=%d,goods is (id=%d,pos=%d,count=%d,container_id=%d),money=%d,tid=%d\n",roleid,goods.id,goods.pos,goods.count,goods.container_id,money,tid);
		//if ((retcode=t->RemoveExchgObject(Trader::id_t(dsm->zoneid,roleid),Goods(goods.id,goods.pos,goods.count,goods.container_id),money))==ERR_SUCCESS)
		if ((retcode=t->RemoveExchgObject(Trader::id_t(dsm->zoneid,roleid),goods,money))==ERR_SUCCESS)
		{
			SendResult(t,retcode);
		}
		else
		{
			//send error to roleid who want to addgoods
			dsm->Send(sid,TradeRemoveGoods_Re(retcode,tid,roleid,roleid,localsid,goods,money));
		}
	}
};

};

#endif
