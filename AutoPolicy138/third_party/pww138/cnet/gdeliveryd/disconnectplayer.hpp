
#ifndef __GNET_DISCONNECTPLAYER_HPP
#define __GNET_DISCONNECTPLAYER_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "mapuser.h"
#include "maplinkserver.h"
namespace GNET
{

class DisconnectPlayer : public GNET::Protocol
{
	#include "disconnectplayer"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(roleid));
		if ( pinfo )
		{
			if(pinfo->switch_gs_id==_GAMESERVER_ID_INVALID && pinfo->gs_id==gameid)
			{
				GDeliveryServer* dsm = GDeliveryServer::GetInstance();
				dsm->Send(pinfo->sid,this);
			}
		}
		else
			LinkServer::GetInstance().BroadcastProtocol( this );

/*   或许: 为了避免GS,DS中都不存在该用户,而导致LS无法正常断掉玩家
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * pinfo = UserContainer::GetInstance().FindUser(UserContainer::Roleid2Userid(roleid));
		if ( NULL!=pinfo && pinfo->status==_STATUS_ONGAME )
		{
			dsm->Send( pinfo->sid,this );
		}
*/
	}
};

};

#endif
