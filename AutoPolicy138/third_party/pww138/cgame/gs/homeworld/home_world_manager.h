#ifndef __ONLINEGAME_GS_HOME_WORLD_MANAGER_H__
#define __ONLINEGAME_GS_HOME_WORLD_MANAGER_H__

#include "../global_manager.h"
#include "home_manager.h"
#include <homeworld.h>
// v29 åŸç‰ˆç¼ºå¤±ï¼šInitTID ä½¿ç”¨ GNET::TERRAINTYPE/GetTerrainType/TERRAIN_BLOCKï¼Œ
// å®šä¹‰åœ¨ cnet/gamed/home.hï¼ˆåŸæ„å»ºé ä¼ é€’åŒ…å«ï¼›ä¸ netmsg.cpp ä¸€è‡´ç”¨ <home.h> ç» -Icnet/gamed è§£æï¼‰
#include <home.h>

class home_world_manager : public global_world_manager
{
public:
	struct terrain_node 
	{
		int lock;
		int tid;
		int hid;
		bool butler_active;	//
		bool butler_changed;	//
		A3DVECTOR butler_pos;
		unsigned char butler_dir;
		XID butler_id;		//¹Ü¼ÒµÄID Èç¹û¹Ü¼Ò²»´æÔÚ£¬´ËIDÎª·Ç·¨

		terrain_node():lock(0),tid(0),hid(-1),butler_active(0),butler_changed(0),butler_pos(0,0,0),butler_dir(0),butler_id(-1,-1)
		{}

		void Lock() { mutex_spinlock(&lock); }
		void Unlock() { mutex_spinunlock(&lock); }

	};
private:
	class hid_map
	{
		std::map<int,std::vector<int> > _hid_tid_map;
		std::map<int,int> _tid_hid_map;
		int _lock;
		private:
		void AddTid(int hid,int tid)
		{
			std::vector<int> & list = _hid_tid_map[hid];
			for(size_t i = 0; i < list.size(); i ++)
			{
				if(tid == list[i]) return;
			}
			list.push_back(tid);
		}
		
		void DelTid(int hid,int tid)
		{
			std::vector<int> & list = _hid_tid_map[hid];
			for(size_t i = 0; i < list.size(); i ++)
			{
				if(tid == list[i]) 
				{
					list.erase(list.begin() + i);
					return;
				}
			}
			ASSERT(false);//Ä¿Ç°²»Ó¦¸Ã£¬ÒÔºóÉ¾³ıµô $$$$$$$$$$$$
		}

	public:
		hid_map():_lock(0)
		{}

		size_t GetTidList(int hid, int * tid_list, size_t size)
		{
			spin_autolock keeper(_lock);
			std::vector<int> & list = _hid_tid_map[hid];
			size_t i;
			size_t index = 0;
			for(i = 0; i < list.size() && index < size; i ++)
			{
				int tid = list[i];
				tid_list[index] = tid;
				index ++;
			}
			return index;
		}

		void UpdateTerrain(int tid, int hid)
		{
			spin_autolock keeper(_lock);
			int & old_hid = _tid_hid_map[tid];
			if(hid <= 0)
			{
				if(old_hid > 0)
				{
					//do something
					DelTid(old_hid,tid);
					old_hid = hid;
				}
			}
			else
			{
				if(old_hid <= 0)
				{
					AddTid(hid, tid);
				}
				else if(old_hid != hid)
				{
					DelTid(old_hid,tid);
					if(hid > 0) AddTid(hid, tid);
				}
				old_hid = hid;
			}
		}

	};

	hid_map _hid_map;		//hid <--> tid map
	home_manager _home_man;
	bool _home_world_inited;

	int _butler_change_count;
	typedef std::map<int, terrain_node> TERRAIN_MAP;
	TERRAIN_MAP _terrain_man;
	
	
	void InitTID(int tid)
	{
		GNET::TERRAINTYPE t = GNET::GetTerrainType(tid);
		if(t == GNET::TERRAIN_BLOCK)
		{
			//Ö»¼ÓÈë¿éµÄÊı¾İ
			_terrain_man[tid].tid = tid;
		}
	}

	static void EnumTIDOnInit(void * __this, int tid)
	{
		((home_world_manager*)__this)->InitTID(tid);
	}

	void DisableButler(terrain_node * pNode);
	void EnableButler(terrain_node * pNode);
public:
	terrain_node * LockTerrainNode(int tid)
	{
		std::map<int, terrain_node>::iterator it =  _terrain_man.find(tid);
		if(it == _terrain_man.end()) return NULL;

		terrain_node * pNode = & it->second;
		mutex_spinlock(&pNode->lock);
		return pNode;
	}
	
public:
	home_world_manager();

	void UpdateButlerPos(int tid, bool active, const A3DVECTOR &pos, unsigned char dir);
	void CheckButlerChange();

	bool GetBulterPos(int tid, A3DVECTOR & pos)
	{
		terrain_node * pNode= LockTerrainNode(tid);
		if(!pNode) return false;
		if(pNode->butler_active)
		{
			pos = pNode->butler_pos;
			pNode->Unlock();
			return true;
		}
		pNode->Unlock();
		return false;
	}

	inline bool IsInitComplete()
	{
		return _home_man.IsInitComplete();
	}

public:
	virtual float GetHeightAt(float x, float z);
	virtual bool InitTerrain(const TERRAINCONFIG & config,float xmin, float zmin, float xmax, float zmax);
	virtual void Heartbeat();
	
public:	
//¼ÒÔ°Ğ­Òé²Ù×÷
	virtual void HomeInitWorld(int hwid, int rows, int cols);
	virtual void HomeRecvTerrain(int tid, int hid, const void *buffer, size_t size, bool use_data);
	virtual void HomeEditBegin(int hid, int roleid);
	virtual void HomeEditEnd(int hid, int roleid, const A3DVECTOR & pos);
	virtual bool GetTownPosition(gplayer_imp *pImp, const A3DVECTOR &opos, A3DVECTOR &pos, int & tag);
	virtual world_message_handler * CreateMessageHandler();
	virtual bool IsHomeServer() { return true;}
	void GetLogoutPos(gplayer_imp * pImp, int & world_tag ,A3DVECTOR & pos);
};

class home_world_message_handler : public global_world_message_handler
{
public:
	home_world_message_handler(global_world_manager * pManager, world * plane):global_world_message_handler(pManager,plane){}
	virtual int HandleMessage(world * pPlane, const MSG& msg);
	virtual void OnPlayerComeIn(world * pPlane,gplayer_imp * pImp, int src_tag, const A3DVECTOR & source_pos) ;
};

#endif

