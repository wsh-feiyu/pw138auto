#ifndef __ONLINEGAME_GS_GLOBAL_CONTROLLER_H__
#define __ONLINEGAME_GS_GLOBAL_CONTROLLER_H__

#include <string>
#include <spinlock.h>
#include <vector>
enum
{
	SERVER_FORBID_CTRL = 1,
	SERVER_FORBID_ITEM = 2,
	SERVER_FORBID_SERVICE = 3,
	SERVER_FORBID_TASK = 4,
	SERVER_FORBID_SKILL = 5,
};


class GlobalController
{
	int _lock;

	std::vector<int> _forbid_ctrl_list;
	std::vector<int> _forbid_item_list;
	std::vector<int> _forbid_service_list;
	std::vector<int> _forbid_task_list;
	std::vector<int> _forbid_skill_list;
public:
	GlobalController():_lock(0)
	{
	}
	
	void SetServerForbid(std::vector<int> &ctrl_list,std::vector<int> &item_list,std::vector<int> &service_list,std::vector<int> &task_list,std::vector<int> &skill_list);
	bool CheckServerForbid(int type,int id);
};

#endif
