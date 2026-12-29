#ifndef __GNET_AUTOHOME
#define __GNET_AUTOHOME

namespace GNET
{

struct _HOMEACTIONCHANGE
{
	int		nElementID;
	int		nCount;
};

bool AutohomeInit(const char *, const char*);
bool GetActionList(const char *, int,  _HOMEACTIONCHANGE**, int*);
bool AutohomeChanges(const char *, int, const char *, int, _HOMEACTIONCHANGE**, int*);
bool GetHomeKeeperPos(int tid, const char*, int, float* , float* , float*, unsigned char* , unsigned char* );
bool IsHomeActionDataValid(const char* pActionMem, int nSize);

};

#endif
