#ifndef __GNET_CLSCONFIG_H
#define __GNET_CLSCONFIG_H

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "log.h"

#include "dbbuffer.h"

#include "roleid"
#include "grolebase"
#include "grolestatus"
#include "groleinventory"
#include "grolestorehouse"
#include "groledetail"
#include "groledetail2"
#include "groletableclsconfig"
#include "clsconfigcheck.h"
#include <fstream>

namespace GNET
{
inline bool CheckpointClsConfig()
{
#ifdef USE_WDB
	return StorageEnv::checkpoint();
#else
	StorageEnv::checkpoint();
	return true;
#endif
}

bool ImportClsConfig( )
{
	int state = CheckClsConfigState();
	if (state == 1)
	{
		Log::log(LOG_INFO, "ClsConfig already complete; preserving existing templates.");
		return true;
	}
	if (state != 0) return false;
	if (access("./clsconfig", R_OK) != 0)
	{
		Log::log(LOG_ERR, "ClsConfig seed ./clsconfig is missing or unreadable; no templates created.");
		return false;
	}
	try { StorageEnv::CommonTransaction txn; RequireGameStorage("clsconfig"); }
	catch (DbException) { return false; }
	std::string datadir = StorageEnv::get_datadir();
	if (!CheckpointClsConfig()) return false;
	StorageEnv::Close();
	std::string clsconfigfile = datadir + "/clsconfig";
	bool copied = false;
	{
		std::ifstream source("./clsconfig", std::ios::binary);
		std::ofstream target((clsconfigfile + ".import").c_str(), std::ios::binary | std::ios::trunc);
		if (source && target)
		{
			target << source.rdbuf();
			target.flush();
			copied = !source.bad() && target.good();
			target.close();
			copied = copied && !target.fail();
		}
	}
	if (copied)
	{
#ifdef _WIN32
		copied = MoveFileExA((clsconfigfile + ".import").c_str(), clsconfigfile.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
		copied = rename((clsconfigfile + ".import").c_str(), clsconfigfile.c_str()) == 0;
#endif
	}
	if (!StorageEnv::Open())
	{
		Log::log(LOG_ERR, "ClsConfig import failed: cannot reopen Storage environment.");
		return false;
	}
	if (!copied)
	{
		Log::log(LOG_ERR, "ClsConfig import failed: seed copy/rename failed.");
		return false;
	}
	try
	{
		StorageEnv::CommonTransaction txn;
		StorageEnv::Storage *seed = RequireGameStorage("clsconfig");
		StorageEnv::Storage *tables[9];
		for (unsigned int t = 0; t < 9; ++t) tables[t] = RequireGameStorage(ClsTableName(t));
		seed->SetCompressor(new StorageEnv::NullCoder(), new StorageEnv::NullCoder());
		Octets values[16][9];
		try
		{
			for (unsigned int id = 16; id < 32; ++id)
			{
				GRoleTableClsconfig cls;
				Octets raw = seed->find(Marshal::OctetsStream() << RoleId(id), txn);
				Marshal::OctetsStream(raw) >> cls;
				Octets canonical = Marshal::OctetsStream() << cls;
				// 原版未选用的职业槽允许无技能；当前十职业选用槽必须有真实初始技能。
				bool selected = id == 16 || id == 19 || id == 20 || id == 23 || id == 24 ||
					id == 27 || id == 28 || id == 31 || id == 18 || id == 17;
				if (canonical != raw || cls.version != 1 || (selected && cls.status.skills.size() == 0) || cls.status.property.size() == 0 || cls.status.level < 1)
				{
					Log::log(LOG_ERR, "ClsConfig incompatible/incomplete seed roleid=%u (version/layout/skills/property/level).", id);
					throw DbException(DB_OLD_VERSION);
				}
				values[id-16][0] = Marshal::OctetsStream() << cls.base;
				values[id-16][1] = Marshal::OctetsStream() << cls.status;
				values[id-16][2] = Marshal::OctetsStream() << cls.inventory;
				values[id-16][3] = Marshal::OctetsStream() << cls.equipment;
				values[id-16][4] = Marshal::OctetsStream() << cls.taskinventory;
				values[id-16][5] = Marshal::OctetsStream() << cls.storehouse;
				values[id-16][6] = cls.task_data;
				values[id-16][7] = cls.task_complete;
				values[id-16][8] = cls.task_finishtime;
			}
			for (unsigned int id = 16; id < 32; ++id)
				for (unsigned int t = 0; t < 9; ++t)
				{
					Marshal::OctetsStream key;
					key << RoleId(id);
					tables[t]->insert(key, values[id-16][t], txn, DB_NOOVERWRITE);
					Octets actual;
					if (!tables[t]->find(key, actual, txn) || actual != values[id-16][t])
						throw DbException(DB_VERIFY_BAD);
				}
		}
		catch (...) { txn.abort(); throw; }
	}
	catch (DbException e) { Log::log(LOG_ERR, "ClsConfig import failed: %s", e.what()); return false; }
	catch (...) { Log::log(LOG_ERR, "ClsConfig import failed: incompatible seed or storage error."); return false; }
	if (!CheckpointClsConfig())
	{
		Log::log(LOG_ERR, "ClsConfig import failed: checkpoint failed.");
		return false;
	}
	Log::log(LOG_INFO, "ClsConfig imported: 16 roles, 9 tables, 144 records.");
	return true;
}
void ExportClsConfig( )
{
	std::string datadir = StorageEnv::get_datadir();
	std::string clsconfigfile = datadir + "/clsconfig";

	unsigned int roleid;
	for( roleid = 16; roleid<32; roleid ++ )
	{
		Marshal::OctetsStream key, value_all, value_base, value_status,
							value_inventory, value_equipment, value_taskinventory, value_storehouse;
		GRoleTableClsconfig	clsconfig;

		try
		{
			StorageEnv::Storage * pclsconfig = RequireGameStorage("clsconfig");
			StorageEnv::Storage * pbase = RequireGameStorage("base");
			StorageEnv::Storage * pstatus = RequireGameStorage("status");
			StorageEnv::Storage * pinventory = RequireGameStorage("inventory");
			StorageEnv::Storage * pequipment = RequireGameStorage("equipment");
			StorageEnv::Storage * ptaskinventory = RequireGameStorage("taskinventory");
			StorageEnv::Storage * pstorehouse = RequireGameStorage("storehouse");
			StorageEnv::Storage * ptask = RequireGameStorage("task");
			StorageEnv::Storage * ptaskcomplete = RequireGameStorage("taskcomplete");
			StorageEnv::Storage * ptaskfinishtime = RequireGameStorage("taskfinishtime");
			pclsconfig->SetCompressor( new StorageEnv::NullCoder(), new StorageEnv::NullCoder() );
			StorageEnv::CommonTransaction txn;
			try
			{
				key << RoleId(roleid);
				if( pbase->find( key, value_base, txn ) )
					value_base >> clsconfig.base;

				if( pstatus->find( key, value_status, txn ) )
					value_status >> clsconfig.status;

				if( pinventory->find( key, value_inventory, txn ) )
					value_inventory >> clsconfig.inventory;

				if( pequipment->find( key, value_equipment, txn ) )
					value_equipment >> clsconfig.equipment;

				if( ptaskinventory->find( key, value_taskinventory, txn ) )
					value_taskinventory >> clsconfig.taskinventory;

				if( pstorehouse->find( key, value_storehouse, txn ) )
					value_storehouse >> clsconfig.storehouse;

				ptask->find( key, clsconfig.task_data, txn );
				ptaskcomplete->find( key, clsconfig.task_complete, txn );
				ptaskfinishtime->find( key, clsconfig.task_finishtime, txn );

				value_all << clsconfig;
				pclsconfig->insert( key, value_all, txn );
			}
			catch ( DbException e ) { throw; }
			catch ( ... )
			{
				DbException ee( DB_OLD_VERSION );
				txn.abort( ee );
				throw ee;
			}
		}
		catch ( DbException e )
		{
			Log::log( LOG_ERR, "SaveClsConfig, roleid=%d, what=%s\n", roleid, e.what() );
		}
	}

	StorageEnv::checkpoint();
	system( ("/bin/cp -f " + clsconfigfile + " ./clsconfig").c_str() );
	Log::log( LOG_INFO, "ClsConfig Exported ." );
}

void ClearClsConfig( )
{
	unsigned int roleid;
	for( roleid = 16; roleid<32; roleid ++ )
	{
		Marshal::OctetsStream key;
		key << RoleId(roleid);

		try
		{
			StorageEnv::Storage * pbase = RequireGameStorage("base");
			StorageEnv::Storage * pstatus = RequireGameStorage("status");
			StorageEnv::Storage * pinventory = RequireGameStorage("inventory");
			StorageEnv::Storage * pequipment = RequireGameStorage("equipment");
			StorageEnv::Storage * ptaskinventory = RequireGameStorage("taskinventory");
			StorageEnv::Storage * pstorehouse = RequireGameStorage("storehouse");
			StorageEnv::Storage * ptask = RequireGameStorage("task");
			StorageEnv::Storage * ptaskcomplete = RequireGameStorage("taskcomplete");
			StorageEnv::Storage * ptaskfinishtime = RequireGameStorage("taskfinishtime");
			StorageEnv::CommonTransaction txn;

			pbase->del( key, txn );
			pstatus->del( key, txn );
			pinventory->del( key, txn );
			pequipment->del( key, txn );
			ptaskinventory->del( key, txn );
			pstorehouse->del( key, txn );
			ptask->del( key, txn );
			ptaskcomplete->del( key, txn );
			ptaskfinishtime->del( key, txn );
		}
		catch ( DbException e )
		{
			Log::log( LOG_ERR, "ClearClsConfig, roleid=%d, what=%s\n", roleid, e.what() );
		}
	}

	StorageEnv::checkpoint();
}

}

#endif
