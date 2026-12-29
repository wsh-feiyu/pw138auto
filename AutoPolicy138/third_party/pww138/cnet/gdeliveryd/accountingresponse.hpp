
#ifndef __GNET_ACCOUNTINGRESPONSE_HPP
#define __GNET_ACCOUNTINGRESPONSE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "gauthclient.hpp"
#include "security.h"
namespace GNET
{

class AccountingResponse : public GNET::Protocol
{
	#include "accountingresponse"
	bool VerifyAuth()
	{
		GAuthClient* aum=GAuthClient::GetInstance();
		Thread::RWLock::WRScoped l(aum->locker_accntmap);
		GAuthClient::AccountingMap::iterator it=aum->accntmap.find(stamp);
		if (it==aum->accntmap.end()) return false;
		if (MD5Hash(MD5HASH).Digest(OctetsStream()<<stamp<<userid<<((AccountingRequest*)(*it).second)->authenticator<<aum->shared_key)==authenticator)
		{
			aum->accntmap[stamp]->Destroy();
			aum->accntmap.erase(stamp);
			return true;
		}
		return false;
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		if (VerifyAuth()) 
		{
			//DEBUG_PRINT("\tgdelivery::accounting request success.\n");
		}
		else
		{
			Log::log(LOG_ERR,"\tgdelivery::accounting request failed. userid=%d\n",userid);
		}
	}
};

};

#endif
