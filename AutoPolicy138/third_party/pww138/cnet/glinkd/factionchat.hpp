
#ifndef __GNET_FACTIONCHAT_HPP
#define __GNET_FACTIONCHAT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "glinkserver.hpp"
#include "gfactionclient.hpp"
#include "chatmessage.hpp"
namespace GNET
{

class FactionChat : public GNET::Protocol
{
	#include "factionchat"
	void SendForbidInfo(GLinkServer* lsm,Manager::Session::ID sid,const GRoleForbid& forbid)
	{
		lsm->Send(sid,AnnounceForbidInfo(src_roleid,_SID_INVALID,forbid));
	}
	void AnnounceForbidUsingChat(GLinkServer* lsm,Manager::Session::ID sid)
	{
		Octets srcname_gbk("GameMaster",10),msg_gbk("你已被GM封禁发言权！",20);
		Octets srcname_ucs2,msg_ucs2;
		CharsetConverter::conv_charset_g2u(msg_gbk, msg_ucs2);
		CharsetConverter::conv_charset_g2u(srcname_gbk, srcname_ucs2);
		lsm->Send(sid,PrivateChat(0, srcname_ucs2,0,Octets(),src_roleid,msg_ucs2,Octets(),0));
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		//转发帮派服务发来的聊天信息
		if (manager==GFactionClient::GetInstance())
		{
		//	printf("gfaction::factionchat:send msg to localsid(%d)\n",this->dst_localsid);
			if ( GLinkServer::IsRoleOnGame( dst_localsid ) )
			{
				if(privilege!=GP_CHAT_SYSTEM)
					GLinkServer::GetInstance()->Send(this->dst_localsid,this);
				else
				{
					ChatMessage chatmsg(GP_CHAT_SYSTEM,src_roleid,msg,data);
					GLinkServer::GetInstance()->Send(dst_localsid,chatmsg);
				}
			}
		}
		//转发客户端发来的聊天信息
		else if(manager==GLinkServer::GetInstance())
		{
			if(msg.size()>256 || data.size() > 8)
				return;
			GLinkServer* lsm=GLinkServer::GetInstance();
			SessionInfo * sinfo = lsm->GetSessionInfo(sid);
			if(!sinfo || sinfo->roleid!=src_roleid || src_roleid <= 0 || !sinfo->policy.Update(CHAT_POLICY))
				return;
			if (!GLinkServer::ValidRole(sid,src_roleid))
			{
				lsm->SessionError(sid,ERR_INVALID_ACCOUNT,"Error userid or roleid.");
				return;
			}	
			GRoleForbid forbid;
			if (lsm->IsForbidChat(src_roleid, forbid))
			{
				SendForbidInfo(lsm,sid,forbid);
				AnnounceForbidUsingChat(lsm,sid);
				return;
			}
			//GFactionClient::GetInstance()->SendProtocol(this);
			GProviderServer::GetInstance()->DispatchProtocol(sinfo->gsid,this);
		}
	}
};

};

#endif
