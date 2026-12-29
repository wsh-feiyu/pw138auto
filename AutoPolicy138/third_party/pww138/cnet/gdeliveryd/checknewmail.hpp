
#ifndef __GNET_CHECKNEWMAIL_HPP
#define __GNET_CHECKNEWMAIL_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "postoffice.h"
#include "announcenewmail.hpp"
#include "dbgetmaillist.hrp"
#include "gamedbclient.hpp"
#include "dbdeletemail.hrp"
#include "mapuser.h"
namespace GNET
{

class CheckNewMail : public GNET::Protocol
{
	#include "checknewmail"
	bool QueryDB(UserInfo& ui)
	{
		DBGetMailList* rpc=(DBGetMailList*) Rpc::Call( RPC_DBGETMAILLIST,RoleId(roleid) );
		rpc->save_linksid=ui.sid;
		rpc->save_localsid=ui.localsid;
		rpc->need_send2client = false;
		return GameDBClient::GetInstance()->SendProtocol( rpc );
	}
	void DeleteExpireMail( UserInfo& ui)
	{
		GMailIDVector maillist;
		if ( PostOffice::GetInstance().CheckExpireMail(roleid,maillist) &&
			 maillist.size() )
		{
			DBDeleteMailArg arg(roleid);
			for ( size_t i=0;i<maillist.size();++i ) {
				arg.mailid.push_back( maillist[i].mail_id );
			}
			arg.reason=0; //not FORCE_DELETE
			DBDeleteMail* rpc=(DBDeleteMail*) Rpc::Call( RPC_DBDELETEMAIL,arg );
			rpc->save_linksid=ui.sid;
			rpc->save_localsid=ui.localsid;
			rpc->need_send2client=false;
			GameDBClient::GetInstance()->SendProtocol( rpc );
		}
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		DEBUG_PRINT("checknewmail: receive. roleid=%d,localsid=%d\n",roleid,localsid);
		GDeliveryServer* dsm=GDeliveryServer::GetInstance();
		Thread::RWLock::RDScoped l(UserContainer::GetInstance().GetLocker());
		UserInfo * pinfo = UserContainer::GetInstance().FindUser( UserContainer::Roleid2Userid(roleid) );
		if ( NULL!=pinfo && pinfo->status==_STATUS_ONGAME )
		{
			if ( !PostOffice::GetInstance().IsMailBoxValid( roleid ) )
			{
				QueryDB( *pinfo );
			}
			int remain_time=-1;
			if ( (remain_time=PostOffice::GetInstance().HaveNewMail( roleid ) )!=-1 )
				dsm->Send( sid,AnnounceNewMail(roleid,localsid,remain_time) );	
			DeleteExpireMail( *pinfo );
		}
	}
};

};

#endif
