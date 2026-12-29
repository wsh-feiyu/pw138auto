
#ifndef __GNET_GAMED_HOMEMANAGER_H
#define __GNET_GAMED_HOMEMANAGER_H

#include <stdlib.h>
#include "home.h"
#include "octets.h"
#include "hman.h"
#include "../gdbclient/db_if.h"

namespace GNET
{


// gamed 处理协议的相关函数
void HomeSetWorldInfo(char homeworldid, size_t rows, size_t cols);
void HomeSetInfo(int hid, int owner);
void HomeSetTerrainInfo(int tid, int hid, int timestamp, int xid);
void HomeSetTerrainInfo(int tid, int hid, int timestamp, int xid, const Octets &data);
void HomeRequestTerrainInfo(int tid, int xid);
void HandleHome2GSNotice(int id, Octets &info);
void HandleHomeSyncMatter(unsigned pos);
int HandleRequestItemData(unsigned int id, unsigned int count, GRoleInventory &item);

}

#endif
