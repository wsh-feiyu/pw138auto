
#ifndef __GNET_SYNCSELLINFO_HPP
#define __GNET_SYNCSELLINFO_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "cardmarket.h"
#include "updateremaintime.hpp"
#include "gdeliveryserver.hpp"
#include "mapuser.h"
#include "announcesellresult.hpp"
//#include "syssendmail.hpp"
#include "putmessage.hrp"
#include "gamedbclient.hpp"
#include "conv_charset.h"

#include "worldchat.hpp"
#include "maplinkserver.h"
namespace GNET
{
class SyncSellInfo : public GNET::Protocol
{
	#include "syncsellinfo"
	void BroadCast( const SellPointInfo& info )
	{
		Octets srcname(sellsys,12);
		//Octets tmp,seller_name;
		Octets msg_gbk,msg_ucs2;
		/*
		if ( !UserContainer::GetInstance().FindRoleName(info.roleid,tmp) ) return;
		CharsetConverter::conv_charset_u2g(tmp,seller_name);
		*/
		char context[256];
		memset( context,0,256 );
		snprintf(context,255,"某玩家挂售的编号为%d的%d点游戏点已经以%d完美金币的价格售出！\n",
				info.sellid,info.point/60,info.price);
		msg_gbk.replace( context,strlen(context) );
		CharsetConverter::conv_charset_g2u(msg_gbk,msg_ucs2);
		
		WorldChat wc(GP_CHAT_WORLD,0,srcname,msg_ucs2,Octets());
		LinkServer::GetInstance().BroadcastProtocol( wc );
	}
	void AnnouncePlayer(int roleid,const SellPointInfo& info)
	{
		Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * puser = UserContainer::GetInstance().FindUser( UserContainer::Roleid2Userid(roleid) );
		if ( puser && puser->status==_STATUS_ONGAME && puser->roleid==roleid )
		{
			GDeliveryServer::GetInstance()->Send(
					puser->sid,
					AnnounceSellResult( 
						info.status==_PST_SOLD ? ERR_SUCCESS:ERR_GENERAL,
						roleid,
						puser->localsid,
						info.sellid,
						info.roleid,
						info.point,
						info.price
						)
					);	
		}
		else // send offline message
		{
			Message arg;
			arg.channel = CHANNEL_NORMAL;
			arg.srcroleid = 0;
			arg.dstroleid = roleid;
			arg.src_name=Octets(sellsys,12);
			char context[256];
			Octets cntx_gbk,cntx_ucs2;
			memset( &context[0],0,256 );
			if ( roleid==info.roleid ) // seller
			{
				if ( info.status==_PST_SOLD ) //sell success
				{
					snprintf(context,255,"您以%d完美金币的价格挂售了编号为%d的%d点游戏点已经成功售出，\r\n"\
							"您所获得的完美金币将在下次登陆游戏时转移到你的包裹中。",
							info.price,info.sellid,info.point/60);
				}
			}
			else //buyer
			{
				if ( info.status==_PST_SOLD ) //buy success
				{
					snprintf(context,255,"您已经成功购买编号为%d的点卡,获得的%d点游戏点将很快添加,\r\n"\
							"您所花费的完美金币为%d\n",info.sellid,info.point/60,info.price);
				}
				else
				{
					snprintf(context,255,"您欲购买的编号为%d的点卡未能成功销售给您，所付出的%d完美金币将在登陆时返还.",
						info.sellid,info.price);
				}
			}
			cntx_gbk.replace(&context[0],strlen(context));
			CharsetConverter::conv_charset_g2u(cntx_gbk,cntx_ucs2);

			arg.msg.swap(cntx_ucs2);
			PutMessage* rpc = (PutMessage*) Rpc::Call(RPC_PUTMESSAGE, arg);
			GameDBClient::GetInstance()->SendProtocol(rpc);
		}
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		Log::formatlog("sellpoint","syncsellinfo. received. buyer=%d,sellid(r:%d,s:%d), point=%d,price=%d,status=%d\n",
				buyer,info.roleid,info.sellid,info.point,info.price,info.status);
		if ( info.status==_PST_SOLD )
		{
			CardMarket::GetInstance().RmvSell( info.sellid );
			AnnouncePlayer( buyer,info );
			AnnouncePlayer( info.roleid,info );
			BroadCast( info );
		}
		else
		{
			CardMarket::GetInstance().AddSell( info );
			AnnouncePlayer( buyer,info );
		}
	}
};

};

#endif
