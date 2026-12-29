#ifndef __UTIL_FUNCTION_H
#define __UTIL_FUNCTION_H

#include "gfactioninfo"
#include "gamedbmanager.h"

namespace GNET
{

class FactionFunc
{
public:
	template <typename V>
		static void Add(V& v, int type, int fid, int end_time, int duration)
		{
			v.push_back(typename V::value_type(type,fid,end_time,duration));
		}
	template <typename V>
		static void Remove(V& v, int type, int fid)
		{
			for(typename V::iterator it = v.begin(); it != v.end(); ++it)
				if(it->type == type && it->fid == fid)
				{
					v.erase(it);
					break;
				}
		}
	template <typename V>
		static void Add(V& v, int fid, int end_time)
		{
			v.push_back(typename V::value_type(fid,end_time));
		}
	template <typename V>
		static void Remove(V& v, int fid)
		{
			for(typename V::iterator it = v.begin(); it != v.end(); ++it)
				if(it->fid == fid)
				{
					v.erase(it);
					break;
				}
		}
	template <typename V>	
		static bool Find(V& v, int fid)
		{
			for(typename V::iterator it = v.begin(); it != v.end(); ++it)
				if(it->fid == fid) return true;
			return false;
		}
	template <typename V>	
		static bool Find(V& v, int type, int fid)
		{
			for(typename V::iterator it = v.begin(); it != v.end(); ++it)
				if(it->type == type && it->fid == fid) return true;
			return false;
		}
	template <typename V>
		static int GetDuration(V& v,int type,int fid)
		{
			for(typename V::iterator it = v.begin(); it !=v.end(); ++it)
				if(it->type == type && it->fid == fid) return it->duration;
			return -1;
		}
	template <typename V>
		static void RemoveAll(V&v,int type,std::vector<int> &del_list)
		{
			for(typename V::iterator it = v.begin(); it != v.end();)
			{
				if(it->type == type)
				{
					del_list.push_back(it->fid);
					it = v.erase(it);
				}
				else
				{
					it++;
				}
			}
		}
};

};
#endif
