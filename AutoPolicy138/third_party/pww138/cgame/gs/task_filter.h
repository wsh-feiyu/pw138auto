#ifndef __ONLINEGAME_GS_EFFECT_FILTER_H__
#define __ONLINEGAME_GS_EFFECT_FILTER_H__
#include "filter.h"
#include "filter_man.h"

class task_filter : public timeout_filter
{
protected:
	enum
	{
		MASK = FILTER_MASK_HEARTBEAT | FILTER_MASK_UNIQUE | FILTER_MASK_NOSAVE
	};

public:
	int _task_condition;
	DECLARE_SUBSTANCE(task_filter);
	task_filter(gactive_imp *imp,int timeout,int task)
		: timeout_filter(object_interface(imp),timeout,MASK),_task_condition(task)
	{
		_filter_id = FILTER_INDEX_TASK;
	}

protected:
	virtual void OnAttach();
	virtual void OnRelease();
	virtual bool Save(archive & ar)
	{
		timeout_filter::Save(ar);
		ar << _task_condition;
		return true;
	}

	virtual bool Load(archive & ar)
	{
		timeout_filter::Load(ar);
		ar >> _task_condition;
		return true;
	}

	task_filter() {}
};

#endif

