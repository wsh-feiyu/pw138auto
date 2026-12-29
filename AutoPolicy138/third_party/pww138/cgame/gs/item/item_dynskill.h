#ifndef _ITEM_DYNSKILL_H_
#define _ITEM_DYNSKILL_H_

#include <stddef.h>
#include <octets.h>
#include "../item.h" 
#include "../config.h"

struct dynskill_essence
{
	int level;
	int skills[4];
};

template <typename WRAPPER> WRAPPER & operator <<(WRAPPER & wrapper, const dynskill_essence & ess)
{
	return wrapper.push_back(&ess,sizeof(ess));
}

template <typename WRAPPER> WRAPPER & operator >>(WRAPPER & wrapper, dynskill_essence & ess)
{
	return wrapper.pop_back(&ess,sizeof(ess));
}


//可装备物品，装备之后player增加可用的动态技能

class item_dynskill : public item_body
{
protected:
	dynskill_essence _ess;

public:
	DECLARE_SUBSTANCE(item_dynskill);
	virtual item_body* Clone() const { return new item_dynskill(*this); }
	virtual bool ArmorDecDurability(int) { return false; }
	ITEM_TYPE GetItemType()  { return ITEM_TYPE_DYNSKILL;}
	virtual bool VerifyRequirement(item_list & list,gactive_imp* obj) { return true;}
	virtual void TriggerEquipHandle(gactive_imp *obj);	
	
	virtual void OnTakeOut(item::LOCATION l, gactive_imp *obj)
	{
		if(l == item::BODY)
		{
			Deactivate(l,obj);
		}
	}
	
	virtual void OnActivate(item::LOCATION l,gactive_imp* obj);
	virtual void OnDeactivate(item::LOCATION l,gactive_imp* obj);

	item_dynskill()
	{
		_ess.level = 0;
		for(int i=0;i<4;i++)
		{
			_ess.skills[i]= 0;
		}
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
	
	virtual void GetItemData(const void ** data, size_t &len)
	{
		*data = &_ess;
		len = sizeof(_ess);
	}

	virtual int GetDynSkillLevel()
	{
		return _ess.level;
	}

	//新接口：升级
	virtual bool SetDynSkillLevel(int lvl);//参数:提升到的等级数
};

#endif
