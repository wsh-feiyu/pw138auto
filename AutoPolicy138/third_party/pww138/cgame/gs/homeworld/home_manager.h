#ifndef __ONLINEGAME_GS_HOME_MANAGER_H__
#define __ONLINEGAME_GS_HOME_MANAGER_H__

#include <octets.h>
#include <spinlock.h>
#include <vector.h>
#include <map>
#include <string>

#include <common/types.h>
#include "home_terrain.h"
#include "AutoSceneSvr.h"
/*
	这个类只维护地块信息，不维护家园和玩家的对应，也不维护家园管家数据等
*/

class home_world_manager;
class home_manager
{
	struct TerrainRecvInfo
	{
		int tid;
		int hid;
		abase::octets os;
		bool use_data;
		TerrainRecvInfo():tid(-1),hid(-1),use_data(true){}
	};

	struct TerrainNode
	{
		int lock;
		int tid;
		int hid;
		abase::octets data;
		TerrainNode():lock(0), tid(-1), hid(-1) {}
	};

	typedef std::map<int, TerrainRecvInfo> RECV_LIST;
	typedef std::map<int, TerrainNode> HOME_MAP;

	int _hw_id;
	int _hw_rows;
	int _hw_cols;
	RECV_LIST _recv_list;
	HOME_MAP _home_map;
	int _recv_lock;
	int _map_lock;
	int _heartbeat_lock;
	size_t _recv_terrain_count;
	HomeTerrain _home_terrain;
	CAutoScene _home_scene;
	bool _init_complete;

	int MakeTID(int h,int r,int l)
	{
		return (h<<24) |  (r <<8) | l;
	}

	void InitTID(int tid)
	{
		_home_map[tid].tid = tid;
	}

	static void EnumTIDOnInit(void * __this, int tid)
	{
		((home_manager*)__this)->InitTID(tid);
	}
private:
	void UpdateRecvInfo(RECV_LIST & list,home_world_manager * parent);
	inline TerrainNode * GetTerrainNode(int tid)
	{
		spin_autolock keeper(_map_lock);		//其实这个锁不加也未尝不可 $$$
		HOME_MAP::iterator it = _home_map.find(tid);
		if(it == _home_map.end()) return NULL;
		return &(it->second);
	}

	inline int GetHID(int tid)
	{
		spin_autolock keeper(_map_lock);
		HOME_MAP::iterator it = _home_map.find(tid);
		if(it == _home_map.end()) return 0;
		return it->second.hid;
	}

	inline bool GetButlerPos(int tid, A3DVECTOR & pos, unsigned char & dir)
	{
		pos.x = pos.y = pos.z = 0;
		if(GetTerrainType(tid) != NHDT_ACTION) return false;
		TerrainNode * pNode = GetTerrainNode(tid);
		if(!pNode) return false;

		CAutoScene::HOMENETDATA data;
		data.nTerrainID = tid;
		data.nHomeID  = pNode->hid;
		data.nSize = pNode->data.size();
		data.pData = (const char *)pNode->data.begin();
		if(data.nSize == 0) return false;
		
		pos.y = 0;
		unsigned char dummy;
		return GetScene().GetHomeKeeperPos(tid, data, &pos.x, &pos.z, &dir, &dummy);
	}

	inline CAutoScene & GetScene()
	{
		return _home_scene;
	}

	inline HomeTerrain & GetTerrain()
	{
		return _home_terrain;
	}
	
	friend class home_world_manager;

public:
	home_manager():_hw_id(-1), _hw_rows(-1), _hw_cols(-1),_recv_lock(0),_map_lock(0),_heartbeat_lock(0),_recv_terrain_count(0),_init_complete(false)
	{}
	
	inline bool InitTerrain(const TERRAINCONFIG & config,float xmin, float zmin, float xmax, float zmax)
	{
		return _home_terrain.Init(config, xmin, zmin, xmax, zmax);
	}
	
	inline float GetHeightAt(float x, float z)
	{
		return _home_terrain.GetHeightAt(x,z);
	}

	inline bool IsInitComplete()
	{
		return _init_complete;
	}

	inline int GetWID()
	{
		return _hw_id;
	}

	inline int GetRows()
	{
		return _hw_rows;
	}

	inline int GetCols()
	{
		return _hw_cols;
	}
public:
	bool InitConfig(const char * filename);			//初始化时调用
	bool InitWorldParam(int hw_id, int rows, int cols);	//这个init应当在收到协议时调用
	void RecvTerrain(int tid, int hid, const void *buffer, size_t size, bool use_data);
	void Heartbeat(home_world_manager * parent);
};


#endif

