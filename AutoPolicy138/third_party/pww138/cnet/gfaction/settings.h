#ifndef __GNET_SETTINGS_H
#define __GNET_SETTINGS_H

namespace GNET
{
	class FactionConfig{
	public:
		enum{
			MAX_LEVEL        = 2,
			MAX_TERRITORY    = 43,
		};
		static int UpgradeCost(int level);
		static int MaxMember(int level);
		static int MaxRole(int role);
		static int GetAllianceTime(int duration);
		static int GetHostileTime(int duration);
		static int GetAllianceDp(int duration);
		static int GetHostileDp(int duration);
		static unsigned int GetAllianceMoney(int duration);
		static unsigned int GetHostileMoney(int duration);
	};


}
#endif
