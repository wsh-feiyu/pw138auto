
#ifndef __GNET_FACTIONCHAT_HPP
#define __GNET_FACTIONCHAT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "gfactionserver.hpp"
#include "base64.h"
namespace GNET
{

class FactionChat : public GNET::Protocol
{
	#include "factionchat"
	struct Dispatch
	{
		FactionChat* p;
		Dispatch(FactionChat* _p) : p(_p) { }
		void operator() (const std::pair<unsigned int,HardReference<GFactionServer::Player> >& pair) {
			p->dst_localsid=pair.second->localsid;
			GFactionServer::GetInstance()->DispatchProtocol(pair.second->linkid,p);
		}
	};
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		GFactionServer* gfs=GFactionServer::GetInstance();
		unsigned int src_factionid=_FACTION_ID_INVALID;
		if(privilege==GP_CHAT_SYSTEM)
		{
			// For type=GP_CHAT_SYSTEM, dst_localsid stands for faction id 
			DEBUG_PRINT("FactionChat: GP_CHAT_SYSTEM, faction=%d type=%d\n", dst_localsid, src_roleid);
			std::for_each(gfs->factionmembermap.lower_bound(dst_localsid),
					gfs->factionmembermap.upper_bound(dst_localsid),
					Dispatch(this));
			return;
		}
		{
			Thread::Mutex::Scoped l(gfs->locker_player);
			GFactionServer::PlayerMap::const_iterator it=gfs->playermap.find(src_roleid);
			if (it!=gfs->playermap.end())
				src_factionid=(*it).second->faction_id;
			if ( src_factionid!=_FACTION_ID_INVALID && gfs->factionmembermap.count(src_factionid)!=0 )
			{
				Octets out;
				Base64Encoder::Convert(out, msg);
				Log::log(LOG_CHAT,"Guild: src=%d fid=%d msg=%.*s",src_roleid,src_factionid,out.size(), (char*)out.begin()); 
				std::for_each(gfs->factionmembermap.lower_bound(src_factionid),
						gfs->factionmembermap.upper_bound(src_factionid),
						Dispatch(this));
			}
		}
	}
};

};

#endif
