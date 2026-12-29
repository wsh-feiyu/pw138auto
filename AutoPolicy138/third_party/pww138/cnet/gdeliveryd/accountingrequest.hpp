
#ifndef __GNET_ACCOUNTINGREQUEST_HPP
#define __GNET_ACCOUNTINGREQUEST_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "accntparam"

#include "gdeliveryserver.hpp"
#include "security.h"
#include "gauthclient.hpp"

#include "mapremaintime.h"
#include <sys/time.h>
namespace GNET
{

class AccountingRequest : public GNET::Protocol
{
	#include "accountingrequest"
	void toHexString(Octets& os)
	{
		unsigned char* p;
		for (size_t i=0;i<os.size();i++)
		{
			p=((unsigned char*)os.begin())+i;
			printf("%x",*p & 0xFF);
		}
		printf("\n");
	}
	void Setup(int _userid,unsigned int attribute,unsigned int value,time_t accounting_start_time,time_t last_accounting_time)
	{
		GDeliveryServer *gdsm = GDeliveryServer::GetInstance();
		RemainTime::play_time_t pt = RemainTime::GetInstance().GetPlayTime(_userid);
		time_t now = (time_t)value;
		int elapse = now-last_accounting_time;
		int total  = now-accounting_start_time;
		std::string fee = "time";
		if( RemainTime::GetInstance().IsValidTime( pt ) )
		{
			if( pt.free_time_end > now )
			{	elapse = total = 0;	fee = "month";	}
			else if( pt.free_time_end > last_accounting_time )
			{	elapse = total = now - pt.free_time_end;	fee = "monthtime";	}
			else if( pt.free_time_end > accounting_start_time )
				total = now - pt.free_time_end;

			//if( pt.remain_time > pt.adduppoint )
			//{
			//	elapse = std::max( 0, elapse - (pt.remain_time-pt.adduppoint) );
			//	total  = std::max( 0, total  - (pt.remain_time-pt.adduppoint) );
			//}
		}
		std::string type = "";
		if( _ACCOUNT_STOP == attribute )	type = "stop";
		else if( _ACCOUNT_ELAPSE_TIME == attribute || _ACCOUNT_SYNC_TIME == attribute )	type = "elapse";
		if( type.length() > 0 )
			Log::accounting((0xFF & gdsm->aid),(0xFF & gdsm->zoneid),_userid,type.c_str(),fee.c_str(),
							now,last_accounting_time,elapse,accounting_start_time,total,
							pt.free_time_end,pt.remain_time,pt.adduppoint );

		static int identity;
		userid=_userid;
		stamp=++identity;
		attributes.add(AccntParam(attribute,value));
		authenticator=MD5Hash(MD5HASH).Digest(OctetsStream()<<stamp<<_userid<<attributes.size()<<GAuthClient::GetInstance()->shared_key);
		if (attribute == _ACCOUNT_START || attribute == _ACCOUNT_STOP)
		{
			GAuthClient* aum=GAuthClient::GetInstance();
			Thread::RWLock::WRScoped l(aum->locker_accntmap);
			GAuthClient::AccountingMap::iterator it=aum->accntmap.find(stamp);
			if (it!=aum->accntmap.end())
			{
				(*it).second->Destroy();
				(*it).second=this->Clone();
			}
			else
			{
				aum->accntmap[stamp]=this->Clone();
			}
		}
	}
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
	}
};

};

#endif
