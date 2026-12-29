#ifndef __GNET_CLSCONFIGCHECK_H
#define __GNET_CLSCONFIGCHECK_H

#include "storage.h"
#include "log.h"
#include "roleid"

namespace GNET
{
inline StorageEnv::Storage *RequireGameStorage(const char *name)
{
	StorageEnv::Storage *storage = StorageEnv::GetStorage(name);
	if (!storage)
	{
		Log::log(LOG_ERR, "GameDB missing required Storage table '%s'; check storage tables configuration.", name);
		throw DbException(DB_NOTFOUND);
	}
	return storage;
}

inline const char *ClsTableName(unsigned int index)
{
	static const char *names[] = { "base", "status", "inventory", "equipment",
		"taskinventory", "storehouse", "task", "taskcomplete", "taskfinishtime" };
	return names[index];
}

// 0: empty, 1: complete, -1: interrupted/incomplete or unavailable.
inline int CheckClsConfigState()
{
	try
	{
		StorageEnv::CommonTransaction txn;
		StorageEnv::Storage *tables[9];
		for (unsigned int t = 0; t < 9; ++t) tables[t] = RequireGameStorage(ClsTableName(t));
		unsigned int found = 0;
		for (unsigned int id = 16; id < 32; ++id)
			for (unsigned int t = 0; t < 9; ++t)
			{
				Octets value;
				if (tables[t]->find(Marshal::OctetsStream() << RoleId(id), value, txn)) ++found;
			}
		if (found == 0) return 0;
		if (found == 144) return 1;
		Log::log(LOG_ERR, "ClsConfig incomplete initialization: %u/144 records in role slots 16..31; refusing automatic repair or overwrite.", found);
	}
	catch (DbException e) { Log::log(LOG_ERR, "ClsConfig validation failed: %s", e.what()); }
	catch (...) { Log::log(LOG_ERR, "ClsConfig validation failed: unreadable template records."); }
	return -1;
}
}
#endif
