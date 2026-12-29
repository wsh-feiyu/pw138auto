
#ifndef __GNET_HOMESTORAGETRADE_HPP
#define __GNET_HOMESTORAGETRADE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "groleinventory"

#include "homemanager.h"
#include "homehelper.h"
#include "homestoragetrade_re.hpp"
#include "ghomestorageendsync.hpp"
#include "gproviderserver.hpp"

namespace GNET
{

class HomeStorageTrade : public GNET::Protocol
{
	#include "homestoragetrade"

	void SendErr( int errcode, PlayerInfo& ui, GHomeStorageSyncData& data )
	{
		GDeliveryServer::GetInstance()->Send(
				ui.linksid,
				HomeStorageTrade_Re(errcode,roleid,ui.localsid,homeowner,0,/*TODO*/tradetype,money,timestamp,items)
			);
		data.inventory.clear();
		GProviderServer::GetInstance()->DispatchProtocol(ui.user->gs_id, GHomeStorageEndSync(0,errcode, roleid, data));	
	}

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		PlayerInfo * pinfo = UserContainer::GetInstance().FindRoleOnline( roleid );
		if ( NULL == pinfo ) return;
		if( tradetype == HOME_STORAGE_VIEW || tradetype == HOME_STORAGE_OPEN || tradetype == HOME_STORAGE_CLOSE )
		{
			HomeStorageTrade_Re re;
			re.roleid = roleid;
			re.tradetype = tradetype;
			re.homeowner = homeowner;
			re.timestamp = timestamp;
			if( tradetype == HOME_STORAGE_OPEN )
			{
				if( syncdata.size() )
					re.retcode = HOME_ERR_PASSWD;
				else if( HomeManager::GetInstance()->OpenStorage(homeowner, roleid, pinfo->spouse) != 0 )
				{
					re.retcode = HOME_ERR_EPERM;
				}
				else
					re.retcode = HomeManager::GetInstance()->GetHomeStorage(roleid, pinfo->spouse, homeowner, 1, re.money, re.timestamp,
							re.items, re.recycle, re.maxsize);
			}
			else if( tradetype == HOME_STORAGE_VIEW )
			{
				re.retcode = HomeManager::GetInstance()->GetHomeStorage(roleid, pinfo->spouse, homeowner, 1, re.money, re.timestamp,
						re.items, re.recycle, re.maxsize);
			}
			else if( tradetype == HOME_STORAGE_CLOSE )
			{
				re.retcode = HomeManager::GetInstance()->CloseStorage(roleid);
			}
			re.recycle.clear();

			HomeHelper::SendProtocolToClient(roleid, re);
			return;
		}

		// 下面是和个人包裹之间的交易 HOME_STORAGE_SAVE or HOME_STORAGE_GET

		//DEBUG_PRINT("hometrade: roleid=%d,tradetype=%d,homeowner=%d,money=%d\n", roleid,tradetype,homeowner,money);
		/*
		   for(std::vector<GRoleInventory>::const_iterator it = items.begin(), ie =items.end(); it != ie; ++it)
		   {
		   const GRoleInventory &inv = (*it);
		   DEBUG_PRINT("hometrade: roleid=%d,tradetype=%d,tid=%d,obj(id=%d,count=%d,pos=%d)\n", roleid,tradetype,homeowner
		   , inv.id, inv.count, inv.pos);
		   }
		 */

		GHomeStorageSyncData data;
		try{
			Marshal::OctetsStream os(syncdata);
			os >> data;
		}catch(Marshal::Exception)
		{
			Log::log(LOG_ERR,"gdelivery::hometrade: unmarshal syncdata failed, roleid=%d", roleid);
			return;
		}

		//UserInfo * pinfo = UserContainer::GetInstance().FindUser( UserContainer::Roleid2Userid(roleid) );
		//if ( NULL!=pinfo && pinfo->status==_STATUS_ONGAME )
		//{
		int retcode = HomeManager::GetInstance()->StorageTrade(data, roleid, pinfo->spouse, homeowner, tradetype,
				money, items, pinfo->linksid, pinfo->localsid, pinfo->user->gs_id);
		if( retcode != ERR_SUCCESS )
			SendErr( retcode, *pinfo, data);
		//}
	}
};

};

#endif
