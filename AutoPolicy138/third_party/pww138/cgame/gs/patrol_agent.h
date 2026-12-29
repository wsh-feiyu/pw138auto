#ifndef __ONLINE_GAME_GS_PATROL_AGENT_IMP_H__
#define __ONLINE_GAME_GS_PATROL_AGENT_IMP_H__

#include "config.h"
#include "aipolicy.h"
#include "worldmanager.h"

class base_patrol_agent : public patrol_agent
{
protected:
	int _index;
	int _type;	//0 不循环 1 往复 2 循环
	path_manager::single_path * _path;
public:
	DECLARE_SUBSTANCE(base_patrol_agent);
	base_patrol_agent():_index(0),_type(2),_path(0){}
	virtual bool Init(int path_id, int path_type)
	{
		_path = world_manager::GetPathMan().GetPath(path_id); 
		_type = path_type;
		if(!_path) return false;
		_index = 0;
		return true;
	}
	virtual bool Reset()
	{
		_index = 0;
		return true;
	}

	virtual bool GetFirstWayPoint(A3DVECTOR & pos) 
	{
		_path->GetFirstWayPoint(pos);
		return true;
	}

	virtual bool GetNextWayPoint(A3DVECTOR & pos)
	{
		_path->GetWayPoint(_index,pos);
		_index ++;
		if(_index >= (int)_path->GetWayPointCount())
		{
			//到头了
			switch(_type)
			{
				case 0:
				_index --;
				break;
				case 1:

				case 2:
				default:
				_index = 0;
			}
		}
		return true;
	}

	virtual bool GetCurWayPoint(A3DVECTOR & pos)
	{
		_path->GetWayPoint(_index,pos);
		return true;
	}

	virtual bool Save(archive & ar)
	{
		ar << _index << _path->id;
		return true;
	}

	virtual bool Load(archive & ar)
	{
		int path_id;
		ar >> _index >> path_id;
		_path = world_manager::GetPathMan().GetPath(path_id); 
		return _path;
	}
};

#endif
