
#ifndef __GNET_GETMAILATTACHOBJ_HPP
#define __GNET_GETMAILATTACHOBJ_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "groleinventory"
#include "gmailsyncdata"
#include "getmailattachobj_re.hpp"
#include "gmailendsync.hpp"
#include "gproviderserver.hpp"
#include "mapuser.h"
namespace GNET
{

class GetMailAttachObj : public GNET::Protocol
{
	#include "getmailattachobj"
	bool QueryDB( UserInfo& ui , GMailSyncData& data)
	{
		DBGetMailAttach* rpc=(DBGetMailAttach*) Rpc::Call(
				RPC_DBGETMAILATTACH,
				DBGetMailAttachArg(
					GMailID(roleid,mail_id),
					obj_type,
					data
				)
			);
		rpc->save_gsid=ui.gs_id;
		rpc->save_linksid=ui.sid;
		rpc->save_localsid=ui.localsid;
		return GameDBClient::GetInstance()->SendProtocol( rpc );
	}
	bool SendErr( UserInfo& ui )
	{
		Log::log(LOG_WARNING,"getmailattachobj: mail id(%d) invalid. roleid=%d,localsid=%d\n",
				mail_id,roleid,localsid);
		return GDeliveryServer::GetInstance()->Send(
				ui.sid,
				GetMailAttachObj_Re(ERR_MS_MAIL_INV,roleid,localsid,mail_id,obj_type)
			);	
	}
	bool SyncGameServer( UserInfo& ui , GMailSyncData& data, int retcode)
	{
		return GProviderServer::GetInstance()->DispatchProtocol(
				ui.gs_id,
				GMailEndSync(0/*must be zero*/,retcode, roleid, data)
			);	
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		DEBUG_PRINT("getmailattachobj: receive. roleid=%d,mail_id=%d,obj_type=%d\n",
				roleid,mail_id,obj_type);
		int retcode = 0;
		GMailSyncData data;
		try{
			Marshal::OctetsStream os(syncdata);
			os >> data;
		}catch(Marshal::Exception)
		{
			Log::log(LOG_ERR,"gdelivery::playersendmail: unmarshal syncdata failed, roleid=%d", roleid);
			return;
		}

		Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * pinfo = UserContainer::GetInstance().FindUser( UserContainer::Roleid2Userid(roleid) );
		if ( NULL!=pinfo && pinfo->status==_STATUS_ONGAME )
		{
			if ( PostOffice::GetInstance().IsMailExist(roleid,mail_id) )
				QueryDB( *pinfo, data );
			else
			{
				SendErr( *pinfo );
				data.inventory.clear();
				SyncGameServer( *pinfo , data, retcode);
			}
		}
	}
};

};

#endif
