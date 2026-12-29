#ifndef __GNET_GHOMESTORAGEENDSYNC_HPP
#define __GNET_GHOMESTORAGEENDSYNC_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "groleinventory"
#include "ghomestoragesyncdata"
#include "../gdbclient/db_if.h"

void player_end_sync(int role_id, unsigned int money, const GDB::itemlist & item_change_list, bool storesaved);
namespace GNET
{

class GHomeStorageEndSync : public GNET::Protocol
{
	#include "ghomestorageendsync"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		if(retcode==ERR_SUCCESS)
		{
			GDB::itemdata ar[128];
			if(syncdata.inventory.size() > 128)
			{
				Log::log(LOG_ERR,"gamed:: invalid syncdata roleid=%d", roleid);
				return;
			}
			GDB::itemlist list;
			list.list = ar;
			list.count = GDB::convert_item(syncdata.inventory,ar,128);
			if(syncdata.data_mask&PUTROLE_STOREHOUSE)
				player_end_sync(roleid, syncdata.money, list, true);
			else
				player_end_sync(roleid, syncdata.money, list, false);
		}else
		{
			GDB::itemlist list = {0,0};
			player_end_sync(roleid, syncdata.money, list, false);
		}
	}
};

};

#endif
