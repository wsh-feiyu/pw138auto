
#ifndef __GNET_GAMED_HOMEMAN_H
#define __GNET_GAMED_HOMEMAN_H

#include <stdlib.h>
#include <vector>

namespace GDB
{
	struct itemdata;
}

namespace GNET
{

enum 
{
	HOME_MATTER_MATTER = 0,
	HOME_MATTER_ANTIQUE = 1,
	HOME_MATTER_SHENQI = 2,
	HOME_MATTER_PEIFANG = 3,
};

struct HomeMatter
{
	unsigned id;
	int type; // 0 
	void *buf;
	size_t size;
};

// gs 可以调用的接口
void HomeDataTransOver();
void HomeRequestTerrainInfo(int tid);
void HomeRequestInfo(int hid);
void EnumHomeWorldTID(int hwid, int rows, int cols, void(*callback)(void * arg, int tid), void * arg);


// gs 需要实现的接口
void HomeWorldInfo(char homeworldid, size_t rows, size_t cols); 
void HomeTerrainInfo(int tid, int hid);
void HomeTerrainInfo(int tid, int hid, const void *buffer, size_t size);
void HomeInfo(int hid, int owner);
void HomeStatusChange(int hid, int oldstatus, int newstatus, int roleid, float x=0, float y=0, float z=0);

void HomeSyncMatterData(std::vector<HomeMatter> &v);
bool HomeRequestItem(unsigned int id, unsigned int count, GDB::itemdata &itemdata, std::vector<char> &buffer);

}

#endif
