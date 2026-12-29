
#ifndef __GNET_REQUESTHOMEINFO_HPP
#define __GNET_REQUESTHOMEINFO_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomeinforequest"
#include "ghomeitem"
#include "ghomedata"
#include "ghomedatabrief"
#include "ghomedatabrief2"
#include "ghometerrain"
#include "ghometerrainbrief"
#include "ghomeplayerdata"
#include "ghomeplayerdatabrief"
#include "gproviderserver.hpp"

#include "homemanager.h"

namespace GNET
{

class RequestHomeInfo : public GNET::Protocol
{
	#include "requesthomeinfo"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		//DEBUG_PRINT("requesthomeinfo, type %d, roleid %d, level %d, xid %d, size %d\n",
		//	requesttype, roleid, level, clientdata, requests.size());
		int spouseid = 0;
		if( manager != (Manager*)GProviderServer::GetInstance() )
		{
			PlayerInfo * pinfo = UserContainer::GetInstance().FindRoleOnline( roleid );
	    	if ( NULL == pinfo ) return;
			spouseid = pinfo->spouse;
		}
		HomeManager *hmanager = HomeManager::GetInstance();
		if( !hmanager->IsRunning() ) return;
		switch( requesttype ) {
		case 0: // homeinfo
		{
			if( level == 0 ) // brief
			{
				HomeBriefInfoNotice notice;
				notice.localsid = localsid;
				notice.clientdata = clientdata;
				for(std::vector<GHomeInfoRequest>::const_iterator it = requests.begin(), ie = requests.end();
					it != ie; ++it)
				{
					hmanager->GetHomeBriefInfo(roleid, it->id, it->timestamp, notice.infos); 
					if( notice.infos.size() == 12 )
					{
						manager->Send(sid, notice);
						notice.infos.clear();
					}
				}
				if( notice.infos.size() > 0 )
					manager->Send(sid, notice);
			}
			else if( level == 1 )
			{
				for(std::vector<GHomeInfoRequest>::const_iterator it = requests.begin(), ie = requests.end();
					it != ie; ++it)
				{
					HomeInfoNotice notice;
					notice.localsid = localsid;
					notice.clientdata = clientdata;
					if( hmanager->GetHomeInfo(roleid, it->id, it->timestamp, notice.infos) )
						manager->Send(sid, notice);
				}
			}
		}
			break;
		case 1: // terraininfo
		{
			if( level == 0 ) // brief
			{
				HomeTerrainBriefInfoNotice notice;
				notice.localsid = localsid;
				notice.clientdata = clientdata;
				for(std::vector<GHomeInfoRequest>::const_iterator it = requests.begin(), ie = requests.end();
					it != ie; ++it)
				{
					hmanager->GetTerrainBriefInfo(roleid, it->id, notice.infos); 
					if( notice.infos.size() == 32 )
					{
						manager->Send(sid, notice);
						notice.infos.clear();
					}
				}
				if( notice.infos.size() > 0 )
					manager->Send(sid, notice);
			}
			else if( level == 1 )
			{
				HomeTerrainInfoNotice notice;
				notice.localsid = localsid;
				notice.clientdata = clientdata;
				size_t tsize = 0;
				for(std::vector<GHomeInfoRequest>::const_iterator it = requests.begin(), ie = requests.end();
					it != ie; ++it)
				{
					tsize += hmanager->GetTerrainInfo(roleid, it->id, it->timestamp, notice.infos);
					if( tsize >= 6144 )
					{
						manager->Send(sid, notice);
						notice.infos.clear();
						tsize = 0;
					}
				}
				if( tsize != 0 )
					manager->Send(sid, notice);
			}
			else if( level == 2 ) // homegs request
			{
				for(std::vector<GHomeInfoRequest>::const_iterator it = requests.begin(), ie = requests.end();
					it != ie; ++it)
				{
					HomeTerrainInfoNotice notice;
					if( hmanager->GetTerrainBindInfo(roleid, it->id, notice.infos) )
						manager->Send(sid, notice);
				}
			}
			else if( level == 3 )
			{
				HomeTerrainDraftInfoNotice notice;
				notice.localsid = localsid;
				notice.clientdata = clientdata;
				size_t tsize = 0;
				for(std::vector<GHomeInfoRequest>::const_iterator it = requests.begin(), ie = requests.end();
					it != ie; ++it)
				{
					tsize += hmanager->GetTerrainDraft(roleid, it->id, notice.infos);
					if( tsize >= 6144 )
					{
						manager->Send(sid, notice);
						notice.infos.clear();
						tsize = 0;
					}
				}
				//if( tsize != 0 )
					manager->Send(sid, notice);
			}
		}
			break;
		case 2: // playerinfo
		{
			if( level == 0 ) // brief
			{
				HomePlayerBriefInfoNotice notice;
				notice.localsid = localsid;
				notice.clientdata = clientdata;
				for(std::vector<GHomeInfoRequest>::const_iterator it = requests.begin(), ie = requests.end();
					it != ie; ++it)
				{
					hmanager->GetPlayerBriefInfo(roleid, it->id, notice.infos); 
					if( notice.infos.size() == 32 )
					{
						manager->Send(sid, notice);
						notice.infos.clear();
					}
				}
				if( notice.infos.size() > 0 )
					manager->Send(sid, notice);
			}
			else if( level == 1 )
			{
				HomePlayerInfoNotice notice;
				notice.localsid = localsid;
				notice.clientdata = clientdata;
				for(std::vector<GHomeInfoRequest>::const_iterator it = requests.begin(), ie = requests.end();
					it != ie; ++it)
					if( hmanager->GetPlayerInfo(roleid, it->id, notice.infos) ) 
						manager->Send(sid, notice);
			}
		}
			break;
		case 3: // message info
		{
			std::vector<GHomeMessage> msgs;
			for(std::vector<GHomeInfoRequest>::const_iterator it = requests.begin(), ie = requests.end();
				it != ie; ++it)
				hmanager->GetMessage(roleid, level, it->id, it->timestamp, msgs); 
			//size_t tsize = 0;
			HomeMessageNotice notice;
			notice.localsid = localsid;
			notice.clientdata = clientdata;
			for(std::vector<GHomeMessage>::const_iterator it= msgs.begin(), ie = msgs.end(); it != ie; ++it)
			{
				/*
				size_t n = it->list.size();
				if( n == 0 ) continue;
				if( tsize + n >= 10 && tsize != 0 )
				{
					HomeHelper::SendProtocolToClient(roleid, notice);
					//manager->Send(sid, notice);
					notice.infos.clear();
					tsize = 0;
				}
				*/
				notice.infos.push_back(*it);
				//notice.infos.clear();
				//tsize += n;
			}
			HomeHelper::SendProtocolToClient(roleid, notice);
			//if( notice.infos.size() > 0 )
			//	HomeHelper::SendProtocolToClient(roleid, notice);
				//manager->Send(sid, notice);
		}
			break;
		case 4: // homelist info
		{
			for(std::vector<GHomeInfoRequest>::const_iterator it = requests.begin(), ie = requests.end();
				it != ie; ++it)
			{
				HomeListNotice notice;
				notice.localsid = localsid;
				notice.clientdata = clientdata;
				std::vector<GHomeDataBrief2> list;
				hmanager->GetHomeList(roleid, it->id, list);
				size_t n = list.size();
				if( n == 0 ) 
				{
					notice.pagecount = notice.pageindex = 0;
					manager->Send(sid, notice);
					continue;
				}
				char pagecount = (char)(( n - 1 ) / 100 + 1);
				notice.pagecount = pagecount;
				std::vector<GHomeDataBrief2>::iterator itb = list.begin();
				std::vector<GHomeDataBrief2>::iterator ite;
				for(char index = 0; index < pagecount; ++index)
				{
					notice.pageindex = index;
					if( index == pagecount -1 )
					{
						notice.infos.insert(notice.infos.end(), itb, list.end());
					}
					else
					{
						ite = itb;
						std::advance(ite, 100);
						notice.infos.insert(notice.infos.end(), itb, ite);
					}
					std::advance(itb, 100);
					manager->Send(sid, notice);
					notice.infos.clear();
				}
			}
		}
			break;
		case 5: // hometreasure info
		{
			HomeTreasureInfoNotice notice;
			notice.localsid = localsid;
			notice.clientdata = clientdata;
			for(std::vector<GHomeInfoRequest>::const_iterator it = requests.begin(), ie = requests.end();
				it != ie; ++it)
			{
				hmanager->GetTreasureInfo(roleid, spouseid, it->id, notice.infos); 
				if( notice.infos.size() == 16 )
				{
					manager->Send(sid, notice);
					notice.infos.clear();
				}
			}
			if( notice.infos.size() > 0 )
				manager->Send(sid, notice);
		}
			break;
		default:
			break;
		}
	}
};

};

#endif
