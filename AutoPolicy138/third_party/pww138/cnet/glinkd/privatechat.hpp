
#ifndef __GNET_PRIVATECHAT_HPP
#define __GNET_PRIVATECHAT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "glinkserver.hpp"
#include "gdeliveryclient.hpp"
#include "announceforbidinfo.hpp"
#include "base64.h"
namespace GNET
{

class PrivateChat : public GNET::Protocol
{
	#include "privatechat"
	void SendForbidInfo(GLinkServer* lsm,Manager::Session::ID sid,const GRoleForbid& forbid)
	{
		lsm->Send(sid,AnnounceForbidInfo(srcroleid,_SID_INVALID,forbid));
	}
	void AnnounceForbidUsingChat(GLinkServer* lsm,Manager::Session::ID sid)
	{
		Octets srcname_gbk("GM",2),msg_gbk("你已被GM封禁发言权！",20);
		Octets srcname_ucs2,msg_ucs2;
		CharsetConverter::conv_charset_g2u(msg_gbk,msg_ucs2);
		CharsetConverter::conv_charset_g2u(srcname_gbk,srcname_ucs2);

		this->dst_name.swap(this->src_name);
		this->src_name.swap(srcname_ucs2);
		this->dstroleid=this->srcroleid;
		this->srcroleid=0;
		this->msg.swap(msg_ucs2);
		lsm->Send(sid,this);
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		GLinkServer* lsm = GLinkServer::GetInstance();
		GDeliveryClient* dcm = GDeliveryClient::GetInstance();

		if ( !CHECK_NAME(dst_name) || srcroleid==dstroleid)
			return;
		
		if (manager == lsm) //msg come from client
		{
			if (!lsm->ValidRole(sid,srcroleid)) 
				return;
			{
				GRoleForbid forbid;
				if (lsm->IsForbidChat(srcroleid, forbid))
				{
					SendForbidInfo(lsm,sid,forbid);
					//AnnounceForbidUsingChat(lsm,sid);
					return;
				}
			}
			//dcm->SendProtocol(this);  //send request to delivery
			SessionInfo * sinfo = lsm->GetSessionInfo(sid);
			if(!sinfo) return;
			//发送给发送者所在gs，获取其等级
			GProviderServer::GetInstance()->DispatchProtocol(sinfo->gsid,this);
		}
		else if (manager == dcm) //msg come from deliveryserver
		{
			GLinkServer::RoleMap::iterator it=lsm->roleinfomap.find(dstroleid);
			if (it!=lsm->roleinfomap.end() && (*it).second.roleid==dstroleid && (*it).second.status==_STATUS_ONGAME)
			{
				Octets out;
				Base64Encoder::Convert(out, msg);
				Log::log(LOG_CHAT, "Whisper: src=%d dst=%d msg=%.*s", srcroleid, dstroleid, out.size(), (char*)out.begin()); 
				lsm->Send((*it).second.sid,this);
			}
		}
			
	}
};

};

#endif
