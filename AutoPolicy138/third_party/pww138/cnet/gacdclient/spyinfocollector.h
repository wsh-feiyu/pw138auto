#ifndef __GNET_SPYINFOCOLLECTOR_H
#define __GNET_SPYINFOCOLLECTOR_H

#include "octets.h"
#include <vector>
#include <map>

namespace GNET
{

class SpyInfoCollector
{

	typedef std::map<int, Octets> FragMap;

	struct SpyInfo
	{
		int id;
		int count;
		FragMap frags;
	};

	struct SpyId
	{
		int roleid;
		int id;
		SpyId() : roleid(0), id(0) { }
		SpyId(int r, int i) : roleid(r), id(i) { }
		bool operator<(const SpyId &rhs) const
		{
			return roleid < rhs.roleid || roleid == rhs.roleid && id < rhs.id;
		}
	};

	typedef std::map<SpyId, SpyInfo> Map;

	static SpyInfoCollector instance;
	SpyInfoCollector() { }

	Map map;

public:
	static SpyInfoCollector* GetInstance() { return &instance; }
	void Collect(int roleid, Octets &info);
};

};

#endif
