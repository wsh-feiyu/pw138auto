
#ifndef __GNET_ONLINEANNOUNCE_HPP
#define __GNET_ONLINEANNOUNCE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "glinkserver.hpp"
#include "statusannounce.hpp"
#include "reportip.hpp"
namespace GNET
{

class OnlineAnnounce : public GNET::Protocol
{
	#include "onlineannounce"
	
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		GLinkServer* lsm=GLinkServer::GetInstance();
		// 138 å…¼å®¹ï¼šKeyExchange æ—¶å®¢æˆ·ç«¯æœªæä¾› useridï¼ˆsinfo->userid ä¿æŒ 0ï¼‰ï¼Œ
		// auth éªŒè¯é€šè¿‡åé¦–ä¸ª OnlineAnnounce æºå¸¦çœŸå® useridï¼Œåœ¨æ­¤å®Œæˆç»‘å®š
		{
			SessionInfo *si = lsm->GetSessionInfo(localsid);
			if (si && si->userid == 0 && userid > 0)
			{
				si->userid = userid;
			}
		}
		
		if (!lsm->ValidUser(localsid,userid))
		{
			Log::log(LOG_ERR,"OnlineAnnounce rejected: ValidUser(sid=%d,userid=%d) failed, sessions userid=%d",
					localsid,userid,lsm->GetSessionInfo(localsid)?lsm->GetSessionInfo(localsid)->userid:-1);
			manager->Send(sid,StatusAnnounce(userid,localsid,_STATUS_OFFLINE));
		}
		else
		{
			//ÓÃ»§ÊÇ·ñĞèÒª¸üĞÂÃÜÂë»òÃÜ±£¿¨
			SessionInfo * sinfo = lsm->GetSessionInfo(localsid);
			if(sinfo)
			{
				this->passwd_flag = sinfo->passwd_flag;
				this->accountinfo_flag = sinfo->accountinfo_flag;
			}
			
			lsm->ChangeState(localsid, &state_GRoleList);
			lsm->Send(localsid,this);
			//report player ip to delivery
			{
				//Thread::RWLock::RDScoped l(lsm->locker_map);
				//GLinkServer::IPMap::iterator it=lsm->ipmap.find(localsid);
				//if ( it!=lsm->ipmap.end() )
				GLinkServer::SessionInfoMap::iterator it=lsm->sessions.find(localsid);
				if ( it != lsm->sessions.end())
					manager->Send(
							sid,
							ReportIP(userid,((struct sockaddr_in*)(it->second.peer))->sin_addr.s_addr)
						);
			}
		}
	}
};

};

#endif
