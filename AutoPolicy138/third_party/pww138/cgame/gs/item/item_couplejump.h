#ifndef __ONLINEGAME_GS_ITEM_COUPLE_JUMP_H__
#define __ONLINEGAME_GS_ITEM_COUPLE_JUMP_H__

#include <stddef.h>
#include <octets.h>
#include <common/packetwrapper.h>
#include "../item.h"
#include "../config.h"
#include "item_addon.h"
#include "../filter.h"
#include "equip_item.h"
#include <crc.h>

class couple_jump_item : public item_body
{
public:
	virtual bool ArmorDecDurability(int) { return false;}
	virtual void OnPutIn(item::LOCATION l,gactive_imp* obj) {}
	virtual void OnTakeOut(item::LOCATION l,gactive_imp* obj) {}
	virtual ITEM_TYPE GetItemType() {return ITEM_TYPE_COUPLE_JUMP; }
private:
	virtual unsigned short GetDataCRC() { return 0; }
	virtual bool Load(archive & ar)
	{
		return true;
	}
	virtual void GetItemData(const void ** data, size_t &len)
	{
		*data = NULL;
		len = 0;
	}

	virtual item_body* Clone() const { return  new couple_jump_item(*this); }
	virtual int OnUse(item::LOCATION l,gactive_imp * obj,size_t count);
	virtual bool VerifyRequirement(item_list & list,gactive_imp* obj) { return false;}
	virtual bool IsItemCanUse(item::LOCATION l) { return true;}
	virtual int OnGetUseDuration() { return 20;}	
	virtual bool IsItemBroadcastUse() {return true;}
public:
	DECLARE_SUBSTANCE(couple_jump_item);
};
#endif

