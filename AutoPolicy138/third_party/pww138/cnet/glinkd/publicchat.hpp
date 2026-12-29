
#ifndef __GNET_PUBLICCHAT_HPP
#define __GNET_PUBLICCHAT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "glinkserver.hpp"
#include "gproviderserver.hpp"
#include "gdeliveryclient.hpp"
#include "../common/conv_charset.h"
#include "privatechat.hpp"
#include "privilege.hxx"
#include "base64.h"
namespace GNET
{

class PublicChat : public GNET::Protocol
{
	#include "publicchat"
	void SendForbidInfo(GLinkServer* lsm,Manager::Session::ID sid,const GRoleForbid& forbid)
	{
		lsm->Send(sid,AnnounceForbidInfo(roleid,_SID_INVALID,forbid));
	}
	void AnnounceForbidUsingChat(GLinkServer* lsm,Manager::Session::ID sid)
	{
		Octets srcname_gbk("GameMaster",10),msg_gbk("你已被GM封禁发言权！",20);
		Octets srcname_ucs2,msg_ucs2;
		CharsetConverter::conv_charset_g2u(msg_gbk, msg_ucs2);
		CharsetConverter::conv_charset_g2u(srcname_gbk, srcname_ucs2);
		lsm->Send(sid,PrivateChat(0, srcname_ucs2,0,Octets(),roleid,msg_ucs2,Octets(),0));
	}
	void StateProto()
	{
		GLinkServer* lsm=GLinkServer::GetInstance();
		SessionInfo *pInfo = lsm->GetSessionInfo(roleid);
		if ( pInfo )
			pInfo->protostat.publicchat++;
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		GLinkServer* lsm=GLinkServer::GetInstance();
		if (!lsm->ValidRole(sid,roleid)) return;
		{
			GRoleForbid forbid;
			if ( lsm->IsForbidChat(roleid, forbid) )
			{
				SendForbidInfo(lsm,sid, forbid);
				AnnounceForbidUsingChat(lsm,sid);
				return;
			}
		}
		{
			Octets out;
			Base64Encoder::Convert(out, msg);
			Log::log(LOG_CHAT, "Chat: src=%d chl=%d msg=%.*s", roleid, channel, out.size(), (char*)out.begin()); 
		}
		int gs_id;
		{
			RoleData *roledata = lsm->GetRoleInfo(roleid);
			if (!roledata || roledata->sid!=sid) return;
			this->roleid=roledata->roleid;
			this->localsid=roledata->sid;
			gs_id=roledata->gs_id;
		}
		switch (channel)
		{
			case GN_CHAT_CHANNEL_LOCAL:
			case GN_CHAT_CHANNEL_TRADE:
				StateProto();
			case GN_CHAT_CHANNEL_TEAM:
			case GN_CHAT_CHANNEL_FARCRY:
			case GN_CHAT_CHANNEL_SUPERFARCRY:
			case GN_CHAT_CHANNEL_ALIGNMENT:
				GProviderServer::GetInstance()->DispatchProtocol(gs_id,this);
				break;
			case GN_CHAT_CHANNEL_BROADCAST:	
				//privilege check
				if (! lsm->PrivilegeCheck(sid, roleid,Privilege::PRV_BROADCAST) )
				{
					Log::log(LOG_ERR,"WARNING: user %d try to use GM_OP_BROADCAST privilege that he doesn't have.\n",
							roleid);
					return;
				}
				else
				{
					Log::gmoperate(roleid,Privilege::PRV_BROADCAST,"Broadcast");
				}
				GDeliveryClient::GetInstance()->SendProtocol(this);
				break;	
		}
	}
};

};

#endif
