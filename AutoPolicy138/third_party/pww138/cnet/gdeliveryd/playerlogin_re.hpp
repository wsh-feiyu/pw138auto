
#ifndef __GNET_PLAYERLOGIN_RE_HPP
#define __GNET_PLAYERLOGIN_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "gauthclient.hpp"
#include "gdeliveryserver.hpp"
#include "gproviderserver.hpp"
#include "playeroffline.hpp"

#include "gauthclient.hpp"
#include "accountingrequest.hpp"
#include "getrolebase.hrp"

#include "gamedbclient.hpp"
#include "conv_charset.h"
#include "announcegm.hpp"
#include "queryrewardtype_re.hpp"
#include "postoffice.h"
#include "chatroom.h"
#include "mapprivilege.h"
#include "mapforbid.h"
#include "mapuser.h"
#include "maprewardtype.h"
#include "announceserverattribute.hpp"
#include "maplinkserver.h"
#include "gamemaster.h"
#include "mappasswd.h"
namespace GNET
{

class PlayerLogin_Re : public GNET::Protocol
{
	#include "playerlogin_re"
	void SendRewardType(Manager *manager, Manager::Session::ID sid)
	{
		int userid = UserContainer::Roleid2Userid(roleid);
		RewardType::reward_t r=RewardType::GetRewardType(userid);
		int rewardmask = Passwd::GetInstance().GetUserReward(userid);
		manager->Send( sid, QueryRewardType_Re( roleid,r.type,r.params,rewardmask ));
	}
	void SendServerAttr(Manager::Session::ID linksid)
	{
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		unsigned int _load=(unsigned int)( (double)(UserContainer().GetInstance().Size()*200)/
			   (double)(UserContainer().GetInstance().GetFakePlayerLimit())	);
		if ( _load>200 ) _load=200;
		dsm->serverAttr.SetLoad((unsigned char)_load);
		LinkServer::GetInstance().BroadcastProtocol( AnnounceServerAttribute(dsm->serverAttr.GetAttr(), dsm->freecreatime, dsm->serverAttr.GetExpRate())  );
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		if (result==ERR_SUCCESS)
			RoomManager::GetInstance()->ResetRole(roleid);
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		int userid = UserContainer::Roleid2Userid(roleid);
		ForbiddenUsers::GetInstance().Pop(userid);

		SendRewardType(manager,sid);

		Thread::RWLock::WRScoped l(UserContainer::GetInstance().GetLocker());
		if(userid==0)
			return;
		UserInfo * pinfo = UserContainer::GetInstance().FindUser(userid);
		if (NULL == pinfo)
		{
			/* send playeroffline to game server, src_provider_id is linkserver ID */
			if (manager->Send(sid,PlayerOffline(roleid,src_provider_id,localsid))) {
				ForbiddenUsers::GetInstance().Push(userid,roleid,_STATUS_ONLINE);
			}
			return;
		}
		else
		{	
			if(pinfo->role==NULL || pinfo->localsid!=localsid)
				return;
			/* if login success, set information in UserInfo struct*/
			if (result==ERR_SUCCESS)
			{
				pinfo->roleid=roleid;
				pinfo->status=_STATUS_READYGAME;
				pinfo->gs_id=pinfo->role2game[roleid % MAX_ROLE_COUNT];
				//getrolebase info
				dsm->rbcache.Lock();
				GRoleBase* grb=dsm->rbcache.GetDirectly(roleid);
				if (grb==NULL)
				{
					GetRoleBase* rpc = (GetRoleBase*) Rpc::Call(RPC_GETROLEBASE,RoleId(roleid));
					rpc->need_send2client = false;
					GameDBClient::GetInstance()->SendProtocol(rpc);
				}
				else
				{
					pinfo->role->name = grb->name;
					pinfo->role->cls       = grb->cls;
					pinfo->role->spouse    = grb->spouse;
					UserContainer::GetInstance().InsertRoleId( grb->name, roleid);
					Octets name_gbk;
					//conv_charset("UCS2","GBK",pinfo->role_name,name_gbk);
					CharsetConverter::conv_charset_u2g(pinfo->role->name,name_gbk);
				}
				dsm->rbcache.UnLock();
				//update player's mailbox
				PostOffice::GetInstance().OnRoleOnline( roleid,pinfo->sid,pinfo->localsid );
				if((pinfo->gmstatus & GMSTATE_ACTIVE) && pinfo->privileges.size())
				{
					MasterContainer::Instance().Insert(userid, roleid, pinfo->sid, pinfo->localsid, pinfo->privileges);
					AnnounceGM agm;
					agm.roleid = roleid;
					agm.auth = pinfo->privileges;
					GProviderServer::GetInstance()->DispatchProtocol( pinfo->gs_id, agm );
				}
			}
			/* when send to link server, set src_provider_id to proper game_id */
			this->src_provider_id=pinfo->gs_id;
			dsm->Send(pinfo->sid,this);
			// send server attribute to linkserver
			SendServerAttr( pinfo->sid );
		}
	}
};

};

#endif
