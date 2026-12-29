#ifndef __ONLINEGAME_GS_ITEM_H__
#define __ONLINEGAME_GS_ITEM_H__

#include <algorithm>
#include <vector.h>
#include "substance.h"
#include "property.h"
#include "matter.h"
#include "actobject.h"
#include <common/packetwrapper.h>
#include "item/item_addon.h"
#include <db_if.h>
#include "itemdata.h"

class item;
class item_body;
class item_list;

/** 
 * 物品模版
 * 还没有想好物品发生器的实现
 */
 /*
struct item_template
{
	int type;		//类型
	int pile_limit;		//堆叠限制
	int equip_mask;		//装备标志	表示可以装备在哪个地方
	int guid;		//对应item对象的GUID ，如果是-1，表示不需要item对象
	int price;		//单价，可能是变化的，如果有body，以body的数值为准
};
*/


inline item_data * DupeItem(const item_data & data)
{
	size_t len = sizeof(item_data) + data.content_length;
	item_data * pData=(item_data*)abase::fast_allocator::align_alloc(len);
	*pData = data;
	pData->item_content = ((char*)pData) + sizeof(item_data);
	if(data.content_length)
	{
		memcpy(pData->item_content,data.item_content,data.content_length);
	}
	return pData;
}

inline void FreeItem(item_data * pData)
{
	ASSERT(!pData->content_length || 
		pData->content_length && pData->item_content == ((char*)&(pData->item_content)) + sizeof(char*));
	
	size_t len = sizeof(item_data) + pData->content_length;
	abase::fast_allocator::align_free(pData,len);
}


/*
 *	从物品数据生成物品条目的函数
 */
bool MakeItemEntry(item& entry,const item_data & data);
bool MakeItemEntry(item& entry,const GDB::itemdata &data); //从数据库的数据生成条目的函数

struct item
{
	int type;		//物品的类型
	size_t count;		//物品的数量
	size_t pile_limit;	//堆叠限制
	int equip_mask;		//装备标志	表示可以装备在哪个地方 0x8000 的位置表示是否镶嵌物 
	int proc_type;		//物品的处理方式
	size_t price;		//单价
	struct 
	{
		int guid1;
		int guid2;
	}guid;
	item_body * body;

	enum
	{
		EQUIP_MASK_WEAPON		= 0x00001,
		EQUIP_MASK_HEAD			= 0x00002,
		EQUIP_MASK_NECK			= 0x00004,
		EQUIP_MASK_SHOULDER		= 0x00008,
		EQUIP_MASK_BODY			= 0x00010,
		EQUIP_MASK_WAIST		= 0x00020,
		EQUIP_MASK_LEG			= 0x00040,
		EQUIP_MASK_FOOT			= 0x00080,
		EQUIP_MASK_WRIST		= 0x00100,
		EQUIP_MASK_FINGER1		= 0x00200,
		EQUIP_MASK_FINGER2		= 0x00400,
		EQUIP_MASK_PROJECTILE		= 0x00800,
		EQUIP_MASK_FLYSWORD		= 0x01000,
		EQUIP_MASK_FASHION_BODY		= 0x02000,
		EQUIP_MASK_FASHION_LEG 		= 0x04000,
		EQUIP_MASK_FASHION_FOOT		= 0x08000,
		EQUIP_MASK_FASHION_WRIST	= 0x10000,
		EQUIP_MASK_ATTACK_RUNE		= 0x20000,
		EQUIP_MASK_FASHION_HEAD		= 0x40000,
		EQUIP_MASK_ADDONRUNE_ARRAY  = 0x80000, 
		EQUIP_MASK_DYNSKILL			= 0x100000,
		EQUIP_MASK_FASHION_WEAPON 	= 0x200000,//时装武器 
		
		EQUIP_INDEX_WEAPON		= 0,
		EQUIP_INDEX_HEAD		= 1,
		EQUIP_INDEX_NECK		= 2,
		EQUIP_INDEX_SHOULDER		= 3,
		EQUIP_INDEX_BODY		= 4,
		EQUIP_INDEX_WAIST		= 5,
		EQUIP_INDEX_LEG			= 6,
		EQUIP_INDEX_FOOT		= 7,
		EQUIP_INDEX_WRIST		= 8,
		EQUIP_INDEX_FINGER1		= 9,
		EQUIP_INDEX_FINGER2		= 10,
		EQUIP_INDEX_PROJECTILE		= 11,
		EQUIP_INDEX_FLYSWORD		= 12,
		EQUIP_INDEX_FASHION_BODY	= 13,
		EQUIP_INDEX_FASHION_LEG		= 14,
		EQUIP_INDEX_FASHION_FOOT	= 15,
		EQUIP_INDEX_FASHION_WRIST	= 16,
		EQUIP_INDEX_RUNE_SLOT		= 17,
		EQUIP_INDEX_FASHION_HEAD	= 18,
		EQUIP_INDEX_ADDONRUNE_ARRAY = 19,
		EQUIP_INDEX_DYNSKILL		= 20,
		EQUIP_INDEX_FASHION_WEAPON		= 21,
		EQUIP_INVENTORY_COUNT,

		EQUIP_VISUAL_START	= EQUIP_INDEX_WEAPON,
		EQUIP_VISUAL_END	= EQUIP_INDEX_FASHION_WEAPON + 1,
		EQUIP_ARMOR_START	= EQUIP_INDEX_HEAD,
		EQUIP_ARMOR_END		= EQUIP_INDEX_PROJECTILE,
		EQUIP_ARMOR_ALL_MASK	= 0x07FE,

		EQUIP_MASK_ALL  	= 0x3FFFF,
		EQUIP_MASK_ALL_DISABLED	= 0x07FF,			//可以失效的装备MASK集合
		EQUIP_MASK_HAS_ADDON	= (int)(0x40000000),		//有附加属性
		EQUIP_MASK_CHIP 	= (int)(0x80000000),		//嵌入物
	};

	enum
	{
		ITEM_PROC_TYPE_NODROP 	= 0x0001,	//死亡时不掉落
		ITEM_PROC_TYPE_NOTHROW	= 0x0002,	//无法扔在地上  down
		ITEM_PROC_TYPE_NOSELL	= 0x0004,	//无法卖给NPC   down
		ITEM_PROC_TYPE_DETAILLOG= 0x0008,	//要做详细日志
		ITEM_PROC_TYPE_NOTRADE  = 0x0010,	//玩家间不能交易
		ITEM_PROC_TYPE_TASKITEM = 0x0020,	//是任务物品
		ITEM_PROC_TYPE_BIND2	= 0x0040,	//装备后即绑定的物品
		ITEM_PROC_TYPE_UNBIND	= 0x0080,	//是否可以解绑
		ITEM_PROC_TYPE_NO_SAVE	= 0x0100,	//离开场景时消失
		ITEM_PROC_TYPE_AUTO_USE	= 0x0200,	//自动使用
		ITEM_PROC_TYPE_DEATH_DROP= 0x0400,	//死亡掉落
		ITEM_PROC_TYPE_LEAVE_DROP= 0x0800,	//下线掉落
		ITEM_PROC_TYPE_UNREPAIRABLE = 0x1000,	//不可修理
		ITEM_PROC_TYPE_BIND	= 0x8000,	//是已经绑定的物品
	};

	enum
	{
		REFINE_SUCCESS		= 0x00,
		REFINE_CAN_NOT_REFINE 	= 0x01,
		REFINE_FAILED_LEVEL_0	= 0x02,		//失败，原料消失
		REFINE_FAILED_LEVEL_1	= 0x03,		//失败，原料消失 装备归0
		REFINE_FAILED_LEVEL_2 	= 0x04,		//失败，装备消失 原料消失
		REFINE_FAILED_LEVEL_3 	= 0x05,		//失败，原料消失 装备降级
	};

	
	/* 有多种弓和多种箭，具体的关系由策划决定,这里不再定义mask值
	enum
	{
		PROJECTILE_MASK_ARROW	= 0x01,
		PROJECTILE_MASK_BOLT	= 0x02,
		PROJECTILE_MASK_PILL	= 0x04,
	};
	*/
private:
	friend class item_list;

	template <int foo>
	bool InsertTo(item & other)
	{
		ASSERT(type != -1 && other.type != -1);
		if(body && other.body)
		{
			return body->InsertToOther(type,other.body);
		}
		else
		{
			return false;
		}
	}
public:
	//仅供符文使用的插入
	template <int foo>
	bool InsertTo(item & other, int pos)
	{
		ASSERT(type != -1 && other.type != -1);
		if (body && other.body)
		{
			return body->InsertToOther(type, other.body, pos);
		}
		else
		{
			return false;
		}
	}
public:
	item():type(-1),count(0),pile_limit(0),equip_mask(0),proc_type(0),price(0),body(0){}
			       
	~item()
	{
		ASSERT(body == NULL);
	}
	inline void Release();
	inline void Clear();

	inline bool Save(archive & ar);
	inline bool Load(archive & ar);
	bool LoadBody(archive &ar, int classid);
	bool CanActivate(item_list & list, int inv_index, gactive_imp * obj);//cpp中实现,所以提到这里
	
	enum LOCATION
	{
		INVENTORY,
		BODY,
		TASK_INVENTORY,
		BACKPACK,
	};

	bool IsChip() { return equip_mask & EQUIP_MASK_CHIP;}
	bool IsEquipment()  { return equip_mask & EQUIP_MASK_ALL;}

/* 要转发到body的函数 */
	inline bool CheckAttack(item_list & list) const;  
	inline void AfterAttack(item_list & list,int durability_expend_reduce,bool * pUpdate) const;  
	inline bool IsActive();
	inline bool CanUse(item::LOCATION l );
	inline bool SitDownCanUse(item::LOCATION l);
	inline bool IsBroadcastUseMsg();
	inline bool CanUseWithTarget(item::LOCATION l);
	inline int  GetUseDuration();
	inline void Activate(item::LOCATION l,item_list & list, gactive_imp * obj);
	inline void Deactivate(item::LOCATION l,gactive_imp * obj);
	inline void PutIn(item::LOCATION l,gactive_imp * obj);
	inline void TakeOut(item::LOCATION l,gactive_imp * obj);
	inline int Use(item::LOCATION l,gactive_imp * obj,size_t count);
	inline int UseWithTarget(item::LOCATION l,int index,gactive_imp * obj,const XID & target, char force_attack);
	inline int  GetProjectileType() const;
	inline int  GetProjectileReqType() const;
	inline bool ArmorDecDurability(int amount) const;
	inline void GetDurability(int & dura, int & max_dura) const ;
	inline void Repair() const;
	inline unsigned short GetCRC() const;
	inline int GetIdModify() const ; 	//修正ID，供装备使用
	inline void InitFromShop(int value) const;	//第一次从商店买入，进行的初始化操作

	inline bool GetSkillData(unsigned int& skill_id, unsigned int& skill_level);
	inline int GetExpireTime();
};

class item_body : public substance
{
protected:
	int _tid;		//物品类型
	bool _is_active;
	friend class item;

	//供服务器切换时存盘使用
	void SetActive(bool active)
	{
		_is_active = active;
	}

public:
	DECLARE_SUBSTANCE(item_body);
	virtual bool Init(const void * content, size_t content_length) {return false;}
	enum ITEM_TYPE
	{
		ITEM_TYPE_WEAPON,
		ITEM_TYPE_ARMOR,
		ITEM_TYPE_DECORATION,
		ITEM_TYPE_PROJECTILE,
		ITEM_TYPE_POTION,
		ITEM_TYPE_STONE,
		ITEM_TYPE_WING,
		ITEM_TYPE_FLYSWORD,
		ITEM_TYPE_METERIAL,
		ITEM_TYPE_TOSSMATTER,
		ITEM_TYPE_TOWNSCROLL,
		ITEM_TYPE_RUNE,
		ITEM_TYPE_TASKDICE,
		ITEM_TYPE_FASHION,
		ITEM_TYPE_SKILLTOME,
		ITEM_TYPE_GPI,
		ITEM_TYPE_GENERAL_EFFECT,
		ITEM_TYPE_FACE_TICKET,
		ITEM_TYPE_RESURRECT_SCROLL,
		ITEM_TYPE_MOB_GEN,
		ITEM_TYPE_PET_EGG,
		ITEM_TYPE_PET_FOOD,
		ITEM_TYPE_TANK_CONTROL,
		ITEM_TYPE_FIREWORKS,
		ITEM_TYPE_COUPLE_JUMP,
		ITEM_TYPE_SKILLTRIGGER2,
		ITEM_TYPE_ADDONRUNE_ARRAY, // gxw
		ITEM_TYPE_ADDONRUNE, // gxw
		ITEM_TYPE_DYNSKILL,
		ITEM_TYPE_CONGREGATE,
		ITEM_TYPE_TASKNORMALMATTER2,
		ITEM_TYPE_FASHION2,
	};
public:
	item_body():_tid(0),_is_active(false) {}
	virtual ~item_body(){}
	virtual item_body * Clone() const = 0;
	
	int  GetProjectileType() { return OnGetProjectileType();}
	int  GetProjectileReqType() { return OnGetProjectileReqType();}
	bool CheckAttack(item_list & list) { return OnCheckAttack(list);}
	void AfterAttack(item_list & list,int durability_expend_reduce,bool *pUpdate) { return OnAfterAttack(list,durability_expend_reduce,pUpdate);}
	bool IsActive() { return _is_active;}
	bool CanActivate(item_list & list,gactive_imp * obj) {return VerifyRequirement(list,obj);}
	bool CanUse(item::LOCATION l ) { return IsItemCanUse(l);}
	bool SitDownCanUse(item::LOCATION l) { return IsItemSitDownCanUse(l);}
	bool IsBroadcastUseMsg() { return IsItemBroadcastUse();}
	bool CanUseWithTarget(item::LOCATION l ) { return IsItemCanUseWithTarget(l);}

	void Activate(item::LOCATION l , item_list & list,gactive_imp * obj)
	{
		if(!IsActive() && CanActivate(list,obj))
		{
			OnActivate(l,obj);
			_is_active = true;
		}
	}

	void Deactivate(item::LOCATION l,gactive_imp * obj)
	{
		if(IsActive())
		{
			OnDeactivate(l,obj);
			_is_active = false;
		}
	}

	void PutIn(item::LOCATION l, gactive_imp * obj)
	{
		OnPutIn(l,obj);
	}

	void TakeOut(item::LOCATION l,gactive_imp * obj)
	{	
		OnTakeOut(l,obj);
	}

	int Use(item::LOCATION l,gactive_imp * obj,size_t count)
	{
		return OnUse(l,obj,count);
	}

	int UseWithTarget(item::LOCATION l, int index, gactive_imp * obj,const XID & target, char force_attack)
	{
		return OnUseWithTarget(l,index,obj,target,force_attack);
	}

	bool HasSocket() 
	{
		return OnHasSocket();
	}
	
	int SpendFlyTime(int tick)
	{
		return OnFlying(tick);
	}

	int GetFlyTime()
	{
		return OnGetFlyTime();
	}

	virtual size_t GetSocketCount() { return 0;}
	virtual int GetSocketType(size_t index) { return 0;}

	bool InsertChip(int type, addon_data * data, size_t count)
	{
		return OnInsertChip(type,data,count);
	}
	bool InsertAddonRune(int id, int type, addon_data * data, size_t count, int pos)
	{
		return OnInsertAddonRune(id, type, data, count, pos);
	}

	int Recharge(int element_level,size_t count,int & cur_time)
	{
		return OnCharge(element_level, count,cur_time);
	}

	int GetLevel()
	{
		return OnGetLevel();
	}

	bool ClearChips()
	{
		return OnClearChips();
	}

	void RefreshItem() 	//刷新物品数据，用于当物品改变后的重新刷新
	{
		OnRefreshItem();
	}

	int GetUseDuration()
	{
		return OnGetUseDuration();
	}
	//在符文书上开孔
	bool Punch(int pos, gactive_imp* obj)
	{
		return OnPunch(pos, obj);
	}
	//清除pos位置上的符文
	bool ClearAddonRune(int pos)
	{
		return OnClearAddonRune(pos);
	}
	//给符文书充能
	bool PowerUp(int value)
	{
		return OnPowerUp(value);
	}
	
public:
	virtual ITEM_TYPE GetItemType() = 0;
	virtual unsigned short GetDataCRC()  { return 0;}
	virtual int GetIdModify() {return 0;}
	virtual void InitFromShop(int value) {}
	virtual void GetDurability(int &dura,int &max_dura) { dura = max_dura = 0; }
	virtual void Repair() {}
	virtual bool ArmorDecDurability(int amount) = 0;
	virtual bool Load(archive &ar) { return true;}
	virtual bool Save(archive &ar) { return true;}
 	//返回保存的物品数据 ，这个数据由body自己维护，外面不需要释放
	virtual void GetItemData(const void ** data, size_t &len)
	{
		data = NULL;
		len  = 0;
	}

	virtual bool RegenAddon(int item_id, bool (*regen_addon)(int item_id,addon_data& ent))
	{
		return false;
	}

	virtual int RefineAddon(int refine_addon, int & level_result, float success_prob_adjust, int failure_result_adjust, int failure_degrade)
	{
		level_result = 0;
		return item::REFINE_CAN_NOT_REFINE;
	}
	virtual int GetRefineLevel(int refine_addon)
	{
		return -1;
	}
	
	virtual bool SetDynSkillLevel(int lvl) { return false;}
	virtual void TriggerEquipHandle(gactive_imp *obj) {}
	virtual int GetDynSkillLevel() { return 0; }
	virtual int GetExpireTime() { return 0;}
	virtual bool EnchantAddon(int enchant_id,int et_id)
	{
		return false;
	}
	virtual bool UpgradeEnchantAddon(int enchant_id)
	{
		return false;
	}
	virtual int GetEnchantLevel(int enchant_id)
	{
		return -1;
	}
protected:
	bool InsertToOther(int self_type,item_body * body)
	{
		return OnInsertToOther(self_type,body);
	}
	bool InsertToOther(int self_type, item_body * body, int pos)
	{
		return OnInsertToOther(self_type, body, pos);
	}
	virtual bool OnHasSocket() { return false;}
	virtual bool OnInsertChip(int type,addon_data * data, size_t count) {return false;}
	virtual bool OnInsertAddonRune(int id, int type, addon_data * data, size_t count, int pos) {return false;}
	virtual bool OnClearChips() { return false;}
	virtual bool OnInsertToOther(int self_type,item_body * body) { return false;}
	virtual bool OnInsertToOther(int self_type, item_body * body, int pos) { return false;}
	virtual void OnRefreshItem() {}
	virtual void OnPutIn(item::LOCATION, gactive_imp*){}
	virtual void OnTakeOut(item::LOCATION ,gactive_imp*){}
	virtual bool VerifyRequirement(item_list & list,gactive_imp*) {return false;}
private:
	virtual int OnGetUseDuration() { return -1;} //负数代表立刻使用，不进行排队
	virtual int OnCharge(int elment_level,size_t count,int &cur_time) { return 0;}
	virtual int OnGetLevel() {return 0;}
	virtual int OnFlying(int tick) { return -1;}
	virtual int OnGetFlyTime() { return 0;}
	virtual bool IsItemCanUse(item::LOCATION l) { return false;}
	virtual bool IsItemSitDownCanUse(item::LOCATION l) { return false;}
	virtual bool IsItemCanUseWithTarget(item::LOCATION l) { return false;}
	virtual void OnActivate(item::LOCATION ,gactive_imp*) {}
	virtual void OnDeactivate(item::LOCATION ,gactive_imp*) {}
	virtual int OnUse(item::LOCATION ,gactive_imp*,size_t count){return -1;}
	virtual int OnUseWithTarget(item::LOCATION l,int index,gactive_imp * obj,const XID & target,char force_attack){return -1;}
	virtual bool IsItemBroadcastUse() {return false;}
	virtual bool OnCheckAttack(item_list & list){ ASSERT(false); return false;}
	virtual void OnAfterAttack(item_list & list,int durability_expend_percent_reduce,bool * pUpdate){ ASSERT(false); return;}
	virtual int  OnGetProjectileType() const { return 0;}
	virtual int  OnGetProjectileReqType() const { return 0;}

	//在符文书上开孔
	virtual bool OnPunch(int pos, gactive_imp* obj) {return false;}
	//清除pos位置上的符文
	virtual bool OnClearAddonRune(int pos) {return false;}
	//给符文书充能
	virtual bool OnPowerUp(int value) {return false;}

public:	
	virtual bool GetSkillData(unsigned int& skill_id, unsigned int& skill_level){return false;}
};

inline bool item::Save(archive & ar)
{
	ar << type;
	if(type == -1) return true;
	ar << count;
	ar << pile_limit;
	ar << equip_mask;
	ar << proc_type;
	ar << price;
	ar << guid.guid1;
	ar << guid.guid2;
	if(body)
	{
		ar << body->IsActive();
		ar << body->GetGUID();
		void * data;
		size_t len;
		body->GetItemData((const void **)&data,len);
		ar << len;
		if(len)
		{
			ar.push_back(data,len);
		}
		return true;
	}
	else
	{
		ar << false << -1;
	}
	return true;
}

inline bool item::Load(archive & ar)
{
	ASSERT(body == NULL);
	ar >> type;
	if(type == -1)
	{
		Clear();
		return true;
	}
	ar >> count;
	ar >> pile_limit;
	ar >> equip_mask;
	ar >> proc_type;
	ar >> price;
	ar >> guid.guid1;
	ar >> guid.guid2;

	int classid;
	bool active;
	ar >> active;
	ar >> classid;
	if(classid > 0)
	{
		size_t size;
		ar >> size;
		raw_wrapper rw(ar.cur_data(),size);
		if(!LoadBody(rw,classid))
		{
			return false;
		}
		body->SetActive(active);
		return ar.shift(size);
	}
	return true;
}


inline void item::Release()
{
	if(body) {
		delete body;
	}
	Clear();
}

inline void item::Clear()
{
	type = -1;
	count = 0;
	pile_limit = 0;
	equip_mask = 0;
	body = NULL;
	price = 0;
}

inline bool item::CheckAttack(item_list & list) const
{
	if(body) 
		return body->CheckAttack(list);
	else
		return true;
}

inline void item::AfterAttack(item_list & list,int durability_expend_percent_reduce,bool * pUpdate)  const
{
	if(body) body->AfterAttack(list,durability_expend_percent_reduce,pUpdate);
}

inline bool item::IsActive()
{
	if(body)
		return body->IsActive();
	else
		return false;
}

inline bool item::CanUse(item::LOCATION l )
{
	if(body)
		return body->CanUse(l);
	else 
		return false;
}
inline bool item::SitDownCanUse(item::LOCATION l)
{
	if(body)
		return body->SitDownCanUse(l);
	else 
		return false;
}

inline bool item::IsBroadcastUseMsg()
{
	if(body)
		return body->IsBroadcastUseMsg();
	else 
		return false;
}



inline bool item::CanUseWithTarget(item::LOCATION l)
{
	if(body)
		return body->CanUseWithTarget(l);
	else 
		return false;
}

inline int item::GetUseDuration()
{
	if(body)
		return body->GetUseDuration();
	else 
		return -1;
}

inline void item::Activate(item::LOCATION l,item_list & list,gactive_imp * obj)
{
	if(body) return body->Activate(l,list,obj);
}

inline void item::Deactivate(item::LOCATION l,gactive_imp * obj)
{
	if(body) return body->Deactivate(l,obj);
}

inline void item::PutIn(item::LOCATION l,gactive_imp * obj)
{
	//加入最小过期时间的更新
	int expire_time;
	if((expire_time = GetExpireTime()) > 0)
	{
		obj->UpdateMinItemExpireDate(expire_time);
	}
	if(body) return body->PutIn(l,obj);
}

inline void item::TakeOut(item::LOCATION l,gactive_imp * obj)
{	
	if(body) return body->TakeOut(l,obj);
}

inline int item::Use(item::LOCATION l,gactive_imp * obj,size_t count)
{
	if(body) 
		return body->Use(l,obj,count);
	else
		return 0;
}

inline int item::UseWithTarget(item::LOCATION l,int index,gactive_imp * obj,const XID & target, char force_attack)
{
	if(body) 
		return body->UseWithTarget(l,index,obj,target,force_attack);
	else
		return 0;
}

inline int item::GetProjectileType() const
{
	if(body) 
		return body->GetProjectileType();
	else
		return 0;
}

inline int item::GetProjectileReqType() const
{
	if(body) 
		return body->GetProjectileReqType();
	else
		return 0;
}

inline bool item::ArmorDecDurability(int amount)  const
{
	if(body) 
		return body->ArmorDecDurability(amount);
	else
		return false;
}

inline void item::GetDurability(int & dura, int & max_dura) const
{
	if(body) 
		return body->GetDurability(dura,max_dura);
	else
	{
		dura = max_dura = 0;
	}
}

inline void item::Repair() const
{
	if(body) return body->Repair();
}

inline unsigned short item::GetCRC() const
{
	if(body) 
		return body->GetDataCRC();
	return 0;
}

inline int item::GetIdModify() const
{
	if(body) return body->GetIdModify();
	return 0;
}

inline void item::InitFromShop(int value) const
{
	if(body) return body->InitFromShop(value);
	return;
}

inline bool item::GetSkillData(unsigned int& skill_id, unsigned int& skill_level)
{
	if(body) return body->GetSkillData(skill_id,skill_level);
	return false;
}

inline int item::GetExpireTime()
{
	if(body) return body->GetExpireTime();
	return 0;
}
/*
 *	掉落在地上的item ,被matter所包装,可以实现相应的处理
 */
class gmatter_item_imp : public gmatter_item_base_imp
{
	item_data * _data;
public:
	DECLARE_SUBSTANCE(gmatter_item_imp);
public:
	gmatter_item_imp():_data(NULL)
	{
	}
	virtual void Init(world * pPlane,gobject*parent)
	{
		ASSERT(_data && "要先SetData才行\n");
		gmatter_item_base_imp::Init(pPlane,parent);
		gmatter * pMatter = (gmatter *) parent;
		pMatter->matter_type = _data->type;
		if(_data->equip_mask & item::EQUIP_MASK_HAS_ADDON)
		{
			pMatter->matter_type |= 0x80000000;
		}

	}

	~gmatter_item_imp();
	void SetData(const item_data & data);
	void AttachData(item_data * data);
	virtual int MessageHandler(world * pPlane ,const MSG & msg);
	virtual void OnPickup(const XID & who,int team_id,bool is_team);
};


class gmatter_item_controller : public  gmatter_controller
{
public:
	DECLARE_SUBSTANCE(gmatter_item_controller);
public:
};

void DropItemFromData(world * pPlane,const A3DVECTOR &pos,const item_data & data,const XID & owner, int owner_team,int seq,int drop_id);

//这个data必须是分配出来的,调用后就在内部保存了,所以不要在外面释放
void DropItemData(world * pPlane,const A3DVECTOR &pos, item_data * data,const XID & owner, int owner_team, int seq);

#endif

