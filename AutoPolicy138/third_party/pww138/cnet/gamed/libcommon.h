#ifndef __GNET_LIBCOMMON_H
#define __GNET_LIBCOMMON_H

#include "../gdbclient/db_if.h" //for struct itemdata
#include "groleinventory"
#include "grolestorehouse"
#include "grolestorehouse2"
#include "gmailsyncdata"
#include "ghomestoragesyncdata"
namespace GNET
{
	static void CvtItm2Ivry( const GDB::itemdata* list, size_t size, GRoleInventoryVector& inventory )
	{
		for ( size_t i=0;i<size;++i )
		{
			inventory.add(
				GRoleInventory(
					list[i].id,
					list[i].index,
					list[i].count,
					list[i].max_count,
					0,//container_id, 0 means Normal Package
					Octets( list[i].data,list[i].size ),
					list[i].guid1,
					list[i].guid2,
					list[i].mask,
					list[i].proctype
				)	
			);
		}
	}
	static bool GetInventory( GRoleInventoryVector& inventory,object_interface& obj_if )
	{
		size_t inv_size=obj_if.GetInventorySize();
		int item_size=0;
		GDB::itemdata list[inv_size];
		if ( (item_size=obj_if.GetInventoryDetail(&list[0],inv_size))<0 )
		   	return false;
		CvtItm2Ivry( &list[0],item_size,inventory );
		return true;
	}

	static bool GetEquipment( GRoleInventoryVector& equipment,object_interface& obj_if )
	{       
		size_t equip_size = obj_if.GetEquipmentSize();
		int item_size=0;
		GDB::itemdata list[equip_size];
		if ( (item_size=obj_if.GetEquipmentDetail(&list[0],equip_size))<0 )
			return false;
		CvtItm2Ivry( &list[0],item_size,equipment);
		return true;
	}
	
	static bool GetStorehouse( GRoleStorehouse& store,GRoleStorehouse2& store2,object_interface& obj_if )
	{
		store.money = obj_if.GetTrashBoxMoney();
		{
			size_t size = obj_if.GetTrashBoxCapacity();
			GDB::itemdata list[size];
			int item_size=0;
			if ( (item_size=obj_if.GetTrashBoxDetail(list,size))<0 )
				return false;
			CvtItm2Ivry( list,item_size,store.inv);
		}
		{
			size_t size = obj_if.GetTrashBox2Capacity();
			store2.rune_size = size;
			GDB::itemdata list[size];
			int item_size=0;
			if ( (item_size=obj_if.GetTrashBox2Detail(list,size))<0 )
				return false;
			CvtItm2Ivry( list,item_size,store2.rune);
		}
		{
			size_t size = obj_if.GetTrashBox3Capacity();
			store2.skyrim_size = size;
			GDB::itemdata list[size];
			int item_size=0;
			if ( (item_size=obj_if.GetTrashBox3Detail(list,size))<0 )
				return false;
			CvtItm2Ivry( list,item_size,store2.skyrim);
		}
		
		return true;
	}

	static bool GetSyncData(GMailSyncData& data, object_interface& obj_if)
	{
		data.money = obj_if.GetMoney();
		data.inv_size = obj_if.GetInventorySize();
		data.storesize = obj_if.GetTrashBoxCapacity();
		data.timestamp = obj_if.InceaseDBTimeStamp();
		if (!GetInventory(data.inventory,obj_if)) 
			return false;
		if (!GetEquipment(data.equipment,obj_if))
            return false;
		if(obj_if.IsTrashBoxModified())
		{
			data.data_mask = PUTROLE_MAIL_SYNC;
			if(!GetStorehouse(data.storehouse,data.storehouse2,obj_if)) 
				return false;
		}else
			data.data_mask = (PUTROLE_MONEY|PUTROLE_INVENTORY|PUTROLE_EQUIPMENT);
		return true;
	}

	static bool GetHomeSyncData(GHomeStorageSyncData& data, object_interface& obj_if)
	{
		data.money = obj_if.GetMoney();
		data.inv_size = obj_if.GetInventorySize();
		data.storesize = obj_if.GetTrashBoxCapacity();
		data.timestamp = obj_if.InceaseDBTimeStamp();
		if (!GetInventory(data.inventory,obj_if)) 
			return false;
		if (!GetEquipment(data.equipment,obj_if))
            return false;
		if(obj_if.IsTrashBoxModified())
		{
			data.data_mask = PUTROLE_HOMESTORAGE_SYNC;
			if(!GetStorehouse(data.storehouse,data.storehouse2,obj_if)) 
				return false;
		}else
			data.data_mask = (PUTROLE_MONEY|PUTROLE_INVENTORY|PUTROLE_EQUIPMENT);
		return true;
	}

}
#endif
