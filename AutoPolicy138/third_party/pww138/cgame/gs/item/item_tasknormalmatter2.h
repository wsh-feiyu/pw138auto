#ifndef _ITEM_TASKNORMALMATTER2_H_
#define _ITEM_TASKNORMALMATTER2_H_

#include <stddef.h>
#include <octets.h>
#include "../item.h" 
#include "../config.h"

struct tasknormalmatter2_essence
{
	int expire_time;
};

template <typename WRAPPER> WRAPPER & operator <<(WRAPPER & wrapper,const tasknormalmatter2_essence & ess)
{
	return wrapper.push_back(&ess,sizeof(ess));
}

template <typename WRAPPER> WRAPPER & operator >>(WRAPPER & wrapper, tasknormalmatter2_essence & ess)
{
	return wrapper.pop_back(&ess,sizeof(ess));
}

class item_tasknormalmatter2 : public item_body
{
protected:
	tasknormalmatter2_essence _ess;

public:
	DECLARE_SUBSTANCE(item_tasknormalmatter2);
	virtual item_body* Clone() const { return new item_tasknormalmatter2(*this); }
	virtual bool ArmorDecDurability(int) { return false; }
	ITEM_TYPE GetItemType()  { return ITEM_TYPE_TASKNORMALMATTER2;}
	virtual bool VerifyRequirement(item_list & list,gactive_imp* obj) { return true;}
	
	virtual int GetExpireTime()
	{
		int expire_time = _ess.expire_time;
		if(expire_time > 0)
			return expire_time;
		return 0;
	}

	item_tasknormalmatter2()
	{
		_ess.expire_time = 0;
	}

	virtual bool Save(archive & ar)
	{
		ar << _ess;
		return true;
	}

	virtual bool Load(archive & ar)
	{
		ar >> _ess;
		return true;
	}

	virtual void GetItemData(const void ** data,size_t &len)
	{
		*data = &_ess;
		len = sizeof(_ess);
	}

};

#endif
