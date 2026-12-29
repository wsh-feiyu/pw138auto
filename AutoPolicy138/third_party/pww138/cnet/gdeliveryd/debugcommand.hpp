
#ifndef __GNET_DEBUGCOMMAND_HPP
#define __GNET_DEBUGCOMMAND_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "battlemanager.h"
#include "postoffice.h"
#include "dbsendmail.hrp"
#include "mapgameattr.h"
#include "querygameserverattr_re.hpp"
#include "gproviderserver.hpp"
#include "privilege.hxx"
#include "maplinkserver.h"
#include "announceserverattribute.hpp"

namespace GNET
{

class DebugCommand : public GNET::Protocol
{
	#include "debugcommand"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		LOG_TRACE("DebugCommand: roleid=%d tag=%d size=%d", roleid, tag, data.size());
		Marshal::OctetsStream os;
		switch(tag)
		{
			case 1:
				{
					char buf[256];
					strncpy(buf, (char*)data.begin(), data.size());
					buf[data.size()] = 0;
					BattleManager::GetInstance()->SetForgedTime(atoi(buf)); 
				}
				break;
			case 2:
				{
					char name[] = {0xfb,0x7c,0xdf,0x7e,0xa1,0x7b,0x06,0x74,0x58,0x54};
					char buf[256];
					os << (unsigned int)1 << (unsigned int)6 << (unsigned int)1;
					strncpy(buf, (char*)data.begin(), data.size());
					buf[data.size()] = 0;
					int rid = atoi(buf);
					DBSendMailArg arg;
					arg.mail.header.id        = 0;
					arg.mail.header.sender    = 1;
					arg.mail.header.sndr_type = _MST_AUCTION;
					arg.mail.header.receiver  = rid;
					arg.mail.header.title     = os;
					arg.mail.header.send_time = time(NULL);
					arg.mail.header.attribute = (1<<_MA_UNREAD);
					arg.mail.header.sender_name = Octets(name,10);
					arg.mail.header.attribute |= 1<<_MA_ATTACH_MONEY;
					arg.mail.attach_money = 200000;
					arg.mail.context = os;
					DBSendMail* rpc=(DBSendMail*) Rpc::Call( RPC_DBSENDMAIL, arg);
					GameDBClient::GetInstance()->SendProtocol( rpc );
				}
				break;
			case 3:
				{
					BattleManager::TVector& cities = BattleManager::GetInstance()->cities;
					for(BattleManager::TVector::iterator it=cities.begin(),ie=cities.end();it!=ie;++it)
					{
						it->challenger = 0;
						it->battle_time = 0;
						it->deposit = 0;
						it->maxbonus = 0;
					}
					DBBattleSetArg arg;
					arg.reason = _BATTLE_INITIALIZE;
					arg.cities = cities;
					GameDBClient::GetInstance()->SendProtocol(Rpc::Call(RPC_DBBATTLESET,arg));
				}
			case 4:
				{
					char buf[256];
					strncpy(buf, (char*)data.begin(), data.size());
					buf[data.size()] = 0;
					BattleManager::GetInstance()->maxbid = atoi(buf); 
				}
				break;
			case 5:
				{
					char buf[256];
					strncpy(buf,(char *)data.begin(),data.size());
					buf[data.size()] = 0;
					unsigned char blOn = (unsigned char)atoi(buf);
					GDeliveryServer::GetInstance()->serverAttr.SetExpRate(blOn);
					try
					{
						Marshal::OctetsStream value;
						value << blOn;
						if ( GameAttrMap::Put( 204,value ) )
						{
							QueryGameServerAttr_Re qgsa_re;
							qgsa_re.attr.push_back( GameAttr(204,value) );
							GProviderServer::GetInstance()->BroadcastProtocol( qgsa_re );
							GDeliveryServer::GetInstance()->serverAttr.SetExpRate(blOn);
							LinkServer::GetInstance().BroadcastProtocol(
									AnnounceServerAttribute( GDeliveryServer::GetInstance()->serverAttr.GetAttr(),GDeliveryServer::GetInstance()->freecreatime, GDeliveryServer::GetInstance()->serverAttr.GetExpRate() )
									);
						}
					}
					catch ( Marshal::Exception e )
					{ }
				}
				break;
			case 303:
				{
					GlobalControl::GetInstance()->SetForbidList(data);	
				}
				break;
			case 304:
				{
					Octets out;
					GlobalControl::GetInstance()->GetForbidList(out);
					char *buf = new char[out.size()+1];
					memcpy(buf,out.begin(),out.size());
					buf[out.size()] = '\0';
					LOG_TRACE("GlobalControl : %s",buf);
				}
				break;
		}
	}
};

};

#endif

