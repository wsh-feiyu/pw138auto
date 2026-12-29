
#ifndef __GNET_TRADECONFIRM_HPP
#define __GNET_TRADECONFIRM_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gdeliveryserver.hpp"
#include "trade.h"
#include "tradeconfirm_re.hpp"
#include "tradesave.hrp"
#include "gamedbclient.hpp"
#include "gtradeend.hpp"
#include "mapuser.h"
namespace GNET
{

class TradeConfirm : public GNET::Protocol
{
	#include "tradeconfirm"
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
					dsm->Send(pinfo->sid,TradeConfirm_Re(retcode,tid,roleid,id->roleid,id->localsid));
			}
		}
	}
	bool Write2DB(GNET::Transaction* t,bool& blNeedSave)
	{
		/* write to DB */
		TradeSaveArg arg(t->GetAlice()->roleid,t->GetBob()->roleid);
		t->GetExchgResult(*((std::vector<Goods>*)(&arg.goods1.GetVector())),&arg.money1,*((std::vector<Goods>*)(&arg.goods2.GetVector())),&arg.money2,blNeedSave);
		if (!blNeedSave) return false;
		Log::formatlog("trade_debug","tradeconfirm:Send Trade Result to DB. (%d)'s exchg_obj.size=%d, money=%d, (%d)'s exchg_obj.size=%d,money=%d,tid=%d\n",t->GetAlice()->roleid,arg.goods1.size(),arg.money1,t->GetBob()->roleid,arg.goods2.size(),arg.money2,t->GetTid());
		TradeSave* rpc = (TradeSave*) Rpc::Call(RPC_TRADESAVE,&arg);
		rpc->tid=tid;
		rpc->cause=PROTOCOL_TRADECONFIRM;
		rpc->cause_param = roleid;
		return GameDBClient::GetInstance()->SendProtocol(rpc);
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		GNET::Transaction* t=GNET::Transaction::GetTransaction(tid);
		if (t == NULL) return;
		int retcode=t->Confirm(Trader::id_t(dsm->zoneid,roleid));
		if (retcode != ERR_TRADE_DONE && retcode != ERR_TRADE_HALFDONE) 
		{
			Log::log(LOG_ERR,"gdelivery::tradeconfirm: confirm error, A:%d,B:%d,retcode=%d,tid=%d\n",
					t->GetAlice()->roleid,t->GetBob()->roleid,retcode,tid);
			//manager->Send(sid,TradeConfirm_Re(retcode,roleid,tid,roleid,localsid));
			SendResult(t,retcode);
			if (retcode==ERR_TRADE_SPACE) t->Destroy();
		}	
		if (retcode == ERR_TRADE_HALFDONE)
		{
			//manager->Send(sid,TradeConfirm_Re(retcode,tid,roleid,localsid));
			SendResult(t,retcode);
			Log::formatlog("trade_debug","tradeconfirm: <***** Trade half done! *****>. A=%d,B=%d,tid=%d\n",
					t->GetAlice()->roleid,t->GetBob()->roleid,tid);
		}
		if (retcode == ERR_TRADE_DONE)
		{
			/* write to DB  */
			bool blNeedSave=true;
			if (!Write2DB(t,blNeedSave))
			{
				if (blNeedSave)
					SendResult(t,ERR_TRADE_DB_FAILURE);
				else
					SendResult(t,ERR_SUCCESS);
				t->Destroy();
			}
		}
	}
};

};

#endif
