
#ifndef __GNET_PRIVATECHAT_HPP
#define __GNET_PRIVATECHAT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "rolestatusannounce.hpp"
#include "message"
#include "putmessage.hrp"
#include "gamedbclient.hpp"
#include "gamemaster.h"
#include "mapuser.h"
namespace GNET
{

static char GM_Name[] = { 'G', 0, 'M', 0};

class PrivateChat : public GNET::Protocol
{
	#include "privatechat"
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		GDeliveryServer* dsm = GDeliveryServer::GetInstance();
		unsigned int srclsid = 0;
		unsigned int srclinksid = 0;

		Octets gmname(GM_Name, 4);
			
		if (channel < CHANNEL_GMREPLY)
		{	
			PlayerInfo * pinfo = UserContainer::GetInstance().FindRole(srcroleid);
			if(NULL == pinfo)
				return;
			srclsid = pinfo->localsid;
			src_name = pinfo->name;
			srclinksid = pinfo->linksid;

			if(pinfo->IsGM() && (channel==CHANNEL_NORMAL || channel==CHANNEL_NORMALRE))
			{
				src_name.replace(GM_Name, 4);
				srcroleid = -1;
			}
		}
		else
		{
			if(channel!=CHANNEL_GMREPLY)
				return;
			PlayerInfo * pinfo = UserContainer::GetInstance().FindRole(srcroleid);
			if((NULL == pinfo || !pinfo->IsGM()) && sid!=dsm->webservice_server)
				return;
			src_name.replace(GM_Name, 4); 
			srcroleid = -1;
		}

		if(dst_name==gmname)
		{
			MasterContainer::Instance().Broadcast(*this, this->dstroleid);
			return;
		}

		if(dstroleid<=0)
		{
			if(dst_name.size()<MAX_NAME_SIZE)
				UserContainer::GetInstance().FindRoleId( dst_name, dstroleid );
			else
				return;
		}

		if(dstroleid>0)
		{
			PlayerInfo * pinfo = UserContainer::GetInstance().FindRoleOnline(dstroleid);
			if (pinfo)
			{
				dsm->Send(pinfo->linksid,this);
				return;
			}
		}
		if(channel==CHANNEL_FRIEND)
		{
			Message arg;
			arg.channel = channel;
			arg.srcroleid = srcroleid;
			arg.dstroleid = dstroleid;
			arg.src_name.swap(src_name);
			arg.dst_name.swap(dst_name);
			arg.msg.swap(msg);
			PutMessage* rpc = (PutMessage*) Rpc::Call(RPC_PUTMESSAGE, arg);
			GameDBClient::GetInstance()->SendProtocol(rpc);
		}
		else if (channel!=CHANNEL_GMREPLY)
			dsm->Send(srclinksid,RoleStatusAnnounce(_ZONE_INVALID,_ROLE_INVALID,srclsid,_STATUS_OFFLINE,dst_name));
	}
};

};

#endif
