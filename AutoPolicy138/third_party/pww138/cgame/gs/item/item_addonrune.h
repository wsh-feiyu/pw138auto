#ifndef __ONLINEGAME_GS_ITEM_ADDONRUNE_H__
#define __ONLINEGAME_GS_ITEM_ADDONRUNE_H__

#include <stddef.h>
#include <octets.h>
#include <common/packetwrapper.h>
#include "../item.h"
#include "../config.h"
#include "item_addon.h"
#include <crc.h>

class addonrune_item : public item_body
{
private:
	addonrune_item * Clone() const { return new addonrune_item(*this);}
public:
	typedef abase::vector<addon_data,abase::fast_alloc<> > ADDON_LIST;
	abase::octets _raw_data;	//保存原始对象数据
	int addon_type;	//符文的属性(攻击，防御，通用)
	int level;	//符文等级
	ADDON_LIST _addon;	//保存自己的附加属性

public:
	DECLARE_SUBSTANCE(addonrune_item);
	addonrune_item()
	{}

public:
	virtual void GetItemData(const void ** data, size_t &len)
	{
		*data = _raw_data.begin();
		len = _raw_data.size();
	}

	virtual bool Save(archive & ar);
	virtual bool Load(archive & ar);
protected:
	virtual void OnPutIn(item::LOCATION l,gactive_imp* obj) {}
	virtual void OnTakeOut(item::LOCATION l,gactive_imp* obj) {} 
	virtual bool VerifyRequirement(item_list & list,gactive_imp* obj) {return false;}
	virtual void SetSocketCount(size_t count) {}
	virtual void SetSocketType(size_t index, int type) {} 
	virtual size_t GetSocketCount() { return 0;}
	virtual int GetSocketType(size_t index) { ASSERT(false);return 0;}
	virtual bool IsItemCanUse(item::LOCATION l) { return false; }
	virtual bool ArmorDecDurability(int amount) { return false; }
	virtual unsigned short GetDataCRC() { return 0; }
private:
	virtual void OnActivate(item::LOCATION l,gactive_imp* obj) {}
	virtual void OnDeactivate(item::LOCATION l,gactive_imp* obj) {}
	virtual int OnUse(item::LOCATION l,gactive_imp * obj,size_t count) {return 0;}
	virtual ITEM_TYPE GetItemType()  { return ITEM_TYPE_ADDONRUNE;}
	virtual bool OnInsertToOther(int self_type, item_body * body, int pos)
	{
		ITEM_TYPE itype = body->GetItemType();
		if(itype == ITEM_TYPE_ADDONRUNE_ARRAY)
		{
			return body->InsertAddonRune(self_type, addon_type,_addon.begin(), _addon.size(), pos);
		}
		return false;
	}

protected:

	void LoadAddOn(archive &ar,ADDON_LIST & list)
	{
		ASSERT(list.size() == 0);
		size_t count;
		int argcount;
		ar >> count;
		if(count <0 || count > 128) throw -100; 
		list.reserve(count);
		for(size_t i = 0; i < count ; i++)
		{
			addon_data entry;
			memset(&entry,0,sizeof(entry));

			ar >> entry.id;
			argcount = addon_manager::GetArgCount(entry.id);
			for(int j= 0; j < argcount ;j ++)
			{
				ar >> entry.arg[j];
			}
			list.push_back(entry);
		}
	}

	void SaveAddOn(archive & ar,ADDON_LIST & list)
	{
		size_t count;
		count = list.size();
		ar << count;
		for(size_t i = 0; i < count;i ++)
		{
			int id = list[i].id;
			int argcount = addon_manager::GetArgCount(id);
			ar << id;
			for(int j = 0; j < argcount; j++)
			{
				ar << list[i].arg[j];
			}
		}
	}

};
#endif

