#ifndef __GNET_MAPFEELEAK_H
#define __GNET_MAPFEELEAK_H

#include <map>

#include "thread.h"

namespace GNET
{

class FeeLeak
{
	//fee leak map, 如果用户的计费消息出现遗漏，则加入此集合，下次登陆时将用户改为强制登陆，避免出现重复登陆的提示
	typedef std::set<int /*userid*/> Set; 
	Set set;
	Thread::Mutex locker;
	static FeeLeak	instance;
public:
	FeeLeak() : locker("FeeLeak::locker") { }
	~FeeLeak() { }
	static FeeLeak & GetInstance() { return instance; }
	size_t Size() { Thread::Mutex::Scoped l(locker);	return set.size();	}

	bool Find( int userid )
	{
		Thread::Mutex::Scoped l(locker);
		return set.end() != set.find(userid);
	}

	void Insert( int userid )
	{
		Thread::Mutex::Scoped l(locker);
		set.insert( userid );
	}

	void Erase( int userid )
	{
		Thread::Mutex::Scoped l(locker);
		set.erase( userid );
	}

};

};

#endif
