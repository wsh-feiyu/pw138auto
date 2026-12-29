#ifndef __GNET_ZONESTATUSMANAGER_HPP
#define __GNET_ZONESTATUSMANAGER_HPP

#include <map>
#include <vector>

namespace GNET
{

class ZoneStatusManager 
{
	static ZoneStatusManager instance;
	struct ZoneStatus
	{
		int zone_id;
		int user_count;
		int online_count;
	};
	typedef std::map<int, ZoneStatus> ZoneStatusMap;
	ZoneStatusMap zone_status_map;
public:

	void SetZoneUserNumber(int _zone_id, int _user_count, int _online_count);
	std::vector<int> GetZoneUserNumber() const;

	void TimerUpdate();
	static ZoneStatusManager *GetInstance() { return &instance; }
};

};
#endif
