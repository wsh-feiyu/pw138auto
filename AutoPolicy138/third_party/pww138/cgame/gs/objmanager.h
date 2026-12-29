#ifndef __ONLINEGAME_GS_OBJ_MANAGER_H__
#define __ONLINEGAME_GS_OBJ_MANAGER_H__

#include <set>
#include <vector>
#include <cstdlib>
#include <malloc.h>
#include <timer.h>
#include "object.h"

// GCC16 -Wtemplate-body ä¿®å¤ï¼šSendAppearMsg ç³»åˆ—æ¨¡æ¿ä½“åœ¨è§£ææœŸå¼•ç”¨
// world_manager::GetWorldIndex()ï¼ˆæ­¤æ—¶ world_manager å°šæœªå®šä¹‰ï¼Œä¼šè¢«åˆ¤ incomplete
// å¹¶æŠŠæ¨¡æ¿æ ‡è®°ä¸º erroneousï¼Œå®ä¾‹åŒ–æ—¶æŠ¥ "instantiating erroneous template"ï¼‰ã€‚
// æ”¹ä¸ºè°ƒç”¨æ­¤è½¬å‘å‡½æ•°ï¼Œå®šä¹‰åœ¨ objmanager.cppï¼ˆå±Šæ—¶ worldmanager.h å·²å®Œæ•´ï¼‰ã€‚
int GetWMWorldIndex();

/*
template <int name> bool CheckObjHeartbeat(gobject *obj);
template <> bool CheckObjHeartbeat<0>(gobject * obj)
{
	return (!obj->IsActived() || !obj->imp);
}

template <> bool CheckObjHeartbeat<1>(gobject * obj)
{
	return (!obj->IsActived() || !obj->imp || obj->plane->w_activestate != 1);
}
*/


template <typename T>
struct obj_manager_basic
{
	T *_pool;
	T *_header;
	T *_tail;
	ONET::Thread::Mutex _lock;
	int _count;
	size_t _pool_size;
public:
	obj_manager_basic():_pool(NULL),_header(NULL),_tail(NULL),_count(0),_pool_size(0)
	{}
	~obj_manager_basic()
	{
		//?????????¨ª
		__PRINTINFO("object manager not free member pool yet\n");
	}

	bool Init(size_t size)
	{
		_pool = (T*)calloc(size,sizeof(T));
		size_t i;
		for(i = 0; i < size; i++)
		{
			_pool[i].pPrev = _pool + (i-1);
			_pool[i].pNext = _pool + (i+1);
		}
		_pool[0].pPrev = NULL;
		_pool[size- 1].pNext = NULL;
		_header = _pool;
		_tail = _pool + (size- 1);
		_pool_size = size;
		return true;
	}

	T * GetPool() const { return _pool;}
	T * GetByIndex(size_t index) const { ASSERT(index < _pool_size); return _pool + index; } 
	size_t GetIndex( T * obj) const { return obj - _pool; }

	T * Alloc()
	{
		ONET::Thread::Mutex::Scoped keeper(_lock);
		if(!_header) return NULL;
		T * pObj = _header;
		_header = (T*)_header->pNext;
		if(_header)
		{
			_header->pPrev = NULL;
		}
		else
		{
			_tail = NULL;
		}
		_count ++;
		keeper.Unlock();
		keeper.Detach();
		ASSERT(pObj->pPiece == NULL && !pObj->IsActived());
		
		pObj->Lock();
		ASSERT(pObj->pPiece == NULL && !pObj->IsActived());
		pObj->SetActive();
		return pObj;
	}
	
	void Free(T * pObj)					//???¨®???????¨¢??¡À??????¡§
	{
		ASSERT(pObj->spinlock);
		ASSERT(!pObj->imp);
		if(pObj->IsActived())
		{
			pObj->Clear();
			pObj->ClrActive();
		}

		ONET::Thread::Mutex::Scoped _keeper(_lock);
		if(!_tail)
		{
			_header = _tail = pObj;
			pObj->pPrev = pObj->pNext = NULL;
		}
		else
		{
			_tail->pNext = pObj;
			pObj->pPrev = _tail;
			pObj->pNext = NULL;
			_tail = pObj;
		}
		_count --;
	}

	inline int GetAllocedCount() const 
	{
		return _count;
	}

	inline size_t GetCapacity() const
	{
		return _pool_size;
	}
};

// GCC16: ¨¦???¡§???? helper ??¡ã??????????????¡§ objmanager.cpp???¨¦??????¡§?????¡À???? MSG ?????????¨¦??¨¨?????
// GCC16: éæ¨¡æ¿ helperï¼ˆMSG åœ¨æ­¤å¤„ç†ï¼Œé¿å…æ¨¡æ¿ç±»å†…å®ä¾‹åŒ–é”™è¯¯ï¼‰ï¼Œå®šä¹‰åœ¨ objmanager.cpp
// æ³¨æ„ï¼šä¸èƒ½åŠ  staticï¼ˆå†…éƒ¨é“¾æ¥ä¼šå¯¼è‡´æ¯ä¸ªå®ä¾‹åŒ– TU æ‰¾ä¸åˆ°å®šä¹‰ï¼‰
void heartbeat_dispatch(gobject * obj, int param);

template <typename OBJECT ,size_t MM_HEARTBEAT_TICK, typename Insertor>
class obj_manager : public obj_manager_basic<OBJECT>, public abase::timer_task, public ONET::Thread::Runnable
{
	ONET::Thread::Mutex _lock_change;
	ONET::Thread::Mutex _lock_heartbeat;

	typedef OBJECT T;
	typedef std::set<OBJECT *> 	OBJECT_SET;
	typedef std::map<OBJECT *,int> 	OBJECT_MAP;

	OBJECT_SET		_obj_set;
	OBJECT_MAP		_change_list;
	typename std::set<OBJECT *>::iterator	_cur_cursor;
	T*  			_cur_obj;
	int			_heart_obj_count;

	inline void DoDelete(T * pObj)
	{
		if(_cur_obj == pObj)
		{
			_cur_cursor = _obj_set.find(_cur_obj);
			++_cur_cursor;
			if(_cur_cursor == _obj_set.end())
			{
				_cur_obj = NULL;
			}
			else
			{
				_cur_obj = *_cur_cursor;
			}
		}

		if(!_obj_set.erase(pObj))
		{
			ASSERT(false);
		}
	}

	inline void DoInsert(T * pObj)
	{
		if(!_obj_set.insert(pObj).second)
		{
			//???¨¤??????¡À¡§???¨ª?¨®
			//????release¡ã?????????¡ã¨¬??
			ASSERT(false);
		}
	}

	void DoChange()
	{
		ONET::Thread::Mutex::Scoped keeper(_lock_change);
		typename std::map<OBJECT *,int>::const_iterator it = _change_list.begin();
		for(;it != _change_list.end(); ++it)
		{
			if(!it->second) continue;
			ASSERT(it->second == -1 || it->second == 1);
			if(it->second > 0)
			{
				DoInsert(it->first);
				
			}
			else
			{
				DoDelete(it->first);
			}
		}
		_change_list.clear();
	}

	void CollectHeartbeatObject(std::vector<T *> &list)
	{
		DoChange();
		int size = _obj_set.size();
		_heart_obj_count += size;
		if(size == 0)
		{
			_heart_obj_count = 0;
			_cur_obj = NULL;
			return ;
		}

		typename std::set<OBJECT *>::iterator	end = _obj_set.end();
		if(_cur_obj == NULL)
		{
			_cur_cursor = end;
		}
		else
		{
			_cur_cursor = _obj_set.find(_cur_obj);
		}
#ifdef _DEBUG
		int idle_count = 0;
#endif
		
		list.reserve(size / MM_HEARTBEAT_TICK + 5);
		for(;_heart_obj_count >= (int)MM_HEARTBEAT_TICK; _heart_obj_count -= (int)MM_HEARTBEAT_TICK)
		{
			if(_cur_cursor == end)
			{
				_cur_cursor = _obj_set.begin();
			}

			_cur_obj = *_cur_cursor;

			//?????????¨®????????????¡À¨ª??
#ifdef _DEBUG
			idle_count += Insertor::push_back(list,_cur_obj);
#else
			Insertor::push_back(list,_cur_obj);
#endif
			++_cur_cursor;
		}
		if(_cur_cursor != end)
		{
			_cur_obj = *_cur_cursor;
		}
		else
		{
			_cur_obj = NULL;
		}
		
	}
public:
	obj_manager():_cur_obj(NULL),_heart_obj_count(0)
	{}
	~obj_manager()
	{
		//????????¡¤?timer????¡¤??????¨¢¡À¡§?¨ª??
		//RemoveTimer();
	}
	
	bool Init(size_t size)
	{
		obj_manager_basic<OBJECT>::Init(size);
		
		//??world???????¡§???¡Â??Run???????????¡§?¡À??
		//int rst = SetTimer(g_timer,1,0);
		//ASSERT(rst >=0);
		return true;
	}
	
	void Insert(T * pObj)
	{
	/*
		ONET::Thread::Mutex::Scoped keeper(_lock_insert);
		_ins_list.push_back(pObj);
		*/
		ONET::Thread::Mutex::Scoped keeper(_lock_change);
		_change_list[pObj] ++;
	}

	void Remove(T * pObj)
	{
	/*
		ONET::Thread::Mutex::Scoped keeper(_lock_delete);
		_del_list.push_back(pObj);
		*/
		ONET::Thread::Mutex::Scoped keeper(_lock_change);
		int & t = _change_list[pObj];
		t --;
		ASSERT(t == -1 || t == 0);	//0??????????
	}
	

	void OnHeartbeat()
	{

		ONET::Thread::Mutex::Scoped keeper(_lock_heartbeat);
		std::vector<T *> list;
		CollectHeartbeatObject(list);
		keeper.Unlock();
		keeper.Detach();
		if(!list.size()) return;

		auto it = list.begin();
		auto end = list.end();
		for(;it != end; ++it)
			heartbeat_dispatch(*it, MM_HEARTBEAT_TICK/TICK_PER_SEC);
	}

	virtual void Run()
	{
		OnHeartbeat();
	}


protected:
	
	void OnTimer(int index,int rtimes)
	{
		ONET::Thread::Pool::AddTask(this);
	}
};

class extern_object_manager: public abase::timer_task, public ONET::Thread::Runnable
{
public:
	struct object_appear
	{
		float body_size;
		int race;
		int faction;
		int level;
		int hp;
		int state;
		int where;
	};
	struct object_entry
	{
		int id;
		A3DVECTOR pos;
		float body_size;
		int race;
		int faction;
		int level;
		int hp;
		int ttl;
		int state;
		int where;
	};
	enum
	{
		NORMAL_TTL = 4
	};

private:
	typedef std::map<int, object_entry> OBJECT_MAP;
	OBJECT_MAP _map;
	ONET::Thread::Mutex _lock;
	int _heartbeat_counter;

public:
	extern_object_manager()
	{
		_heartbeat_counter = 0;
	}

	void Refresh(int id, const A3DVECTOR &pos, const object_appear & obj)	//??????????
	{
		ONET::Thread::Mutex::Scoped keeper(_lock);
		object_entry & ent = _map[id];
		ent.id = id;
		ent.pos = pos;
		ent.body_size = obj.body_size;
		ent.race = obj.race;
		ent.faction = obj.faction;
		ent.level = obj.level;
		ent.hp = obj.hp;
		ent.where = obj.where;
		ent.state = obj.state;
		ent.ttl = NORMAL_TTL;
	}

	void RefreshHP(int id, const A3DVECTOR & pos, int hp)
	{
		ONET::Thread::Mutex::Scoped keeper(_lock);
		OBJECT_MAP::iterator it= _map.find(id);
		if(it != _map.end())
		{
			object_entry & ent = it->second;
			ent.pos = pos;
			ent.hp = hp;
			if(ent.hp == 0)
			{
				ent.state = 1;
			}
			else
			{
				ent.state = 0;
			}
			ent.ttl = NORMAL_TTL;
		}
	}

	void RemoveObject(int id)
	{
		ONET::Thread::Mutex::Scoped keeper(_lock);
		_map.erase(id);
	}

	int QueryServer(int id)
	{
		ONET::Thread::Mutex::Scoped keeper(_lock);
		OBJECT_MAP::iterator it= _map.find(id);
		if(it != _map.end())
		{
			return (int)it->second.where;
		}
		else
		{
			return -1;
		}
	}
	template <typename INFO>
	bool QueryObject(int id, INFO & info)
	{
		ONET::Thread::Mutex::Scoped keeper(_lock);
		OBJECT_MAP::iterator it= _map.find(id);
		if(it == _map.end())
		{
			return false;
		}
		const object_entry & ent = it->second;
		info.pos = ent.pos;
		info.body_size = ent.body_size;
		info.race = ent.race;
		info.faction = ent.faction;
		info.hp = ent.hp;
		info.mp = 0;
		info.state = ent.state?gactive_object::STATE_ZOMBIE:0x01;
		return true;
		
	}

	bool Init();
protected:
	friend class world;
	virtual void Run();
	void OnTimer(int index,int rtimes);
public:
	void RunTick()
	{	
		int rst = interlocked_increment(&_heartbeat_counter);
		if((rst & 0xFF) == 0)	//??256??tick????????Run??????12.5??????
		{
			Run();
		}
	}

	template<int foo>
	static void SendAppearMsg(world *pPlane,gnpc* pNPC,slice * pPiece)
	{
		object_appear app;
		app.body_size = pNPC->body_size;
		app.race = pNPC->tid;
		app.faction = pNPC->base_info.faction;
		app.level= pNPC->base_info.level;
		app.hp= pNPC->base_info.hp;
		app.state = pNPC->IsZombie();
		app.where = GetWMWorldIndex();
		MSG msg;
		BuildMessage(msg,GM_MSG_EXTERN_OBJECT_APPEAR,XID(GM_TYPE_BROADCAST,-1),pNPC->ID,
				pNPC->pos,0,&app,sizeof(app));
		pPlane->BroadcastSvrMessage(pPiece->slice_range,msg,GRID_SIGHT_RANGE);	//???????¡ã??????¡¤??¡ì
	}

	template<int foo>
	static void SendAppearMsg(world *pPlane,gmatter* pMatter,slice * pPiece)
	{
		object_appear app;
		app.body_size = pMatter->body_size;
		app.race = pMatter->matter_type;
		app.faction = 0;
		app.level= 0;
		app.hp= 0;
		app.state = 0;
		app.where = GetWMWorldIndex();
		MSG msg;
		BuildMessage(msg,GM_MSG_EXTERN_OBJECT_APPEAR,XID(GM_TYPE_BROADCAST,-1),pMatter->ID,
				pMatter->pos,0,&app,sizeof(app));
		pPlane->BroadcastSvrMessage(pPiece->slice_range,msg,GRID_SIGHT_RANGE);	//???????¡ã??????¡¤??¡ì
	}
	
	template<int foo>
	static void SendAppearMsg(world *pPlane, gplayer* pPlayer,slice * pPiece)
	{
		object_appear app;
		app.body_size = pPlayer->body_size;
		app.race = pPlayer->base_info.race;
		app.faction = pPlayer->base_info.faction;
		app.level= pPlayer->base_info.level;
		app.hp= pPlayer->base_info.hp;
		app.state = pPlayer->IsZombie();
		app.where = GetWMWorldIndex();
		MSG msg;
		BuildMessage(msg,GM_MSG_EXTERN_OBJECT_APPEAR,XID(GM_TYPE_BROADCAST,-1),pPlayer->ID,
				pPlayer->pos,0,&app,sizeof(app));
		pPlane->BroadcastSvrMessage(pPiece->slice_range,msg,GRID_SIGHT_RANGE);	//???????¡ã??????¡¤??¡ì
	}

	template<int foo>
	static void SendDisappearMsg(world *pPlane,gobject* pObj,slice * pPiece)
	{
		MSG msg;
		BuildMessage(msg,GM_MSG_EXTERN_OBJECT_DISAPPEAR,XID(GM_TYPE_BROADCAST,-1),pObj->ID,
				pObj->pos);
		pPlane->BroadcastSvrMessage(pPiece->slice_range,msg,GRID_SIGHT_RANGE);	//???????¡ã??????¡¤??¡ì
	}

	template<int foo>
	static void SendRefreshMsg(world *pPlane,gobject * pObj, int hp,slice * pPiece)
	{
		MSG msg;
		BuildMessage(msg,GM_MSG_EXTERN_OBJECT_REFRESH,XID(GM_TYPE_BROADCAST,-1),pObj->ID,
				pObj->pos,hp);
		pPlane->BroadcastSvrMessage(pPiece->slice_range,msg,GRID_SIGHT_RANGE);	//???????¡ã??????¡¤??¡ì
	}

};

#endif

