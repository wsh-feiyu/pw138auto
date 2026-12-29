
#ifndef __GNET_HOMEMANAGE_HPP
#define __GNET_HOMEMANAGE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "ghomeitem"
#include "homemanager.h"
#include "homehelper.h"
#include "homemanagere.hpp"
#include "homechangere.hpp"
#include "homebriefinfonotice.hpp"
#include "hometerrainbriefinfonotice.hpp"
#include "ghomestorageendsync.hpp"
#include "gproviderserver.hpp"
#include "mapuser.h"

namespace GNET
{

class HomeManage : public GNET::Protocol
{
	#include "homemanage"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		//DEBUG_PRINT("homemanage, type %d, roleid %d, hid %d, param %d, idsize %d\n", managetype, roleid, hid, param, ids.size());
		PlayerInfo * pinfo = UserContainer::GetInstance().FindRole( roleid );
		if ( NULL == pinfo) 
			return;
		HomeManager *hmanager = HomeManager::GetInstance();
		HomeManageRe managere;
		managere.roleid = roleid;
		managere.managetype = managetype;
		managere.hid = hid;
		managere.param = param;
		managere.ids = ids;
		managere.money = money;
		managere.localsid = pinfo->localsid;
		switch( managetype )
		{
		case HOME_MANAGE_LEASE: // buy home
		//case HOME_MANAGE_MERGE: // merge home
		//case HOME_MANAGE_SPLIT: // split home
		//case HOME_MANAGE_FREEZE: // freeze home
		//case HOME_MANAGE_RECOVER: // recover home
		//case HOME_MANAGE_SWAP: // swap home
		case HOME_MANAGE_TRANSFER: // transfer home
			{
				HomeChangeRe re;
				re.roleid = roleid;
				re.managetype = managetype;
				re.money = money;
				re.localsid = pinfo->localsid;

				GHomeStorageSyncData data;
				switch( managetype )
				{
				case HOME_MANAGE_LEASE: // buy home
					{
						try{
							Marshal::OctetsStream os(syncdata);
							os >> data;
							}catch(Marshal::Exception)
						{
							Log::log(LOG_ERR,"gdelivery::homemange: unmarshal syncdata failed, roleid=%d,type=%d", roleid,managetype);
							return;
						}
						re.retcode = hmanager->Lease(roleid, pinfo->name, param, money, data, pinfo->user->gs_id);
						LOG_TRACE("home: buyhome, player:%-10d, tid:0x%08x, money:%-10d, ret:%d", 
							roleid, param, data.money, re.retcode); 
						if( HOME_ERR_SUCCESS != re.retcode )
						{
							re.tid = param;
							GDeliveryServer::GetInstance()->Send( pinfo->linksid, re);
							data.inventory.clear();
							GProviderServer::GetInstance()->DispatchProtocol(pinfo->user->gs_id,
									GHomeStorageEndSync(0,re.retcode,roleid, data));	
						}
					}
					break;
				/*
				case HOME_MANAGE_MERGE: // merge home
					{
						re.retcode = hmanager->MergeHome(roleid, ids, money, data, pinfo->gs_id);
						if( HOME_ERR_SUCCESS != re.retcode )
						{
							re.oldhids = ids;
							GDeliveryServer::GetInstance()->Send( pinfo->sid, re);
							data.inventory.clear();
							GProviderServer::GetInstance()->DispatchProtocol(pinfo->gs_id,
									GHomeStorageEndSync(0,re.retcode,roleid, data));	
						}
					}
					break;
				case HOME_MANAGE_SPLIT: // split home
					{
						re.retcode = hmanager->SplitHome(roleid, hid, param, ids, money, data, pinfo->gs_id);
						if( HOME_ERR_SUCCESS != re.retcode )
						{
							re.oldhids.push_back(hid);
							GDeliveryServer::GetInstance()->Send( pinfo->sid, re);
							data.inventory.clear();
							GProviderServer::GetInstance()->DispatchProtocol(pinfo->gs_id,
									GHomeStorageEndSync(0,re.retcode,roleid, data));	
						}
					}
					break;
				case HOME_MANAGE_SWAP: // swap home
					{
						re.retcode = hmanager->SwapHome(roleid, hid, param, money, data, pinfo->gs_id);
						if( HOME_ERR_SUCCESS != re.retcode )
						{
							re.oldhids.push_back(hid); 
							re.oldhids.push_back(param); 
							GDeliveryServer::GetInstance()->Send( pinfo->sid, re);
							data.inventory.clear();
							GProviderServer::GetInstance()->DispatchProtocol(pinfo->gs_id,
									GHomeStorageEndSync(0,re.retcode,roleid, data));	
						}
					}
					break;
				case HOME_MANAGE_FREEZE: // freeze home
					{
						managere.retcode = hmanager->FreezeHome(roleid, hid, money, data, pinfo->gs_id);
						if( HOME_ERR_SUCCESS != managere.retcode )
						{
							GDeliveryServer::GetInstance()->Send( pinfo->sid, managere);
							data.inventory.clear();
							GProviderServer::GetInstance()->DispatchProtocol(pinfo->gs_id,
									GHomeStorageEndSync(0,managere.retcode,roleid, data));	
						}
					}
					break;
				case HOME_MANAGE_RECOVER: // recover home
					{
						managere.retcode = hmanager->RecoverHome(roleid, pinfo->name, hid, money, data, pinfo->gs_id);
						if( HOME_ERR_SUCCESS != managere.retcode )
						{
							GDeliveryServer::GetInstance()->Send( pinfo->sid, managere);
							data.inventory.clear();
							GProviderServer::GetInstance()->DispatchProtocol(pinfo->gs_id,
									GHomeStorageEndSync(0,managere.retcode,roleid, data));	
						}
					}
					break;
				*/
				/*
				case HOME_MANAGE_TRANSFER: // transfer home
					{
						param = -1;
						if( UserContainer::GetInstance().FindRoleId(name, param) )
        				{
							managere.retcode = hmanager->TransferHome(roleid, managere.hid, param, name, syncdata.size()==0);
							LOG_TRACE("home: transhome, player:%-10d, hid:%6x, dstplayer:%-10d, pwdauth:%d, ret:%d",
								roleid, managere.hid, param, syncdata.size()==0, managere.retcode); 
							if( HOME_ERR_SUCCESS != managere.retcode )
							{
								GDeliveryServer::GetInstance()->Send( pinfo->linksid, managere);
							}
					     }		
					     else
					     {
					        GetRoleId* rpc=(GetRoleId*)Rpc::Call( RPC_GETROLEID,GetRoleIdArg(name) );
				            rpc->save_reason=255; // reason 255 reserved by homemanager
					  		rpc->save_sid = roleid;
							rpc->save_localsid = hid;
							rpc->save_pwdok = syncdata.size()==0;
				        	GameDBClient::GetInstance()->SendProtocol( rpc );
					     }
					}
					break;
				*/
				default:
					break;
				}

			}
			return;
		default:
			break;
		}


		std::vector<int> newhids;
		std::vector<int> modtids;

		std::vector<std::pair<int, int> > mhids;

		switch( managetype ) {
		/*
		case HOME_MANAGE_RELET: // relet home
			{
				managere.retcode = hmanager->ReletHome(roleid, hid, mhids);
			}
			break;
		*/
		case HOME_MANAGE_STARTEDIT: // start editing
			{
				managere.retcode = hmanager->StartEditing(roleid, pinfo->spouse, managere.hid, mhids);
			}
			break;
		case HOME_MANAGE_ENDEDIT: // end editing
			{
				managere.retcode = hmanager->EndEditing(roleid, pinfo->spouse, hid, param, mhids);
			}
			break;
		/*
		case HOME_MANAGE_SETFRIEND: // set spouse and friend
			{
				managere.retcode = hmanager->SetFriends(roleid, hid, param, ids, mhids);
			}
			break;
		*/
		case HOME_MANAGE_DELMSG: // erase message
			{
				managere.retcode = hmanager->EraseMessage(roleid, pinfo->spouse, hid, param, ids);
				managere.ids.swap(ids);
			}
			break;
		case HOME_MANAGE_PUTMSG: // put message
			{
				if( ids.empty() )
				{
					managere.retcode = HOME_ERR_INVAL;
					break;
				}
        		managere.retcode = HomeManager::GetInstance()->PutMessage(roleid, pinfo->spouse, 
            		hid, param, ids, pinfo->name, syncdata);
				managere.syncdata.swap(syncdata);
				managere.ids.swap(ids);
			}
			break;
		case HOME_MANAGE_SETTING: // change home setting
			{
				managere.retcode = hmanager->ChangeSetting(roleid, pinfo->spouse, hid, param, mhids);
			}
			break;
		case HOME_MANAGE_CLEAN:	// do cleaning
			{
				managere.retcode = hmanager->CleanHouse(roleid, pinfo->spouse, hid, param, managere.money);
			}
			break;
		case HOME_MANAGE_MOUNT_ANTIQUE: // mount antique
			{
				managere.retcode = hmanager->MountAntique(roleid, pinfo->spouse, managere.hid, param, managere.ids);
			}
			break;
		case HOME_MANAGE_MOUNT_SHENQI: // mount shenqi
			{
				managere.retcode = hmanager->MountShenqi(roleid, pinfo->spouse, managere.hid, param, managere.ids);
			}
			break;
		case HOME_MANAGE_DISMOUNT_ANTIQUE: // dismount antique
			{
				managere.retcode = hmanager->DismountAntique(roleid, pinfo->spouse, managere.hid, param);
			}
			break;
		case HOME_MANAGE_DISMOUNT_SHENQI: // dismount shenqi
			{
				managere.retcode = hmanager->DismountShenqi(roleid, pinfo->spouse, managere.hid, param);
			}
			break;
		case HOME_MANAGE_GET_PRODUCT: // get product
			{
				managere.retcode = hmanager->GetProduct(roleid, pinfo->spouse, managere.hid, param);
			}
			break;
		case HOME_MANAGE_START_SHENQI: // start shenqi
			{
				managere.retcode = hmanager->StartShenqi(roleid, pinfo->spouse, managere.hid, param, managere.ids);
			}
			break;
		case HOME_MANAGE_STOP_SHENQI: // stop shenqi
			{
				managere.retcode = hmanager->StopShenqi(roleid, pinfo->spouse, managere.hid, param);
			}
			break;
		case HOME_MANAGE_FREEZE: // freeze home
			{
				managere.retcode = hmanager->FreezeHome(roleid, managere.hid, syncdata.size()==0, managere.param);
				LOG_TRACE("home: freezehome, player:%-10d, hid:%6x, pwdauth:%d, ret:%d",
					roleid, managere.hid, syncdata.size()==0, managere.retcode); 
			}
			break;
		case HOME_MANAGE_RECOVER: // recover home
			{
				managere.retcode = hmanager->RecoverHome(roleid, managere.hid);
				LOG_TRACE("home: recoverhome, player:%-10d, hid:%6x, ret:%d",
					roleid, managere.hid, managere.retcode); 
			}
			break;
		default:
			return;
		}
		if( managere.retcode == HOME_ERR_SUCCESS )
		{
			for(std::vector<std::pair<int, int> >::const_iterator it = mhids.begin(), ie = mhids.end(); it != ie; ++it)
				hmanager->GetHomeBriefInfo3(roleid, it->first, -1, managere.mhomes);
		}
		HomeHelper::SendProtocolToClient(roleid, managere);
		if( managere.retcode == HOME_ERR_SUCCESS  && ! mhids.empty() )
		{
			HomeBriefInfoNotice notice;
			notice.clientdata = 0;
			for(std::vector<std::pair<int, int> >::const_iterator it = mhids.begin(), ie = mhids.end(); it != ie; ++it)
			{
				hmanager->GetHomeBriefInfo(roleid, it->first, -1, notice.infos);
		        HomeHelper::HomeBroadcastProtocol(it->second, notice, roleid);
			}
		}
	}
};

};

#endif
