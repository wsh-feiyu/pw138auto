
#ifndef __GNET_AU2GAME_HPP
#define __GNET_AU2GAME_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "gproviderserver.hpp"
#include "touchpointcost_re.hpp"
#include "touchpointquery_re.hpp"
#include "auaddupmoneyquery_re.hpp"
#include "usegiftcard_re.hpp"
#include "gusegiftcard"

namespace GNET
{

class AU2Game : public GNET::Protocol
{
	#include "au2game"
	enum
	{
		USE_GIFT_CARD = 3,
		QUERY_TOUCH_POINT = 8,
		COST_TOUCH_POINT = 9,
		QUERY_ADDUP_MONEY = 12,
	};

	void SendResult(int gsid,Protocol& proto)
	{
		if(!GProviderServer::GetInstance()->DispatchProtocol(gsid,proto))
		{
			Log::log(LOG_ERR, "au2game, sendback to gs fail qtype=%d retcode=%d user%d gsid=%d",qtype,retcode,userid,gsid);
		}
	}

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		Log::log(LOG_DEBUG, "au2game, qtype=%d retcode=%d",qtype,retcode);
		// TODO
		UserInfo* ui = UserContainer::GetInstance().FindUser(userid);
		if (ui == NULL || ui->status != _STATUS_ONGAME)
		{
			Log::log(LOG_ERR, "au2game, qtype=%d retcode=%d find user%d fail",qtype,retcode,userid);
			return;
		}

		switch(qtype)
		{
			case QUERY_TOUCH_POINT:
				{
					int64_t income = 0,remain = 0;
					
					if(retcode == 0)
					{
						try
						{
							Marshal::OctetsStream(info) >> income >> remain;
						}
						catch(Marshal::Exception& e)
						{
							income = 0;
							remain = 0;
							Log::log(LOG_ERR, "au2game, qtype=QUERY_TOUCH_POINT,role%d failed to unmarshal info",ui->roleid);
						}

						TouchPointQuery_Re proto(ui->roleid,income,remain);
						SendResult(ui->gs_id,proto);
					}
					else
					{
							Log::log(LOG_ERR, "au2game, qtype=QUERY_TOUCH_POINT,role%d failed retcode%d",ui->roleid,retcode);
					}
				}
				break;
			case COST_TOUCH_POINT:
				{
					int64_t orderid = 0,income = 0, remain = 0;
					int cost = 0, roleid = 0;
					Octets context;
					
					try
					{
						Marshal::OctetsStream(info) >> orderid >> cost >> context >> income >> remain;
						Marshal::OctetsStream(context) >> roleid;
					}
					catch(Marshal::Exception& e)
					{
						roleid = 0;
						retcode = TouchPointCost_Re::TPC_OTHER;
						Log::log(LOG_ERR, "au2game, qtype=COST_TOUCH_POINT, failed to unmarshal info");
					}

					if(roleid && roleid == ui->roleid)
					{
						TouchPointCost_Re proto(roleid,orderid,cost,income,remain,retcode);
						SendResult(ui->gs_id,proto);
					}

					Log::log(LOG_NOTICE, "Touch Cost, SN%lld ret%d cost%d income %lld remain %lld roleid %d gid%d",
								orderid, retcode, cost, income, remain, ui->roleid, ui->gs_id );// 唯一的touch cost 交易log

				}
				break;
			case QUERY_ADDUP_MONEY:
				{
					int64_t addupmoney = 0;
					
					if(retcode == 0)
					{
						try
						{
							Marshal::OctetsStream(info) >> addupmoney;
						}
						catch(Marshal::Exception& e)
						{
							addupmoney = 0;
							Log::log(LOG_ERR, "au2game, qtype=QUERY_ADDUP_MONEY, failed to unmarshal info");
						}

						AuAddupMoneyQuery_Re proto(ui->roleid,addupmoney);
						SendResult(ui->gs_id,proto);
					}
				}
				break;
			case USE_GIFT_CARD:
				{
					GUseGiftCard resinfo;
					UseGiftCard_Re res;
					res.roleid = ui->roleid;
					res.retcode = retcode;
					if(retcode == 0)
					{
						try
						{
							Marshal::OctetsStream(info) >> resinfo;
						}
						catch(Marshal::Exception& e)
						{
							Log::log(LOG_ERR, "au2game, qtype=QUERY_ADDUP_MONEY, failed to unmarshal info");
							return;
						}
						res.card_type = resinfo.type;
					}
					
					SendResult(ui->gs_id,res);
				}
				break;
		}
	}

};
};
#endif
