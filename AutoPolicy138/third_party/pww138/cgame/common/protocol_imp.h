#ifndef __ONLINEGAME_COMMON_PROTOCOL_IMP_H__
#define __ONLINEGAME_COMMON_PROTOCOL_IMP_H__

#include "protocol.h"
#include "gs/object.h"

struct gplayer;
struct gobject;

struct gmatter;
struct gnpc;
struct item_data;
class gactive_imp;
struct gactive_object;
class world_manager;


namespace  S2C
{
	namespace CMD
	{
	// 前向声明（GCC16 两阶段查找，与定义同命名空间）
	template <typename T> unsigned int MakeObjectState(T * pObject);
	template <typename WRAPPER> WRAPPER & MakePlayerExtendState(WRAPPER & ar, gplayer * pPlayer, unsigned int state);
	template <typename WRAPPER> WRAPPER & MakeNPCExtendState(WRAPPER & ar, gnpc * pObject, unsigned int state);

		template <typename T>
		struct Type2Type
		{
			typedef T O_Type;
		};
		
		template <typename CMD>
		struct Make;

		template <>
		struct Make<INFO::player_info_1>
		{

			template <typename WRAPPER>
			static bool From(WRAPPER & wrapper,gplayer * pObject)
			{
				if(pObject->invisible) return false;
				unsigned int state = MakeObjectState(pObject) | pObject->object_state;
				//锟斤拷时锟斤拷锟斤拷锟捷改憋拷
				wrapper << pObject->ID.id << pObject->pos 
				<< (unsigned short)pObject->crc 
				<< (unsigned short)pObject->custom_crc 
				<< (unsigned char)pObject->dir << (unsigned char) pObject->sec_level << state; 
				MakePlayerExtendState(wrapper,pObject,state);
				return true;
			}

			template <typename WRAPPER>
			static bool From(WRAPPER & wrapper,gplayer * pObject,const A3DVECTOR &newpos)
			{
				if(pObject->invisible) return false;
				unsigned int state = MakeObjectState(pObject) | pObject->object_state;
				//锟斤拷时锟斤拷锟斤拷锟捷改憋拷
				wrapper << pObject->ID.id << newpos
				<< (unsigned short)pObject->crc 
				<< (unsigned short)pObject->custom_crc 
				<< (unsigned char)pObject->dir << (unsigned char) pObject->sec_level << state;  
				MakePlayerExtendState(wrapper,pObject,state);
				return true;
			}
		};

		template <>
		struct Make<INFO::npc_info>
		{
			template <typename WRAPPER>
			static WRAPPER & From(WRAPPER & wrapper,gnpc * pObject)
			{
				unsigned int state = MakeObjectState(pObject) | pObject->object_state;
				wrapper << pObject->ID.id << pObject->vis_tid << pObject->pos 
					<< (unsigned short)pObject->crc << (unsigned char)pObject->dir << state; 
				return MakeNPCExtendState(wrapper,pObject,state);
			}

			template <typename WRAPPER>
			static WRAPPER & From(WRAPPER & wrapper,gnpc * pObject,const A3DVECTOR &newpos)
			{
				unsigned int state = MakeObjectState(pObject) | pObject->object_state;
				wrapper << pObject->ID.id << pObject->vis_tid << newpos
					<< (unsigned short)pObject->crc << (unsigned char)pObject->dir << state; 
				return MakeNPCExtendState(wrapper,pObject,state);
			}
		};


		template <>
		struct Make<single_data_header>
		{
			template <typename WRAPPER>
			static WRAPPER & From(WRAPPER & wrapper,int command)
			{
				return wrapper <<(unsigned short)command;
			}
		};

		template <>
		struct Make<multi_data_header>
		{
			template <typename WRAPPER>
			static WRAPPER & From(WRAPPER & wrapper,int command,int count)
			{
				return wrapper <<(unsigned short)command << (unsigned short)count;
			}
		};
		
		template <>
		struct Make<INFO::self_info_1>
		{
			template <typename WRAPPER>
			static WRAPPER & From(WRAPPER & wrapper,gplayer *pPlayer,int exp,int sp)
			{
				unsigned int state = MakeObjectState(pPlayer) | pPlayer->object_state;
				wrapper << exp << sp << pPlayer->ID.id << pPlayer->pos 
				<< (unsigned short)pPlayer->crc
				<< (unsigned short)pPlayer->custom_crc 
				<< (unsigned char)pPlayer->dir << (unsigned char) pPlayer->sec_level << state; 
				return MakePlayerExtendState(wrapper,pPlayer,state);
			}
		};

		template <>
		struct Make<CMD::self_info_1>
		{
			template <typename WRAPPER>
			static WRAPPER & From(WRAPPER & wrapper,gplayer *pPlayer,int exp,int sp)
			{
				Make<single_data_header>::From(wrapper,SELF_INFO_1);
				return Make<INFO::self_info_1>::From(wrapper,pPlayer,exp,sp);
			}
		};

		template <>
		struct Make<CMD::player_enter_slice>
		{
			template <typename WRAPPER>
			static WRAPPER & From(WRAPPER & wrapper,gplayer* pPlayer,const A3DVECTOR & pos)
			{
				Make<single_data_header>::From(wrapper,PLAYER_ENTER_SLICE);
				Make<INFO::player_info_1>::From(wrapper,pPlayer,pos);
				//锟斤拷锟斤拷要注锟解，锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷状态锟斤拷使锟斤拷
				ASSERT(pPlayer->invisible == false);
				return wrapper;
			}
		};

		template <>
		struct Make<CMD::npc_enter_slice>
		{
			template <typename WRAPPER>
			static WRAPPER & From(WRAPPER & wrapper,gnpc * pNPC,const A3DVECTOR & pos)
			{
				Make<single_data_header>::From(wrapper,NPC_ENTER_SLICE);
				return Make<INFO::npc_info>::From(wrapper,pNPC,pos);
			}
		};

		template <>
		struct Make<CMD::npc_enter_world>
		{
			template <typename WRAPPER>
			static WRAPPER & From(WRAPPER & wrapper,gnpc * pNPC)
			{
				Make<single_data_header>::From(wrapper,NPC_ENTER_WORLD);
				return Make<INFO::npc_info>::From(wrapper,pNPC);
			}
		};


		template <>
		struct Make<CMD::leave_slice>
		{
			template <typename WRAPPER>
			static WRAPPER & From(WRAPPER & wrapper,gobject * pObject)
			{
				Make<single_data_header>::From(wrapper,OBJECT_LEAVE_SLICE);
				return wrapper << pObject->ID.id;
			}
		};

		template <>
		struct Make<CMD::notify_pos>
		{
			template <typename WRAPPER>
			static WRAPPER & From(WRAPPER & wrapper,const A3DVECTOR & pos, int tag)
			{
				Make<single_data_header>::From(wrapper,OBJECT_NOTIFY_POS);
				return wrapper <<  pos << tag;
			}
		};

		template<typename T>
		inline unsigned int MakeObjectState(T * pObject)
		{
			unsigned int state = 0;
			if(pObject->IsZombie()) state = gactive_object::STATE_ZOMBIE;
			if(pObject->extend_state || pObject->extend_state2 || pObject->extend_state3 || pObject->extend_state4) state |= gactive_object::STATE_EXTEND_PROPERTY;
			if(pObject->effect_count) state |= gactive_object::STATE_EFFECT;
			return state;
		}


		template <typename WRAPPER>
		inline WRAPPER & MakeNPCExtendState(WRAPPER & ar, gnpc * pObject,unsigned int state)
		{
			if(state & gactive_object::STATE_EXTEND_PROPERTY)
			{
				ar << pObject->extend_state << pObject->extend_state2 << pObject->extend_state3 << pObject->extend_state4;
			}
			if(state & gactive_object::STATE_NPC_PET)
			{
				ar << pObject->master_id;
			}
			if(state & gactive_object::STATE_NPC_NAME)
			{
				unsigned char name_size = pObject->name_size;
				if(name_size >= sizeof(pObject->npc_name)) name_size = sizeof(pObject->npc_name);
				ar << name_size;
				ar.push_back(pObject->npc_name,name_size);
			}
			if(state & gactive_object::STATE_NPC_RANDSKILL)
			{
				int count = pObject->rand_skills.rcount;
				ar << count;
				if(count)
				{
					ar.push_back(pObject->rand_skills.skills,sizeof(int)*count);
				}
			}
			if(state & gactive_object::STATE_CHANGESIZE)
			{
				ar << pObject->size_ratio;
			}
			return ar;
		}

		template <typename WRAPPER>
		inline WRAPPER & MakePlayerExtendState(WRAPPER & ar, gplayer* pPlayer,unsigned int state)
		{
			if(state & gactive_object::STATE_ADV_MODE)
			{
				ar << pPlayer->adv_data1 << pPlayer->adv_data2;
			}

			if(state & gactive_object::STATE_SHAPE)
			{
				ar << pPlayer->shape_form;
			}
			if(state & gactive_object::STATE_EMOTE)
			{
				ar << pPlayer->emote_form;
			}
			if(state & gactive_object::STATE_EXTEND_PROPERTY)
			{
				ar << pPlayer->extend_state << pPlayer->extend_state2 << pPlayer->extend_state3 << pPlayer->extend_state4;
			}
			if(state & gactive_object::STATE_MAFIA)
			{
				ar << pPlayer->id_mafia << pPlayer->rank_mafia;
			}

			if(state & gactive_object::STATE_MARKET)
			{
				ar << pPlayer->market_id;
			}

			if(state & gactive_object::STATE_EFFECT)
			{
				unsigned char count = pPlayer->effect_count;
				ar << count;
				if(count)
				{
					ar.push_back(pPlayer->effect_list, sizeof(short)* count);
				}
			}

			if(state & gactive_object::STATE_PARIAH)
			{
				ar << (char) pPlayer->pariah_state;
			}

			if(state & gactive_object::STATE_MOUNT)
			{
				ar << (char) pPlayer->mount_level;
				ar << (int) pPlayer->mount_id;
			}

			if(state & gactive_object::STATE_IN_BIND)
			{
				ar << (char) pPlayer->bind_type;
				ar << (int) pPlayer->bind_target;
			}

			if(state & gactive_object::STATE_SPOUSE)
			{
				ar << (int)pPlayer->spouse_id;
			}
			if(state & gactive_object::STATE_EQUIPDISABLED)
			{
				ar << (int)pPlayer->disabled_equip_mask;
			}
			if(state & gactive_object::STATE_ALIGNMENT)
			{
				ar << (int)pPlayer->player_alignment;
			}
			if(state & gactive_object::STATE_TITLE)
			{
				ar << pPlayer->title_id;
			}
			if(state & gactive_object::STATE_CHANGESIZE)
			{
				ar << pPlayer->size_ratio;
			}
			return ar;
		}
		

		template<>
		struct Make<INFO::matter_info_1>
		{
			template <typename WRAPPER>
			static WRAPPER & From(WRAPPER & wrapper,gmatter * pMatter)
			{
				wrapper << pMatter->ID.id << pMatter->matter_type << pMatter->pos
					<< pMatter->dir << pMatter->dir1 << pMatter->rad
					<< pMatter->matter_state << pMatter->matter_value; 
				return wrapper;
			}
		};
		template<>
		struct Make<INFO::move_info>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int id,const A3DVECTOR & target, 
					unsigned short use_time,unsigned short speed,unsigned char move_mode)
			{
				return wrapper << id << target << use_time << speed << move_mode;
			}
		};

		template<>
		struct Make<CMD::object_move>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject * pObj,
					const A3DVECTOR & target, unsigned short use_time,
					unsigned short speed,unsigned char move_mode)
			{
				Make<single_data_header>::From(wrapper,OBJECT_MOVE);
				return Make<INFO::move_info>::From(wrapper,pObj->ID.id,target,use_time,speed,move_mode);
			}
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int id,
					const A3DVECTOR & target, unsigned short use_time,
					unsigned short speed,unsigned char move_mode)
			{
				Make<single_data_header>::From(wrapper,OBJECT_MOVE);
				return Make<INFO::move_info>::From(wrapper,id,target,use_time,speed,move_mode);
			}
		};

		template<>
		struct Make<CMD::object_stop_move>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject * pObj,
					const A3DVECTOR & target, unsigned short speed,
					unsigned char dir, unsigned char move_mode)
			{
				Make<single_data_header>::From(wrapper,OBJECT_STOP_MOVE);
				return wrapper << pObj->ID.id << target << speed << dir << move_mode;
			}
		};

		template<>
		struct Make<CMD::player_enter_world>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gplayer * pPlayer)
			{
				Make<single_data_header>::From(wrapper,PLAYER_ENTER_WORLD);
				Make<INFO::player_info_1>::From(wrapper,pPlayer);
				ASSERT(pPlayer->invisible == false);
				return wrapper;
			}
		};

		template <>
		struct Make<CMD::matter_enter_world>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gmatter * pMatter)
			{
				Make<single_data_header>::From(wrapper,MATTER_ENTER_WORLD);
				return Make<INFO::matter_info_1>::From(wrapper,pMatter);
			}
		};
		

		template <>
		struct Make<CMD::player_leave_world>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gobject * pPlayer)
			{
				Make<single_data_header>::From(wrapper,PLAYER_LEAVE_WORLD);
				return wrapper << pPlayer->ID.id;
			}
		};

		template <>
		struct Make<CMD::npc_dead>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gnpc * pNPC,const XID & killer)
			{
				Make<single_data_header>::From(wrapper,NPC_DEAD);
				return wrapper << pNPC->ID.id << killer.id;
			}
		};

		template <>
		struct Make<CMD::object_disappear>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gobject * pObj)
			{
				Make<single_data_header>::From(wrapper,OBJECT_DISAPPEAR);
				return wrapper << pObj->ID.id;
			}

			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & id)
			{
				Make<single_data_header>::From(wrapper,OBJECT_DISAPPEAR);
				return wrapper << id.id;
			}
		};
		template <>
		struct Make<CMD::object_start_attack>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gobject * pObj, int target,unsigned char attack_speed)
			{
				Make<single_data_header>::From(wrapper,OBJECT_START_ATTACK);
				return wrapper << pObj->ID.id << target << attack_speed;
			}
		};

		template <>
		struct Make<CMD::self_start_attack>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int target,unsigned char attack_speed, unsigned short ammo_remain)
			{
				Make<single_data_header>::From(wrapper,SELF_START_ATTACK);
				return wrapper << target << ammo_remain << attack_speed;
			}
		};
		
		template <>
		struct Make<CMD::self_stop_attack>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int flag)
			{
				Make<single_data_header>::From(wrapper,SELF_STOP_ATTACK);
				return wrapper << flag;
			}
		};

		template <>
		struct Make<CMD::self_attack_result>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & id, int damage, int attack_flag,unsigned char speed)
			{
				Make<single_data_header>::From(wrapper,SELF_ATTACK_RESULT);
				return wrapper << id.id << damage << attack_flag << speed;
			}
		};

		template <>
		struct Make<CMD::self_skill_attack_result>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & id,int skill_id, int damage, int attack_flag,unsigned char speed)
			{
				Make<single_data_header>::From(wrapper,SELF_SKILL_ATTACK_RESULT);
				return wrapper << id.id << skill_id << damage << attack_flag << speed;
			}
		};

		template <>
		struct Make<CMD::object_attack_result>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & attacker, const XID & target, int damage, int attack_flag , char speed)
			{
				Make<single_data_header>::From(wrapper,OBJECT_ATTACK_RESULT);
				return wrapper << attacker.id << target.id << damage << attack_flag  << speed;
			}
		};

		template <>
		struct Make<CMD::object_skill_attack_result>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & attacker, const XID & target,int skill_id, int damage, int attack_flag , char speed)
			{
				Make<single_data_header>::From(wrapper,OBJECT_SKILL_ATTACK_RESULT);
				return wrapper << attacker.id << target.id << skill_id << damage << attack_flag  << speed;
			}
		};

		template <>
		struct Make<CMD::hurt_result>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & id, int damage)
			{
				Make<single_data_header>::From(wrapper,HURT_RESULT);
				return wrapper << id.id << damage;
			}
		};

		template <>
		struct Make<CMD::error_msg>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper , int err_msg)
			{
				Make<single_data_header>::From(wrapper,ERROR_MESSAGE);
				return wrapper << err_msg;
			}
		};
		template <>
		struct Make<CMD::be_attacked>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & attacker,int damage,unsigned char eq_index,bool is_orange,int attack_flag, char speed)
			{
				Make<single_data_header>::From(wrapper,BE_ATTACKED);
				eq_index &= 0x7F;
				eq_index |= is_orange ? 0x80:0;
				return wrapper << attacker.id << damage << eq_index << attack_flag << speed;
			}
		};

		template <>
		struct Make<CMD::be_skill_attacked>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & attacker,int skill_id , int damage,unsigned char eq_index,bool is_orange,int attack_flag, char speed)
			{
				Make<single_data_header>::From(wrapper,BE_SKILL_ATTACKED);
				eq_index &= 0x7F;
				eq_index |= is_orange ? 0x80:0;
				return wrapper << attacker.id << skill_id << damage << eq_index << attack_flag << speed;
			}
		};

		template <>
		struct Make<CMD::be_hurt>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & attacker,int damage,bool invader)
			{
				Make<single_data_header>::From(wrapper,BE_HURT);
				return wrapper << attacker.id << damage << (unsigned char)invader;
			}
		};
		
		template <>
		struct Make<CMD::player_dead>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & killer,const XID & player)
			{
				Make<single_data_header>::From(wrapper,PLAYER_DEAD);
				return wrapper << killer.id << player.id;
			}
		};

		template <>
		struct Make<CMD::be_killed>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gobject * pObj,const XID & killer)
			{
				Make<single_data_header>::From(wrapper,BE_KILLED);
				return wrapper << killer.id  << pObj->pos;
			}
		};

		template <>
		struct Make<CMD::player_revival>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper , gobject * pObj, short type)
			{
				Make<single_data_header>::From(wrapper,PLAYER_REVIVAL);
				return wrapper << pObj->ID.id << type << pObj->pos;
			}
		};

		template <>
		struct Make<CMD::player_pickup_money>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int amount)
			{
				Make<single_data_header>::From(wrapper,PICKUP_MONEY);
				return wrapper << amount;
			}
		};

		template <>
		struct Make<CMD::player_pickup_item>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int type, unsigned short amount,unsigned short slot_amount,unsigned char where,unsigned char index)
			{
				Make<single_data_header>::From(wrapper,PICKUP_ITEM);
				return wrapper << type << amount << slot_amount << where << index;
			}
		};

		template<>
		struct Make<INFO::npc_info_00>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int hp,struct basic_prop & bp, struct extend_prop & ep)
			{
				return wrapper << hp << ep.max_hp;
				//return wrapper << bp.level << bp.hp << ep.max_hp;
			}
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const INFO::npc_info_00 & info)
			{
				return wrapper << info.hp << info.max_hp;
			}
		};

		template <>
		struct Make<CMD::npc_info_00>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & id,int hp,struct basic_prop & bp, struct extend_prop & ep)
			{
				Make<single_data_header>::From(wrapper,NPC_INFO_00);
				wrapper << id.id;
				return Make<INFO::npc_info_00>::From(wrapper,hp, bp,ep);
			}
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & id,const INFO::npc_info_00 & info)
			{
				Make<single_data_header>::From(wrapper,NPC_INFO_00);
				wrapper << id.id;
				return Make<INFO::npc_info_00>::From(wrapper,info);
			}
		};


		template<>
		struct Make<INFO::player_info_00>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int hp, struct basic_prop & bp, struct extend_prop & ep, char combat_state)
			{
				return wrapper <<  bp.level << combat_state << (unsigned char)bp.sec_level 
					<< hp << ep.max_hp << bp.mp << ep.max_mp;
			}

			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const INFO::player_info_00 & info)
			{
				wrapper.push_back(&info,sizeof(info));
				return wrapper;
			}
		};


		template <>
		struct Make<CMD::player_info_00>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & id,int hp,struct basic_prop & bp,struct extend_prop & ep,char combat_state)
			{
				Make<single_data_header>::From(wrapper,PLAYER_INFO_00);
				wrapper << id.id;
				return Make<INFO::player_info_00>::From(wrapper, hp, bp,ep,combat_state);
			}
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & id,const INFO::player_info_00 & info)
			{
				Make<single_data_header>::From(wrapper,PLAYER_INFO_00);
				wrapper << id.id;
				return Make<INFO::player_info_00>::From(wrapper, info);
			}
		};

		template<>
		struct Make<INFO::self_info_00>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,struct basic_prop & bp, struct extend_prop & ep,char combat_state)
			{
				return wrapper << bp.level << combat_state << (unsigned char) bp.sec_level 
					<< bp.hp << ep.max_hp << bp.mp << ep.max_mp << bp.exp << bp.skill_point << bp.ap << ep.max_ap;
			}
		};

		template<>
		struct Make<CMD::self_info_00>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,struct basic_prop & bp, struct extend_prop & ep,char combat_state)
			{
				Make<single_data_header>::From(wrapper,SELF_INFO_00);
				return Make<INFO::self_info_00>::From(wrapper, bp,ep,combat_state);
			}
		};

		template <>
		struct Make<CMD::OOS_list>
		{
			
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned int size,int id_list[])
			{
				Make<single_data_header>::From(wrapper,OUT_OF_SIGHT_LIST);
				wrapper << size;
				for(size_t i = 0; i < size; ++i)
				{
					wrapper << id_list[i];
				}
				return wrapper;
			}
		};
		template <>
		struct Make<CMD::receive_exp>
		{
			
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned short exp,unsigned short sp)
			{
				Make<single_data_header>::From(wrapper,RECEIVE_EXP);
				return wrapper << exp << sp;
			}
		};

		template <>
		struct Make<CMD::level_up>
		{
			
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject *pObject)
			{
				Make<single_data_header>::From(wrapper,LEVEL_UP);
				return wrapper << pObject->ID.id;
			}
		};

		template <>
		struct Make<CMD::unselect>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				return Make<single_data_header>::From(wrapper,UNSELECT);
			}
		};

		template <>
		struct Make<CMD::self_item_info>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char where, unsigned char index,const item_data & data,unsigned short crc)
			{
				Make<single_data_header>::From(wrapper,SELF_ITEM_INFO);
				wrapper << where << index << data.type << data.proc_type << data.count;
			//	<< data.pile_limit << data.equip_mask << (int)0 <<  data.price;
			//	wrapper << data.content_length;
				wrapper << crc << (unsigned short)(data.content_length);
				wrapper.push_back(data.item_content,data.content_length);
				return wrapper;
			}
		};

		template <>
		struct Make<CMD::self_item_empty_info>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char where, unsigned char index)
			{
				Make<single_data_header>::From(wrapper,SELF_ITEM_EMPTY_INFO);
				return wrapper << where << index;
			}
		};
		template <>
		struct Make<CMD::self_inventory_data>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, unsigned char where, unsigned char inv_size, const void * data,size_t len)
			{
				Make<single_data_header>::From(wrapper,SELF_INVENTORY_DATA);
				wrapper << where << inv_size << len;
				wrapper.push_back(data,len);
				return wrapper;
			}
		};
		
		template <>
		struct Make<CMD::self_inventory_detail_data>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, unsigned char where, unsigned char inv_size, const void * data,size_t len)
			{
				Make<single_data_header>::From(wrapper,SELF_INVENTORY_DETAIL_DATA);
				wrapper << where << inv_size << len;
				wrapper.push_back(data,len);
				return wrapper;
			}
		};

		
		template <>
		struct Make<CMD::exchange_inventory_item>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char idx1,unsigned char idx2)
			{
				Make<single_data_header>::From(wrapper,EXCHANGE_INVENTORY_ITEM);
				return wrapper << idx1 << idx2;
			}
		};
		template <>
		struct Make<CMD::move_inventory_item>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char src,unsigned char dest,unsigned short count)
			{
				Make<single_data_header>::From(wrapper,MOVE_INVENTORY_ITEM);
				return wrapper << src << dest << count;
			}
		};

		template <>
		struct Make<CMD::player_drop_item>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char where, unsigned char index, int type, unsigned short count, const char drop_type)
			{
				Make<single_data_header>::From(wrapper,PLAYER_DROP_ITEM);
				return wrapper << where << index << count << type << drop_type;
			}
		};
		
		template <>
		struct Make<CMD::exchange_equipment_item>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char index1, unsigned char index2)
			{
				Make<single_data_header>::From(wrapper,EXCHANGE_EQUIPMENT_ITEM);
				return wrapper << index1 << index2;
			}
		};

		template <>
		struct Make<CMD::equip_item>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char idx_inv, unsigned char idx_eq,unsigned short count_inv,unsigned short count_eq )
			{
				Make<single_data_header>::From(wrapper,EQUIP_ITEM);
				return wrapper << idx_inv << idx_eq << count_inv << count_eq;
			}
		};

		template <>
		struct Make<CMD::move_equipment_item>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char idx_inv, unsigned char idx_eq,unsigned short amount)
			{
				Make<single_data_header>::From(wrapper,MOVE_EQUIPMENT_ITEM);
				return wrapper << idx_inv << idx_eq << amount;
			}
		};
		template <>
		struct Make<CMD::self_get_property>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,size_t status_point, const struct extend_prop & prop,int crit_rate,int penetration,int resilience,int invisible_degree,int anti_invisible_degree, int attack_degree, int defend_degree, int armor_pierce, int magic_pierce, int crit_damage_bonus, int hp_gen, int mp_gen, int gp_gen, int exp_gen, int sp_gen, int durability_dec, int debuff_attack, int debuff_dodge)
			{
				Make<single_data_header>::From(wrapper,SELF_GET_EXT_PROPERTY);
				return wrapper << status_point << prop<<crit_rate << penetration << resilience << invisible_degree << anti_invisible_degree << attack_degree << defend_degree << armor_pierce << magic_pierce << crit_damage_bonus << hp_gen << mp_gen << gp_gen << exp_gen << sp_gen << durability_dec << debuff_attack << debuff_dodge;
			}
		};

		template <>
		struct Make<CMD::set_status_point>
		{
			template <typename WRAPPER>
				inline static WRAPPER & From(WRAPPER & wrapper,size_t vit,size_t eng,size_t str,size_t agi,size_t remain)
				{
					Make<single_data_header>::From(wrapper,SET_STATUS_POINT);
					return wrapper << vit << eng << str << agi << remain;
				}
		};

		template <>
		struct Make<CMD::player_select_target>
		{
			template <typename WRAPPER>
				inline static WRAPPER & From(WRAPPER & wrapper,int id)
				{
					Make<single_data_header>::From(wrapper,SELECT_TARGET);
					return wrapper << id;
				}
		};

		template <>
		struct Make<CMD::player_extprop_base>
		{
			template <typename WRAPPER>
				inline static WRAPPER & From(WRAPPER & wrapper,gactive_imp * pObject)
				{
					Make<single_data_header>::From(wrapper,PLAYER_EXTPROP_BASE);
					const struct extend_prop & ep = pObject->_cur_prop;
					return wrapper << pObject->_parent->ID.id
							<< ep.vitality << ep.energy << ep.strength
							<< ep.agility<< ep.max_hp<< ep.max_mp 
							<< ep.hp_gen<< ep.mp_gen;
				}
		};
		
		template <>
		struct Make<CMD::player_extprop_move>
		{
			template <typename WRAPPER>
				inline static WRAPPER & From(WRAPPER & wrapper,gactive_imp * pObject)
				{
					Make<single_data_header>::From(wrapper,PLAYER_EXTPROP_MOVE);
					const struct extend_prop & ep = pObject->_cur_prop;
					return wrapper << pObject->_parent->ID.id
							<< ep.walk_speed << ep.run_speed
							<< ep.swim_speed << ep.flight_speed;
				}
		};

		template <>
		struct Make<CMD::player_extprop_attack>
		{
			template <typename WRAPPER>
				inline static WRAPPER & From(WRAPPER & wrapper,gactive_imp * pObject)
				{
					Make<single_data_header>::From(wrapper,PLAYER_EXTPROP_ATTACK);
					const struct extend_prop & ep = pObject->_cur_prop;
					wrapper << pObject->_parent->ID.id
						<< ep.attack << ep.damage_low
						<< ep.damage_high << ep.attack_speed
						<< ep.attack_range;
					wrapper << ep.addon_damage[0].damage_low << ep.addon_damage[0].damage_high;
					wrapper << ep.addon_damage[1].damage_low << ep.addon_damage[1].damage_high;
					wrapper << ep.addon_damage[2].damage_low << ep.addon_damage[2].damage_high;
					wrapper << ep.addon_damage[3].damage_low << ep.addon_damage[3].damage_high;
					wrapper << ep.addon_damage[4].damage_low << ep.addon_damage[4].damage_high;
					return wrapper << ep.damage_magic_low << ep.damage_magic_high;
				}
		};

		template <>
		struct Make<CMD::player_extprop_defense>
		{
			template <typename WRAPPER>
				inline static WRAPPER & From(WRAPPER & wrapper,gactive_imp * pObject)
				{
					Make<single_data_header>::From(wrapper,PLAYER_EXTPROP_DEFENSE);
					const struct extend_prop & ep = pObject->_cur_prop;
					return wrapper << pObject->_parent->ID.id
						<< ep.resistance[0]
						<< ep.resistance[1]
						<< ep.resistance[2]
						<< ep.resistance[3]
						<< ep.resistance[4]
						<< ep.defense
						<< ep.armor;
				}
		};

		template <>
		struct Make<CMD::team_leader_invite>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & leader, int seq,short pickupflag)
			{
				Make<single_data_header>::From(wrapper,TEAM_LEADER_INVITE);
				return wrapper << leader.id << seq << pickupflag;
			}
		};
		
		template <>
		struct Make<CMD::team_reject_invite>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & member)
			{
				Make<single_data_header>::From(wrapper,TEAM_REJECT_INVITE);
				return wrapper << member.id;
			}
		};
		
		template <>
		struct Make<CMD::team_join_team>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & leader,short pickup_flag)
			{
				Make<single_data_header>::From(wrapper,TEAM_JOIN_TEAM);
				return wrapper << leader.id << pickup_flag;
			}
		};
		
		template <>
		struct Make<CMD::team_member_leave>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & leader,const XID & member,short type)
			{
				Make<single_data_header>::From(wrapper,TEAM_MEMBER_LEAVE);
				return wrapper << leader.id << member.id << type;
			}
		};
		
		template <>
		struct Make<CMD::team_leave_party>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & leader,short type)
			{
				Make<single_data_header>::From(wrapper,TEAM_LEAVE_PARTY);
				return wrapper << leader.id << type;
			}
		};

		template <>
		struct Make<CMD::team_new_member>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & member)
			{
				Make<single_data_header>::From(wrapper,TEAM_NEW_MEMBER);
				return wrapper << member.id;
			}
		};

		template <>
		struct Make<CMD::team_leader_cancel_party>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & leader)
			{
				Make<single_data_header>::From(wrapper,TEAM_LEADER_CANCEL_PARTY);
				return wrapper << leader.id;
			}
		};

		template <>
		struct Make<CMD::team_member_data>
		{
			template <typename WRAPPER,typename MEMBER_ENTRY>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & leader,unsigned char team_count, unsigned char data_count, const MEMBER_ENTRY ** list)
			{
				Make<single_data_header>::From(wrapper,TEAM_MEMBER_DATA);
				wrapper << team_count << data_count << leader.id;
				for(size_t i = 0; i < data_count; i ++)
				{
					const MEMBER_ENTRY *ent = list[i];
					wrapper << ent->id.id << ent->data.level 
						<< ent->data.combat_state << ent->data.sec_level  << (char)(ent->data.wallow_level - 1)
						<< ent->data.hp << ent->data.mp << ent->data.max_hp 
						<< ent->data.max_mp;
				}
				return wrapper;
			}
			template <typename WRAPPER,typename MEMBER_ENTRY>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & leader,unsigned char team_count, const MEMBER_ENTRY * list)
			{
				Make<single_data_header>::From(wrapper,TEAM_MEMBER_DATA);
				wrapper << team_count << team_count << leader.id;
				for(size_t i = 0; i < team_count; i ++)
				{
					const MEMBER_ENTRY &ent = list[i];
					wrapper << ent.id.id << ent.data.level 
						<< ent.data.combat_state 
						<< ent.data.sec_level << (char)(ent.data.wallow_level - 1) << ent.data.hp 
						<< ent.data.mp << ent.data.max_hp << ent.data.max_mp;
				}
				return wrapper;
			}
		};

		template <>
		struct Make<CMD::teammate_pos>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & id,const A3DVECTOR & pos,int tag)
			{
				Make<single_data_header>::From(wrapper,TEAMMATE_POS);
				return wrapper << id.id << pos << tag;
			}
		};

		template <>
		struct Make<CMD::send_equipment_info>
		{
			template <typename WRAPPER, typename OCTETS>
			inline static WRAPPER & From(WRAPPER & wrapper,gplayer* pPlayer,unsigned int mask,OCTETS &data)
			{
				Make<single_data_header>::From(wrapper,EQUIPMENT_DATA);
				wrapper << (unsigned short)pPlayer->crc << pPlayer->ID.id << mask;
				if(size_t rst = data.size())
				{
					ASSERT(rst % 4 == 0);
					wrapper.push_back(data.begin(),rst);
				}
				return  wrapper ;
			}
		};

		template <>
		struct Make<CMD::equipment_info_changed>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gplayer* pPlayer,unsigned int mask_add,unsigned int mask_del,const void * buf, size_t size)
			{
				Make<single_data_header>::From(wrapper,EQUIPMENT_INFO_CHANGED);
				wrapper << (unsigned short)pPlayer->crc << pPlayer->ID.id << mask_add << mask_del;
				if(size)
				{
					ASSERT(size % 4 == 0);
					wrapper.push_back(buf,size);
				}
				return  wrapper ;
			}
		};

		template <>
		struct Make<CMD::equipment_damaged>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char index)
			{
				Make<single_data_header>::From(wrapper,EQUIPMENT_DAMAGED);
				return wrapper << index;
			}
		};

		template <>
		struct Make<CMD::team_member_pickup>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & id, int type, int count)
			{
				Make<single_data_header>::From(wrapper,TEAM_MEMBER_PICKUP);
				return wrapper << id.id << type << count;
			}
		};

		template <>
		struct Make<CMD::npc_greeting>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & provider)
			{
				Make<single_data_header>::From(wrapper,NPC_GREETING);
				return wrapper << provider.id;
			}
		};

		template <>
		struct Make<CMD::npc_service_content>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & self,int type, const void * buf ,size_t size)
			{
				Make<single_data_header>::From(wrapper,NPC_SERVICE_CONTENT);
				wrapper << self.id << type << size;
				if(size) wrapper.push_back(buf,size);
				return wrapper;
			}
		};
		
		template <>
		struct Make<CMD::player_purchase_item>
		{
			template <typename WRAPPER>
			inline static WRAPPER & FirstStep(WRAPPER & wrapper, size_t cost,unsigned short all_amount)
			{
				Make<single_data_header>::From(wrapper,PURCHASE_ITEM);
				return wrapper << cost << (unsigned char)0 << all_amount ;
			}

			template <typename WRAPPER>
			inline static WRAPPER & FirstStep(WRAPPER & wrapper, size_t cost,unsigned short all_amount,bool)
			{
				Make<single_data_header>::From(wrapper,PURCHASE_ITEM);
				return wrapper << cost << (unsigned char)1 << all_amount;
			}
			template <typename WRAPPER>
			inline static WRAPPER & SecondStep(WRAPPER & wrapper,const item_data *pData,unsigned short count, unsigned short inv_index)
			{
				return wrapper << pData->type << count << inv_index << (unsigned char)0;
			}

			template <typename WRAPPER>
			inline static WRAPPER & SecondStep(WRAPPER & wrapper,int type ,unsigned short count, unsigned short inv_index)
			{
				return wrapper << type << count << inv_index << (unsigned char)0;
			}

			template <typename WRAPPER>
			inline static WRAPPER & SecondStep(WRAPPER & wrapper,int type ,unsigned short count, unsigned short inv_index, unsigned char stall_index)
			{
				return wrapper << type << count << inv_index << stall_index;
			}
		};

		template <>
		struct Make<CMD::item_to_money>
		{
			template < typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, unsigned short index, int type, size_t count,size_t money)
			{
				Make<single_data_header>::From(wrapper,ITEM_TO_MONEY);
				return wrapper << index << type << count << money;
			}
		};

		template <>
		struct Make<CMD::repair_all>
		{
			template < typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, size_t cost)
			{
				Make<single_data_header>::From(wrapper,REPAIR_ALL);
				return wrapper << cost;
			}
		};

		template <>
		struct Make<CMD::repair>
		{
			template < typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, unsigned char where,unsigned char index,size_t cost)
			{
				Make<single_data_header>::From(wrapper,REPAIR);
				return wrapper << where << index << cost;
			}
		};

		template <>
		struct Make<CMD::renew>
		{
			template < typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				return Make<single_data_header>::From(wrapper,RENEW);
			}
		};

		template <>
		struct Make<CMD::spend_money>
		{
			template < typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,size_t cost)
			{
				Make<single_data_header>::From(wrapper,SPEND_MONEY);
				return wrapper << cost;
			}
		};

		template <>
		struct Make<CMD::player_pickup_money_in_trade>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, size_t amount)
			{
				Make<single_data_header>::From(wrapper,PICKUP_MONEY_IN_TRADE);
				return wrapper << amount;
			}
		};

		template <>
		struct Make<CMD::player_pickup_item_in_trade>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int type, unsigned short amount)
			{
				Make<single_data_header>::From(wrapper,PICKUP_ITEM_IN_TRADE);
				return wrapper << type << amount;
			}
		};

		template <>
		struct Make<CMD::player_pickup_money_after_trade>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, size_t amount)
			{
				Make<single_data_header>::From(wrapper,PICKUP_MONEY_AFTER_TRADE);
				return wrapper << amount;
			}
		};

		template <>
		struct Make<CMD::player_pickup_item_after_trade>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int type, unsigned short amount,unsigned short slot_amount,unsigned short index)
			{
				Make<single_data_header>::From(wrapper,PICKUP_ITEM_AFTER_TRADE);
				return wrapper << type << amount << slot_amount << index;
			}
		};
		
		template <>
		struct Make<CMD::get_own_money>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, size_t amount,size_t capacity)
			{
				Make<single_data_header>::From(wrapper,GET_OWN_MONEY);
				return wrapper << amount << capacity;
			}
		};

		template<>
		struct Make<CMD::object_attack_once>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, unsigned char proj_amount)
			{
				Make<single_data_header>::From(wrapper,OBJECT_ATTACK_ONCE);
				return wrapper << proj_amount;
			}
		};

		template<>
		struct Make<CMD::object_cast_skill>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & caster, const XID & target, int skill,unsigned short time, unsigned char level)
			{
				Make<single_data_header>::From(wrapper,OBJECT_CAST_SKILL);
				return wrapper << caster.id << target.id << skill << time << level;
			}
		};

		template<>
		struct Make<CMD::skill_interrupted>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & caster)
			{
				Make<single_data_header>::From(wrapper,SKILL_INTERRUPTED);
				return wrapper << caster.id;
			}
		};
		
		template<>
		struct Make<CMD::self_skill_interrupted>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char reason)
			{
				Make<single_data_header>::From(wrapper,SELF_SKILL_INTERRUPTED);
				return wrapper << reason;
			}
		};

		template<>
		struct Make<CMD::skill_perform>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				return Make<single_data_header>::From(wrapper,SKILL_PERFORM);
			}
		};

		template <>
		struct Make<object_be_attacked>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & id)
			{
				Make<single_data_header>::From(wrapper,OBJECT_BE_ATTACKED);
				return wrapper << id.id;
			}
		};

		template <>
		struct Make<skill_data>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const void *buf, size_t size)
			{
				Make<single_data_header>::From(wrapper,SKILL_DATA);
				wrapper.push_back(buf,size);
				return wrapper;
			}
		};

		template <>
		struct Make<player_use_item>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,char where, unsigned char index, int item_id, unsigned short use_count)
			{
				Make<single_data_header>::From(wrapper,PLAYER_USE_ITEM);
				return wrapper << where << index << item_id << use_count;
			}
		};

		template <>
		struct Make<embed_item>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char chip, unsigned char equip)
			{
				Make<single_data_header>::From(wrapper,EMBED_ITEM);
				return wrapper << chip << equip;
			}
		};

		template <>
		struct Make<clear_embedded_chip>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned short equip_idx, size_t cost)
			{
				Make<single_data_header>::From(wrapper,CLEAR_EMBEDDED_CHIP);
				return wrapper << equip_idx << cost;
			}
		};

		template <>
		struct Make<cost_skill_point>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int sp)
			{
				Make<single_data_header>::From(wrapper,COST_SKILL_POINT);
				return wrapper << sp;
			}
		};

		template <>
		struct Make<learn_skill>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int skill,int level)
			{
				Make<single_data_header>::From(wrapper,LEARN_SKILL);
				return wrapper << skill << level;
			}
		};

		template <>
		struct Make<object_takeoff>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject *pObj)
			{
				Make<single_data_header>::From(wrapper,OBJECT_TAKEOFF);
				return wrapper << pObj->ID.id;
			}
		};

		template <>
		struct Make<object_landing>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject *pObj)
			{
				Make<single_data_header>::From(wrapper,OBJECT_LANDING);
				return wrapper << pObj->ID.id;
			}
		};

		template <>
		struct Make<flysword_time_capacity>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char where, unsigned char index, int cur_time)
			{
				Make<single_data_header>::From(wrapper,FLYSWORD_TIME_CAPACITY);
				return wrapper << where << index << cur_time;
			}
		};
		
		template <>
		struct Make<CMD::player_obtain_item>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int type, unsigned short amount,unsigned short slot_amount,unsigned char where,unsigned char index)
			{
				Make<single_data_header>::From(wrapper,OBTAIN_ITEM);
				return wrapper << type << amount << slot_amount << where << index;
			}
		};
		
		template <>
		struct Make<CMD::produce_start>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int type, unsigned short use_time,unsigned short count)
			{
				Make<single_data_header>::From(wrapper,PRODUCE_START);
				return wrapper << use_time << count << type ;
			}
		};
		
		template <>
		struct Make<CMD::produce_once>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int type, unsigned short amount,unsigned short slot_amount,unsigned char where,unsigned char index)
			{
				Make<single_data_header>::From(wrapper,PRODUCE_ONCE);
				return wrapper << type << amount << slot_amount << where << index;
			}
		};

		template <>
		struct Make<CMD::produce_end>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				return Make<single_data_header>::From(wrapper,PRODUCE_END);
			}
		};
		
		template <>
		struct Make<CMD::decompose_start>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned short use_time, int type)
			{
				Make<single_data_header>::From(wrapper,DECOMPOSE_START);
				return wrapper << use_time << type;
			}
		};

		template <>
		struct Make<CMD::decompose_end>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				return Make<single_data_header>::From(wrapper,DECOMPOSE_END);
			}
		};
		
		template <>
		struct Make<CMD::task_data>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const void * active,size_t asize, const void * finished, size_t fsize, const void * finished_time, size_t tsize)
			{
				Make<single_data_header>::From(wrapper,TASK_DATA);
				wrapper << asize;
				wrapper.push_back(active,asize);
				wrapper << fsize;
				wrapper.push_back(finished,fsize);
				wrapper << tsize;
				wrapper.push_back(finished_time,tsize);
				return wrapper;
			}
		};

		template <>
		struct Make<CMD::task_var_data>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const void * buf,size_t size)
			{
				Make<single_data_header>::From(wrapper,TASK_VAR_DATA);
				wrapper << size;
				wrapper.push_back(buf,size);
				return wrapper;
			}
		};

		template <>
		struct Make<CMD::object_start_use>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gplayer * pPlayer,int type, unsigned short time)
			{
				Make<single_data_header>::From(wrapper,OBJECT_START_USE);
				return wrapper << pPlayer->ID.id << type << time;
			}
		};
		
		template <>
		struct Make<CMD::object_cancel_use>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gplayer * pPlayer)
			{
				Make<single_data_header>::From(wrapper,OBJECT_CANCEL_USE);
				return wrapper << pPlayer->ID.id;
			}
		};

		template <>
		struct Make<CMD::object_use_item>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gplayer * pPlayer,int type)
			{
				Make<single_data_header>::From(wrapper,OBJECT_USE_ITEM);
				return wrapper << pPlayer->ID.id  << type;
			}
		};

		template <>
		struct Make<CMD::object_start_use_with_target>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gplayer * pPlayer,int type, unsigned short time,const XID & target)
			{
				Make<single_data_header>::From(wrapper,OBJECT_START_USE_WITH_TARGET);
				return wrapper << pPlayer->ID.id << target.id << type << time;
			}
		};
		
		template <>
		struct Make<CMD::object_sit_down>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject * pObj)
			{
				Make<single_data_header>::From(wrapper,OBJECT_SIT_DOWN);
				//return wrapper << pObj->ID.id << pObj->pos; $$$$$$$4
				return wrapper << pObj->ID.id;
			}
		};

		template <>
		struct Make<CMD::object_stand_up>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject * pObj)
			{
				Make<single_data_header>::From(wrapper,OBJECT_STAND_UP);
				return wrapper << pObj->ID.id;
			}
		};
		template <>
		struct Make<CMD::object_do_emote>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject * pObj,unsigned short emotion)
			{
				Make<single_data_header>::From(wrapper, OBJECT_DO_EMOTE);
				return wrapper << pObj->ID.id << emotion ;
			}
		};

		template <>
		struct Make<CMD::server_timestamp>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int timestamp, int lua_version)
			{
				Make<single_data_header>::From(wrapper, SERVER_TIMESTAMP );
				return wrapper << timestamp << lua_version;
			}
		};

		template <>
		struct Make<CMD::notify_root>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject *pObject)
			{
				Make<single_data_header>::From(wrapper, NOTIFY_ROOT);
				return wrapper << pObject->ID.id << pObject->pos;
			}
		};

		template <>
		struct Make<CMD::self_notify_root>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject *pObject,unsigned char type)
			{
				Make<single_data_header>::From(wrapper, SELF_NOTIFY_ROOT);
				return wrapper << pObject->pos << type;
			}
		};

		template <>
		struct Make<CMD::dispel_root>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper , unsigned char type)
			{
				return Make<single_data_header>::From(wrapper, DISPEL_ROOT) << type;
			}
		};

		template <>
		struct Make<CMD::invader_rise>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gobject * pObj)
			{
				Make<single_data_header>::From(wrapper, INVADER_RISE);
				return wrapper << pObj->ID.id;
			}
		};


		template <>
		struct Make<CMD::pariah_rise>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gplayer * pObj)
			{
				Make<single_data_header>::From(wrapper, PARIAH_RISE);
				return wrapper << pObj->ID.id << (char)(pObj->pariah_state);
			}
		};

		template <>
		struct Make<CMD::invader_fade>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gobject * pObj)
			{
				Make<single_data_header>::From(wrapper, INVADER_FADE);
				return wrapper << pObj->ID.id;
			}
		};

		template <>
		struct Make<CMD::self_stop_skill>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				return Make<single_data_header>::From(wrapper, SELF_STOP_SKILL);
			}
		};
		

		template <>
		struct Make<CMD::update_visible_state>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject *pObj,unsigned int state,unsigned int state2,unsigned int state3,unsigned int state4)
			{
				Make<single_data_header>::From(wrapper, UPDATE_VISIBLE_STATE);
				return wrapper << pObj->ID.id << state << state2 << state3 << state4;
			}
		};

		template <>
		struct Make<CMD::object_state_notify>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & id,unsigned short *state_list,size_t state_count,int * param_list,size_t param_count)
			{
				Make<single_data_header>::From(wrapper, OBJECT_STATE_NOTIFY);
				unsigned short count = state_count;
				wrapper << id.id  << count;
				if(count) wrapper.push_back(state_list,((int)count)*sizeof(unsigned short));
				count = param_count;
				wrapper << count;
				if(count) wrapper.push_back(param_list,((int)count)*sizeof(int));
				return wrapper;
			}
		};

		template <>
		struct Make<CMD::player_gather_start>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & player, int mine,unsigned char use_time)
			{
				Make<single_data_header>::From(wrapper, PLAYER_GATHER_START);
				return wrapper << player.id << mine  << use_time;
			}
		};

		template <>
		struct Make<CMD::player_gather_stop>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & player)
			{
				Make<single_data_header>::From(wrapper, PLAYER_GATHER_STOP);
				return wrapper << player.id;
			}
		};

		template <>
		struct Make<CMD::trashbox_passwd_changed>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char has_passwd)
			{
				Make<single_data_header>::From(wrapper, TRASHBOX_PASSWD_CHANGED);
				return wrapper << has_passwd;
			}
		};

		template <>
		struct Make<CMD::trashbox_passwd_state>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char has_passwd)
			{
				Make<single_data_header>::From(wrapper, TRASHBOX_PASSWD_STATE);
				return wrapper << has_passwd;
			}
		};

		template <>
		struct Make<CMD::trashbox_open>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned short size,unsigned short size2,unsigned short size3)
			{
				return Make<single_data_header>::From(wrapper, TRASHBOX_OPEN) << size << size2 << size3;
			}
		};

		template <>
		struct Make<CMD::trashbox_close>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				return Make<single_data_header>::From(wrapper, TRASHBOX_CLOSE);
			}
		};

		template <>
		struct Make<CMD::trashbox_wealth>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,size_t amount)
			{
				Make<single_data_header>::From(wrapper, TRASHBOX_WEALTH);
				return wrapper << amount;
			}
		};

		template <>
		struct Make<CMD::exchange_trashbox_item>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char where,unsigned char idx1,unsigned char idx2)
			{
				Make<single_data_header>::From(wrapper, EXCHANGE_TRASHBOX_ITEM);
				return wrapper << where << idx1 << idx2;
			}
		};

		template <>
		struct Make<CMD::move_trashbox_item>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char where,unsigned char src,unsigned char dest, size_t amount)
			{
				Make<single_data_header>::From(wrapper, MOVE_TRASHBOX_ITEM);
				return wrapper << where << src << dest << amount;
			}
		};

		template <>
		struct Make<CMD::exchange_trashbox_inventory>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char where,unsigned char idx_tra,unsigned char idx_inv)
			{
				Make<single_data_header>::From(wrapper, EXCHANGE_TRASHBOX_INVENTORY);
				return wrapper << where << idx_tra << idx_inv;
			}
		};

		template <>
		struct Make<CMD::inventory_item_to_trash>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char where,unsigned char src,unsigned char dest, size_t amount)
			{
				Make<single_data_header>::From(wrapper, INVENTORY_ITEM_TO_TRASH);
				return wrapper << where << src << dest << amount;
			}
		};

		template <>
		struct Make<CMD::trash_item_to_inventory>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned char where,unsigned char src,unsigned char dest, size_t amount)
			{
				Make<single_data_header>::From(wrapper, TRASH_ITEM_TO_INVENTORY );
				return wrapper << where << src << dest << amount;
			}
		};

		template <>
		struct Make<CMD::exchange_trash_money>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int inv_money,int tra_money)
			{
				Make<single_data_header>::From(wrapper, EXCHANGE_TRASH_MONEY );
				return wrapper << inv_money << tra_money;
			}
		};

		template <>
		struct Make<CMD::enchant_result>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject * pObj, const XID & caster, int skill, char level, char orange_name,int at_state)
			{
				Make<single_data_header>::From(wrapper, ENCHANT_RESULT);
				return wrapper << caster.id << pObj->ID.id << skill << level << orange_name << at_state;
			}
		};

		template <>
		struct Make<CMD::object_do_action>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject * pObj,unsigned char action)
			{
				Make<single_data_header>::From(wrapper, OBJECT_DO_ACTION);
				return wrapper << pObj->ID.id << action;
			}
		};

		template <>
		struct Make<CMD::player_set_adv_data>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject * pObj,int data1,int data2)
			{
				Make<single_data_header>::From(wrapper, PLAYER_SET_ADV_DATA);
				return wrapper << pObj->ID.id << data1 << data2;
			}
		};

		template <>
		struct Make<CMD::player_clr_adv_data>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject * pObj)
			{
				Make<single_data_header>::From(wrapper, PLAYER_CLR_ADV_DATA);
				return wrapper << pObj->ID.id;
			}
		};

		template <>
		struct Make<CMD::player_in_team>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject * pObj,unsigned char state)
			{
				Make<single_data_header>::From(wrapper, PLAYER_IN_TEAM);
				return wrapper << pObj->ID.id << state;
			}
		};
		
		template <>
		struct Make<CMD::team_apply_request>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int id)
			{
				Make<single_data_header>::From(wrapper, TEAM_APPLY_REQUEST);
				return wrapper << id;
			}
		};

		template <>
		struct Make<CMD::object_do_emote_restore>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject * pObj,unsigned short emotion)
			{
				Make<single_data_header>::From(wrapper, OBJECT_DO_EMOTE_RESTORE);
				return wrapper << pObj->ID.id << emotion ;
			}
		};
		
		template <>
		struct Make<CMD::concurrent_emote_request>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int id, unsigned short action)
			{
				Make<single_data_header>::From(wrapper, CONCURRENT_EMOTE_REQUEST);
				return wrapper << id << action;
			}
		};

		template <>
		struct Make<CMD::do_concurrent_emote>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int self_id, int id, unsigned short action)
			{
				Make<single_data_header>::From(wrapper, DO_CONCURRENT_EMOTE);
				return wrapper << self_id << id << action;
			}
		};

		template <>
		struct Make<CMD::matter_pickup>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gobject * pObj,int who)
			{
				Make<single_data_header>::From(wrapper,MATTER_PICKUP);
				return wrapper << pObj->ID.id << who;
			}
		};

		template <>
		struct Make<CMD::mafia_info_notify>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gplayer * pObj)
			{
				Make<single_data_header>::From(wrapper,MAFIA_INFO_NOTIFY);
				return wrapper << pObj->ID.id << pObj->id_mafia << pObj->rank_mafia;
			}
		};

		template <>
		struct Make<CMD::mafia_trade_start>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				return Make<single_data_header>::From(wrapper,MAFIA_TRADE_START);
			}
		};

		template <>
		struct Make<CMD::mafia_trade_end>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				return Make<single_data_header>::From(wrapper,MAFIA_TRADE_END);
			}
		};

		template <>
		struct Make<CMD::task_deliver_item>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int type, unsigned short amount,unsigned short slot_amount,unsigned char where,unsigned char index)
			{
				Make<single_data_header>::From(wrapper,TASK_DELIVER_ITEM);
				return wrapper << type << amount << slot_amount << where << index;
			}
		};

		template <>
		struct Make<CMD::task_deliver_reputaion>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int delta, int reputation) 
			{
				Make<single_data_header>::From(wrapper,TASK_DELIVER_REPUTATION);
				return wrapper << delta << reputation;
			}
		};

		template <>
		struct Make<CMD::task_deliver_exp>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int exp, int sp) 
			{
				Make<single_data_header>::From(wrapper,TASK_DELIVER_EXP);
				return wrapper << exp << sp;
			}
		};

		template <>
		struct Make<CMD::task_deliver_money>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,size_t delta, size_t cur_money)
			{
				Make<single_data_header>::From(wrapper,TASK_DELIVER_MONEY);
				return wrapper << delta << cur_money;
			}
		};

		template <>
		struct Make<CMD::task_deliver_level2>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gplayer * pPlayer, int level2)
			{
				Make<single_data_header>::From(wrapper,TASK_DELIVER_LEVEL2);
				return wrapper << pPlayer->ID.id <<  level2;
			}
		};

		template <>
		struct Make<CMD::player_reputation>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int reputation)
			{
				Make<single_data_header>::From(wrapper,PLAYER_REPUTATION);
				return wrapper << reputation;
			}
		};
		
		template <>
		struct Make<CMD::identify_result>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,char index, char result)
			{
				Make<single_data_header>::From(wrapper,IDENTIFY_RESULT);
				return wrapper << index << result;
			}
		};

		template <>
		struct Make<CMD::player_change_shape>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject * pObj,char shape)
			{
				Make<single_data_header>::From(wrapper,PLAYER_CHANGE_SHAPE);
				return wrapper << pObj->ID.id << shape;
			}
		};

		template <>
		struct Make<CMD::player_enter_sanctuary>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				return Make<single_data_header>::From(wrapper,PLAYER_ENTER_SANCTUARY);
			}
		};
		
		template <>
		struct Make<CMD::player_leave_sanctuary>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				return Make<single_data_header>::From(wrapper,PLAYER_LEAVE_SANCTUARY);
			}
		};

		template <>
		struct Make<INFO::market_goods>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				return wrapper << (int)0;
			}

			template <typename WRAPPER>
			inline static WRAPPER & SellItem(WRAPPER & wrapper, int type, int count, size_t price, const item_data & data)
			{
				ASSERT(type == data.type);
				wrapper << type << count << price;
				wrapper << (unsigned short)(data.content_length);
				wrapper.push_back(data.item_content,data.content_length);
				return wrapper;
			}

			template <typename WRAPPER>
			inline static WRAPPER & BuyItem(WRAPPER & wrapper, int type, int count, size_t price)
			{
				return wrapper << type << -count << price;
			}
		};

		template <>
		struct Make<CMD::player_market_info>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gobject * pObj, int market_id, size_t count)
			{
				Make<single_data_header>::From(wrapper,PLAYER_MARKET_INFO);
				return wrapper << pObj->ID.id << market_id << count;
			}
			
		};

		template <>
		struct Make<CMD::player_open_market>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gobject * pObj, unsigned char market_crc,const char * name, size_t len)
			{
				Make<single_data_header>::From(wrapper,PLAYER_OPEN_MARKET);
				wrapper << pObj->ID.id << market_crc; 
				if(len > 127) len = 127;
				wrapper << (unsigned char) len;
				wrapper.push_back(name,len);
				return wrapper;
			}
			
		};

		template <>
		struct Make<CMD::self_open_market>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, unsigned short count)
			{
				Make<single_data_header>::From(wrapper,SELF_OPEN_MARKET);
				return wrapper << count;
			}

			template <typename WRAPPER>
			inline static WRAPPER & AddGoods(WRAPPER & wrapper, int type, unsigned short index, unsigned short count ,size_t price)
			{
				return wrapper << type << index << count << price;
			}
		};

		template <>
		struct Make<CMD::player_cancel_market>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject * pObj)
			{
				Make<single_data_header>::From(wrapper,PLAYER_CANCEL_MARKET);
				return wrapper << pObj->ID.id;
			}
		};

		template <>
		struct Make<CMD::player_market_trade_success>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int trader)
			{
				Make<single_data_header>::From(wrapper,PLAYER_MARKET_TRADE_SUCCESS);
				return wrapper << trader;
			}
		};
		template <>
		struct Make<CMD::player_market_name>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gplayer * pPlayer,const char * name, size_t name_len)
			{
				Make<single_data_header>::From(wrapper,PLAYER_MARKET_NAME);
				wrapper << pPlayer->ID.id << pPlayer->market_id;
				if(name_len > 127) name_len = 127;
				wrapper << (unsigned char) name_len;
				wrapper.push_back(name,name_len);
				return wrapper;
			};
		};

		template <>
		struct Make<CMD::player_start_travel>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gplayer * pPlayer,unsigned char vehicle)
			{
				Make<single_data_header>::From(wrapper,PLAYER_START_TRAVEL);
				return wrapper << pPlayer->ID.id << vehicle;
			};
		};

		template <>
		struct Make<CMD::self_start_travel>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, float speed, const A3DVECTOR & dest, int line_no, unsigned char vehicle)
			{
				Make<single_data_header>::From(wrapper,SELF_START_TRAVEL);
				return wrapper << speed << dest << line_no << vehicle;
			};
		};

		template <>
		struct Make<CMD::player_complete_travel>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gplayer * pPlayer, unsigned char vehicle)
			{
				Make<single_data_header>::From(wrapper,PLAYER_COMPLETE_TRAVEL);
				return wrapper <<  pPlayer->ID.id << vehicle; 
			};
		};
		
		template <>
		struct Make<CMD::gm_toggle_invincible>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, unsigned char tmp)
			{
				Make<single_data_header>::From(wrapper,GM_TOGGLE_INVINCIBLE);
				return wrapper <<  tmp;
			};
		};

		template <>
		struct Make<CMD::gm_toggle_invisible>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, unsigned char tmp)
			{
				Make<single_data_header>::From(wrapper,GM_TOGGLE_INVISIBLE);
				return wrapper <<  tmp;
			};
		};

		template <>
		struct Make<CMD::self_trace_cur_pos>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const A3DVECTOR & pos, unsigned short seq)
			{
				Make<single_data_header>::From(wrapper,SELF_TRACE_CUR_POS);
				return wrapper <<  pos << seq;
			};
		};

		template <>
		struct Make<CMD::object_cast_instant_skill>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gobject * pObj, const XID & target, int skill, unsigned char level)
			{
				Make<single_data_header>::From(wrapper,OBJECT_CAST_INSTANT_SKILL);
				return wrapper << pObj->ID.id << target.id << skill << level;
			};
		};

		template <>
		struct Make<CMD::activate_waypoint>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, unsigned short waypoint)
			{
				Make<single_data_header>::From(wrapper,ACTIVATE_WAYPOINT);
				return wrapper << waypoint;
			};
		};

		template <>
		struct Make<CMD::player_waypoint_list>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const unsigned short * wlist,size_t count)
			{
				Make<single_data_header>::From(wrapper,PLAYER_WAYPOINT_LIST);
				wrapper << count;
				if(count) wrapper.push_back(wlist,sizeof(unsigned short)* count);
				return wrapper;
			};
		};

		template <>
		struct Make<CMD::unlock_inventory_slot>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, unsigned char where, unsigned short index)
			{
				Make<single_data_header>::From(wrapper,UNLOCK_INVENTORY_SLOT);
				return wrapper << where << index;
			};
		};

		template <>
		struct Make<CMD::team_invite_timeout>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int who)
			{
				Make<single_data_header>::From(wrapper,TEAM_INVITE_PLAYER_TIMEOUT);
				return wrapper << who;
			};
		};

		template <>
		struct Make<CMD::player_enable_pvp>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gobject * pObj)
			{
				Make<single_data_header>::From(wrapper,PLAYER_ENABLE_PVP);
				return wrapper << pObj->ID.id;
			};
		};

		template <>
		struct Make<CMD::player_disable_pvp>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gobject * pObj)
			{
				Make<single_data_header>::From(wrapper,PLAYER_DISABLE_PVP);
				return wrapper << pObj->ID.id;
			};
		};

		template <>
		struct Make<CMD::player_pvp_cooldown>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int cooldown, int max_cooldown)
			{
				Make<single_data_header>::From(wrapper,PLAYER_PVP_COOLDOWN);
				return wrapper << cooldown << max_cooldown;
			};
		};

		template <>
		struct Make<CMD::cooldown_data>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const void * buf, size_t size)
			{
				Make<single_data_header>::From(wrapper,COOLDOWN_DATA);
				return wrapper.push_back(buf,size);
			};
		};

		template <>
		struct Make<CMD::skill_ability_notify>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int id, int ability)
			{
				Make<single_data_header>::From(wrapper, SKILL_ABILITY_NOTFIY);
				return wrapper << id << ability;
			};
		};

		template <>
		struct Make<CMD::personal_market_available>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				return Make<single_data_header>::From(wrapper, PERSONAL_MARKET_AVAILABLE);
			};
		};

		template <>
		struct Make<CMD::breath_data>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int breath, int breath_capacity)
			{
				Make<single_data_header>::From(wrapper, BREATH_DATA);
				return wrapper << breath << breath_capacity;
			};
		};

		template <>
		struct Make<CMD::player_stop_dive>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				return Make<single_data_header>::From(wrapper, PLAYER_STOP_DIVE);
			};
		};

		template <>
		struct Make<CMD::trade_away_item>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int buyer,short inv_idx,int type, size_t count )
			{
				Make<single_data_header>::From(wrapper, TRADE_AWAY_ITEM);
				return wrapper << inv_idx << type << count << buyer;
			};
		};

		template <>
		struct Make<CMD::player_enable_fashion_mode>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject * pObj, unsigned char is_enable)
			{
				Make<single_data_header>::From(wrapper, PLAYER_ENABLE_FASHION_MODE);
				return wrapper << pObj->ID.id << is_enable;
			};
		};

		template <>
		struct Make<CMD::enable_free_pvp_mode>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, unsigned char is_enable)
			{
				Make<single_data_header>::From(wrapper, ENABLE_FREE_PVP_MODE);
				return wrapper << is_enable;
			}
		};

		template <>
		struct Make<CMD::object_is_invalid>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int id)
			{
				Make<single_data_header>::From(wrapper, OBJECT_IS_INVALID);
				return wrapper << id;
			}
		};

		template <>
		struct Make<CMD::player_enable_effect>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int id, short effect)
			{
				Make<single_data_header>::From(wrapper, PLAYER_ENABLE_EFFECT);
				return wrapper << effect << id;
			}
		};

		template <>
		struct Make<CMD::player_disable_effect>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int id, short effect)
			{
				Make<single_data_header>::From(wrapper, PLAYER_DISABLE_EFFECT);
				return wrapper << effect << id;
			}
		};

		template <>
		struct Make<CMD::enable_resurrect_state>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, float exp_reduce)
			{
				Make<single_data_header>::From(wrapper, ENABLE_RESURRECT_STATE);
				return wrapper << exp_reduce;
			}
		};

		template <>
		struct Make<CMD::set_cooldown>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int index, int time)
			{
				Make<single_data_header>::From(wrapper, SET_COOLDOWN);
				return wrapper << index << time;
			}
		};

		template <>
		struct Make<CMD::change_team_leader>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & old_leader, const XID & new_leader)
			{
				Make<single_data_header>::From(wrapper, CHANGE_TEAM_LEADER);
				return wrapper << old_leader.id << new_leader.id;
			}
		};

		template <>
		struct Make<CMD::kickout_instance>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int tag, char reason, int timeout)
			{
				Make<single_data_header>::From(wrapper, KICKOUT_INSTANCE);
				return wrapper << tag << reason << timeout;
			}
		};

		template <>
		struct Make<CMD::player_cosmetic_begin>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned short inv_index)
			{
				return Make<single_data_header>::From(wrapper, PLAYER_COSMETIC_BEGIN) << inv_index;
			}
		};

		template <>
		struct Make<CMD::player_cosmetic_end>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned short inv_index)
			{
				return Make<single_data_header>::From(wrapper, PLAYER_COSMETIC_END) << inv_index;
			}
		};

		template <>
		struct Make<CMD::cosmetic_success>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & self, unsigned short crc)
			{
				Make<single_data_header>::From(wrapper, COSMETIC_SUCCESS);
				return wrapper << crc << self.id;
			}
		};

		template <>
		struct Make<CMD::object_cast_pos_skill>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & self, const A3DVECTOR & pos, int skill, unsigned short time , unsigned char level)
			{
				Make<single_data_header>::From(wrapper, OBJECT_CAST_POS_SKILL);
				return wrapper << self.id << pos << skill << time <<  level;
			}
		};

		template <>
		struct Make<CMD::change_move_seq>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,unsigned short seq)
			{
				Make<single_data_header>::From(wrapper, CHANGE_MOVE_SEQ);
				return wrapper << seq;
			}
		};

		template <>
		struct Make<CMD::server_config_data>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				Make<single_data_header>::From(wrapper, SERVER_CONFIG_DATA);
				return wrapper << world_manager::GetWorldTag() << world_manager::GetRegionTag() << world_manager::GetPrecinctTag();
			}
		};

		template <>
		struct Make<CMD::player_rush_mode>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, char is_active)
			{
				Make<single_data_header>::From(wrapper, PLAYER_RUSH_MODE );
				return wrapper << is_active;
			}
		};

		template <>
		struct Make<CMD::trashbox_capacity_notify>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, unsigned char where,int cap)
			{
				Make<single_data_header>::From(wrapper, TRASHBOX_CAPACITY_NOTIFY );
				return wrapper << where << cap;
			}
		};

		template <>
		struct Make<CMD::npc_dead_2>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gnpc * pNPC,const XID & killer)
			{
				Make<single_data_header>::From(wrapper,NPC_DEAD_2);
				return wrapper << pNPC->ID.id << killer.id;
			}
		};

		template <>
		struct Make<CMD::produce_null>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int recipe_id)
			{
				Make<single_data_header>::From(wrapper,PRODUCE_NULL);
				return wrapper << recipe_id;
			}
		};

		template <>
		struct Make<CMD::double_exp_time>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int mode ,int end_time)
			{
				Make<single_data_header>::From(wrapper,DOUBLE_EXP_TIME);
				return wrapper << mode << end_time;
			}
		};

		template <>
		struct Make<CMD::available_double_exp_time>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int remain_time)
			{
				Make<single_data_header>::From(wrapper,AVAILABLE_DOUBLE_EXP_TIME);
				return wrapper << remain_time;
			}
		};

		template <>
		struct Make<CMD::active_pvp_combat_state>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gplayer * pPlayer,char is_active)
			{
				Make<single_data_header>::From(wrapper,ACTIVE_PVP_COMBAT_STATE);
				return wrapper << pPlayer->ID.id << is_active;
			}
		};

		template <>
		struct Make<CMD::duel_recv_request>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & target)
			{
				Make<single_data_header>::From(wrapper,DUEL_RECV_REQUEST);
				return wrapper << target.id;
			}
		};

		template <>
		struct Make<CMD::duel_reject_request>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & target,int reason)
			{
				Make<single_data_header>::From(wrapper,DUEL_REJECT_REQUEST);
				return wrapper << target.id << reason;
			}
		};

		template <>
		struct Make<CMD::duel_prepare>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & target,int delay)
			{
				Make<single_data_header>::From(wrapper,DUEL_PREPARE);
				return wrapper << target.id << delay;
			}
		};

		template <>
		struct Make<CMD::duel_cancel>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & target)
			{
				Make<single_data_header>::From(wrapper,DUEL_CANCEL);
				return wrapper << target.id ;
			}
		};

		template <>
		struct Make<CMD::duel_start>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & target)
			{
				Make<single_data_header>::From(wrapper,DUEL_START);
				return wrapper << target.id ;
			}
		};

		template <>
		struct Make<CMD::duel_stop>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & who)
			{
				Make<single_data_header>::From(wrapper,DUEL_STOP);
				return wrapper << who.id;
			}
		};

		template <>
		struct Make<CMD::duel_result>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & id1, const XID & id2, bool result)
			{
				Make<single_data_header>::From(wrapper,DUEL_RESULT);
				return wrapper << id1.id << id2.id << (char)(result?1:0);
			}
		};

		template <>
		struct Make<CMD::player_bind_request>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & who)
			{
				Make<single_data_header>::From(wrapper,PLAYER_BIND_REQUEST);
				return wrapper << who.id;
			}
		};

		template <>
		struct Make<CMD::player_bind_invite>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & who)
			{
				Make<single_data_header>::From(wrapper,PLAYER_BIND_INVITE);
				return wrapper << who.id;
			}
		};

		template <>
		struct Make<CMD::player_bind_request_reply>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & who,int param)
			{
				Make<single_data_header>::From(wrapper,PLAYER_BIND_REQUEST_REPLY);
				return wrapper << who.id << param;
			}
		};

		template <>
		struct Make<CMD::player_bind_invite_reply>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & who,int param)
			{
				Make<single_data_header>::From(wrapper,PLAYER_BIND_INVITE_REPLY);
				return wrapper << who.id << param;
			}
		};

		template <>
		struct Make<CMD::player_bind_start>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & mule, const XID & rider)
			{
				Make<single_data_header>::From(wrapper,PLAYER_BIND_START);
				return wrapper << mule.id << rider.id;
			}
		};

		template <>
		struct Make<CMD::player_bind_stop>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & who)
			{
				Make<single_data_header>::From(wrapper,PLAYER_BIND_STOP);
				return wrapper << who.id;
			}
		};

		template <>
		struct Make<CMD::player_mounting>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & who, int mount_id, char mount_level)
			{
				Make<single_data_header>::From(wrapper,PLAYER_MOUNTING);
				return wrapper << who.id << mount_id << mount_level;
			}
		};

		template <>
		struct Make<CMD::player_equip_detail>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & self, const void * data, size_t size)
			{
				Make<single_data_header>::From(wrapper,PLAYER_EQUIP_DETAIL);
				wrapper << self.id << size;
				return wrapper.push_back(data,size);
			}
		};
		
		template <>
		struct Make<CMD::else_duel_start>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & self)
			{
				Make<single_data_header>::From(wrapper,ELSE_DUEL_START);
				return wrapper << self.id ;
			}
		};

		template <>
		struct Make<CMD::pariah_duration>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int t)
			{
				Make<single_data_header>::From(wrapper,PARIAH_DURATION);
				return wrapper << t;
			}
		};

		template <>
		struct Make<CMD::player_gain_pet>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int index, const void * data, size_t size)
			{
				Make<single_data_header>::From(wrapper,PLAYER_GAIN_PET);
				wrapper << index;
				return wrapper.push_back(data,size);
			}
		};

		template <>
		struct Make<CMD::player_free_pet>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int index, int pet_id)
			{
				Make<single_data_header>::From(wrapper,PLAYER_FREE_PET);
				return wrapper << index << pet_id;
			}
		};

		template <>
		struct Make<CMD::player_summon_pet>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int index, int pet_tid, int pet_id,int life_time)
			{
				Make<single_data_header>::From(wrapper,PLAYER_SUMMON_PET);
				return wrapper << index << pet_tid << pet_id << life_time;
			}
		};

		template <>
		struct Make<CMD::player_recall_pet>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int index, int pet_id)
			{
				Make<single_data_header>::From(wrapper,PLAYER_RECALL_PET);
				return wrapper << index << pet_id;
			}
		};

		template <>
		struct Make<CMD::player_start_pet_op>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int index, int pet_id,int delay, int op)
			{
				Make<single_data_header>::From(wrapper,PLAYER_START_PET_OP);
				return wrapper << index << pet_id << delay << op;
			}
		};

		template <>
		struct Make<CMD::player_stop_pet_op>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				Make<single_data_header>::From(wrapper,PLAYER_STOP_PET_OP);
				return wrapper;
			}
		};

		template <>
		struct Make<CMD::player_pet_recv_exp>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int index, int pet_id,int exp)
			{
				Make<single_data_header>::From(wrapper,PLAYER_PET_RECV_EXP);
				return wrapper << index << pet_id << exp;
			}
		};

		template <>
		struct Make<CMD::player_pet_levelup>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int index, int pet_id,int level,int exp)
			{
				Make<single_data_header>::From(wrapper,PLAYER_PET_LEVELUP);
				return wrapper << index << pet_id << level << exp;
			}
		};

		template <>
		struct Make<CMD::player_pet_room_capacity>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int capacity)
			{
				Make<single_data_header>::From(wrapper,PLAYER_PET_ROOM_CAPACITY);
				return wrapper << capacity;
			}
		};

		template <>
		struct Make<CMD::player_pet_room>
		{
			template <typename WRAPPER,typename PET_DATA>
			inline static WRAPPER & From(WRAPPER & wrapper, PET_DATA ** pData, size_t start, size_t end)
			{
				Make<single_data_header>::From(wrapper,PLAYER_PET_ROOM);
				unsigned short count = 0;
				for(size_t i = start; i < end; i ++)
				{
					if(pData[i-start]) count ++;
				}
				wrapper << count;
				for(size_t i = start; i < end; i ++)
				{
					if(!pData[i-start]) continue;
					wrapper << i;
					wrapper.push_back(pData[i-start],sizeof(PET_DATA));
				}
				return wrapper;
			}
		};

		template <>
		struct Make<CMD::player_pet_honor_point>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int index, int p)
			{
				Make<single_data_header>::From(wrapper,PLAYER_PET_HONOR_POINT);
				return wrapper << index << p;
			}
		};

		template <>
		struct Make<CMD::player_pet_hunger_gauge>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int index, int p)
			{
				Make<single_data_header>::From(wrapper,PLAYER_PET_HUNGER_GAUGE);
				return wrapper << index << p;
			}
		};

		template <>
		struct Make<CMD::enter_battleground>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int role, int battle_id, int end_time)
			{
				Make<single_data_header>::From(wrapper,ENTER_BATTLEGROUND);
				return wrapper << role << battle_id << end_time;
			}
		};

		template <>
		struct Make<CMD::turret_leader_notify>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & self, int leader)
			{
				Make<single_data_header>::From(wrapper,TURRET_LEADER_NOTIFY);
				return wrapper << self.id << leader;
			}
		};

		template <>
		struct Make<CMD::battle_result>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int result)
			{
				Make<single_data_header>::From(wrapper,BATTLE_RESULT);
				return wrapper << result;
			}
		};

		template <>
		struct Make<CMD::battle_score>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int os, int og, int ds, int dg)
			{
				Make<single_data_header>::From(wrapper,BATTLE_SCORE);
				return wrapper << os << og << ds << dg;
			}
		};

		template <>
		struct Make<CMD::pet_dead>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, size_t index)
			{
				Make<single_data_header>::From(wrapper,PET_DEAD);
				return wrapper << index;
			}
		};

		template <>
		struct Make<CMD::pet_revive>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, size_t index, float hp_factor)
			{
				Make<single_data_header>::From(wrapper,PET_REVIVE);
				return wrapper << index << hp_factor;
			}
		};

		template <>
		struct Make<CMD::pet_hp_notify>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, size_t index, float hp_factor, int cur_hp)
			{
				Make<single_data_header>::From(wrapper,PET_HP_NOTIFY);
				return wrapper << index << hp_factor << cur_hp;
			}
		};

		template <>
		struct Make<CMD::pet_ai_state>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, char aggro_state, char stay_state)
			{
				Make<single_data_header>::From(wrapper,PET_AI_STATE);
				return wrapper << aggro_state << stay_state;
			}
		};

		template <>
		struct Make<CMD::refine_result>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int result, int degrade)
			{
				Make<single_data_header>::From(wrapper,REFINE_RESULT);
				return wrapper << result << degrade;
			}
		};

		template <>
		struct Make<CMD::pet_set_cooldown>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int index, int cd_idx, int msec)
			{
				Make<single_data_header>::From(wrapper,PET_SET_COOLDOWN);
				return wrapper << index << cd_idx << msec;
			}
		};

		template <>
		struct Make<CMD::player_change_spouse>
		{               
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gobject * pObj, int id)
			{
				Make<single_data_header>::From(wrapper,PLAYER_CHANGE_SPOUSE);
				return wrapper << pObj->ID.id << id;
			}
		}; 

		template <>                     
		struct Make<CMD::player_wallow_info>
		{                               
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, unsigned char active, unsigned char level, int play_time, int l_time, int h_time,int msg)     
			{
				Make<single_data_header>::From(wrapper,PLAYER_WALLOW_INFO);
				return wrapper << active << level << play_time << l_time << h_time << msg;
			}
		};      
		
		template<>
		struct Make<CMD::player_set_inventory_size>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, unsigned int size)
			{
				Make<single_data_header>::From(wrapper,PLAYER_SET_INVENTORY_SIZE);
				return wrapper << size;
			}
		};

		template<>
		struct Make<CMD::player_cast_rune_skill>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & caster, const XID & target, int skill,unsigned short time, unsigned char level)
			{
				Make<single_data_header>::From(wrapper,PLAYER_CAST_RUNE_SKILL);
				return wrapper << caster.id << target.id << skill << time << level;
			}
		};
		
		template <>
		struct Make<CMD::player_cast_rune_instant_skill>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, gobject * pObj, const XID & target, int skill, unsigned char level)
			{
				Make<single_data_header>::From(wrapper,PLAYER_CAST_RUNE_INSTANT_SKILL);
				return wrapper << pObj->ID.id << target.id << skill << level;
			};
		};
		
		template<>
		struct Make<CMD::common_data_notify>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				Make<single_data_header>::From(wrapper,COMMON_DATA_NOTIFY);
				return wrapper;
			}
			
			template <typename WRAPPER>
			inline static WRAPPER & Add(WRAPPER & wrapper, int key, int value)
			{
				return wrapper << key << value;
			}
		};

		template<>
		struct Make<CMD::common_data_list>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				Make<single_data_header>::From(wrapper,COMMON_DATA_LIST);
				return wrapper;
			}
		};

		template<>
		struct Make<CMD::public_quest_info>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int task_id,int child_task_id,int score,int cls_place, int all_place)
			{
				Make<single_data_header>::From(wrapper,PUBLIC_QUEST_INFO);
				return wrapper << task_id << child_task_id << score << cls_place << all_place;
			}
		};
		
		template<>
		struct Make<CMD::public_quest_ranks>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int task_id,int player_count)
			{
				Make<single_data_header>::From(wrapper,PUBLIC_QUEST_RANKS);
				return wrapper << task_id << player_count;
			}

			template <typename WRAPPER>
			inline static WRAPPER & ClsRanksCount(WRAPPER & wrapper,size_t ranks_size)
			{
				return wrapper << ranks_size;
			}

			template <typename WRAPPER>
			inline static WRAPPER & ClsRanksEntry(WRAPPER & wrapper, int roleid,int race,int score,int rand,int place)
			{
				return wrapper << roleid << race << score << rand << place;
			}
		};

		template<>
		struct Make<CMD::player_set_task_condition>
		{
			template<typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,bool enable,int task_condition,int time)
			{
				Make<single_data_header>::From(wrapper,PLAYER_SET_TASK_CONDITION);
				return wrapper << enable << task_condition << time ;
			}
		};
		
		template<>
		struct Make<CMD::object_invisible>
		{
			template<typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,gobject *pObject,int invisible_degree)
			{
				Make<single_data_header>::From(wrapper,OBJECT_INVISIBLE);
				return wrapper << pObject->ID.id << invisible_degree;
			}
		};
		
		template<>
		struct Make<CMD::player_pvp_mode>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, unsigned char pvp_mode)
			{
				Make<single_data_header>::From(wrapper,PLAYER_PVP_MODE);
				return wrapper << pvp_mode;
			}
		};

		template<>
		struct Make<CMD::player_equip_disabled>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, const XID & xid, int mask)
			{
				Make<single_data_header>::From(wrapper, PLAYER_EQUIP_DISABLED);
				return wrapper << xid.id << mask;
			}
		};
		
		template <>
		struct Make<CMD::player_diplomacy>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int diplomacy)
			{
				Make<single_data_header>::From(wrapper,PLAYER_DIPLOMACY);
				return wrapper << diplomacy;
			}
		};
		
		template <>
		struct Make<CMD::faction_relation_notify>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				return Make<single_data_header>::From(wrapper,FACTION_RELATION_NOTIFY);
			}
		};
		
		template <>
		struct Make<CMD::task_deliver_diplomacy>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int delta, int diplomacy) 
			{
				Make<single_data_header>::From(wrapper,TASK_DELIVER_DIPLOMACY);
				return wrapper << delta << diplomacy;
			}
		};

		template<>
		struct Make<CMD::congregate_request>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, char type, int sponsor, int timeout)
			{
				Make<single_data_header>::From(wrapper,CONGREGATE_REQUEST);
				return wrapper << type << sponsor << timeout;
			}
		};

		template <>
		struct Make<CMD::reject_congregate>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, char type, int id)
			{
				Make<single_data_header>::From(wrapper,REJECT_CONGREGATE);
				return wrapper << type << id; 
			}
		};

		template <>
		struct Make<CMD::congregate_start>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, char type, const XID & who, int time)
			{
				Make<single_data_header>::From(wrapper,CONGREGATE_START);
				return wrapper << type << who.id << time; 
			}
		};
		
		template <>
		struct Make<CMD::cancel_congregate>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, char type, const XID& who)
			{
				Make<single_data_header>::From(wrapper,CANCEL_CONGREGATE);
				return wrapper << type << who.id; 
			}
		};
		
		template <>
		struct Make<CMD::addonrune_array_punch_num_change>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, unsigned char num) 
			{
				Make<single_data_header>::From(wrapper,ADDONRUNE_ARRAY_PUNCH_NUM_CHANGE);
				return wrapper << num;
			}
		};

		template <>
		struct Make<CMD::player_ghost_courage_point>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int ghost_point,int max_ghost,int courage_point,int max_courage)
			{
				Make<single_data_header>::From(wrapper,PLAYER_GHOST_COURAGE_POINT);
				return wrapper << ghost_point << max_ghost << courage_point << max_courage;
			}
		};

		template <>
		struct Make<CMD::self_alignment_notify>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int player_alignment)
			{
				Make<single_data_header>::From(wrapper,SELF_ALIGNMENT_NOTIFY);
				return wrapper << player_alignment;
			}
		};
		
		template <>
		struct Make<CMD::player_alignment_changed>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & player,int player_alignment)
			{
				Make<single_data_header>::From(wrapper,PLAYER_ALIGNMENT_CHANGED);
				return wrapper << player.id << player_alignment;
			}
		};

		template <>
		struct Make<CMD::forbid_be_selected>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int id, char forbid)
			{
				Make<single_data_header>::From(wrapper,FORBID_BE_SELECTED);
				return wrapper << id << forbid;
				return wrapper;
			}
		};

		template <>
		struct Make<CMD::set_player_limit>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int index, char b)
			{
				Make<single_data_header>::From(wrapper,SET_PLAYER_LIMIT);
				return wrapper << index << b;
			}
		};

		template<>
		struct Make<CMD::player_knockback>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int id, const A3DVECTOR & pos, int time) 
			{
				Make<single_data_header>::From(wrapper,PLAYER_KNOCKBACK);
				return wrapper << id << pos << time;
			}
		};
		
		template <>
		struct Make<CMD::produce2_item_info>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int stime, const item_data & data, unsigned short crc)
			{
				Make<single_data_header>::From(wrapper,PRODUCE2_ITEM_INFO);
				wrapper << stime;
				wrapper << data.type << data.proc_type;
				wrapper << data.count << crc << (unsigned short)(data.content_length);
				wrapper.push_back(data.item_content,data.content_length);
				return wrapper;
			}
		};

		template<>
		struct Make<CMD::query_touch_point>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int64_t income, int64_t remain, int retcode)
			{
				Make<single_data_header>::From(wrapper,QUERY_TOUCH_POINT);
				wrapper << income;
				wrapper << remain;
				wrapper << retcode;
				return wrapper;
			}

		};

		template<>
		struct Make<CMD::cost_touch_point>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int64_t income, int64_t remain, 
					unsigned int cost, unsigned int index, unsigned int lots, int retcode)	
			{
				Make<single_data_header>::From(wrapper, COST_TOUCH_POINT);
				wrapper << income;
				wrapper << remain;
				wrapper << cost;
				wrapper << index;
				wrapper << lots;
				wrapper << retcode;
				return wrapper;
			}
		};	
		
		template<>
		struct Make<CMD::query_addup_money>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int64_t addupmoney)
			{
				Make<single_data_header>::From(wrapper,QUERY_ADDUP_MONEY);
				wrapper << addupmoney;
				return wrapper;
			}

		};
		
		template <>
		struct Make<CMD::enchant_end>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				return Make<single_data_header>::From(wrapper,ENCHANT_END);
			}
		};
		
		template <>
		struct Make<CMD::enchant_upgrade_end>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				return Make<single_data_header>::From(wrapper,ENCHANT_UPGRADE_END);
			}
		};
		
		template<>
		struct Make<CMD::query_title>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int roleid,int count,int ecount,
					const void * data, size_t data_size,const void* edata, size_t edata_size)
			{
				Make<single_data_header>::From(wrapper,QUERY_TITLE);
				wrapper << roleid;
				wrapper << count;
				wrapper << ecount;
				if(data_size) wrapper.push_back(data, data_size);
				if(edata_size) wrapper.push_back(edata, edata_size);

				return wrapper;
			}

		};

		template<>
		struct Make<CMD::change_title>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int roleid,unsigned short titleid)
			{
				Make<single_data_header>::From(wrapper,CHANGE_TITLE);
				wrapper << roleid;
				wrapper << titleid;

				return wrapper;
			}

		};

		template<>
		struct Make<CMD::notify_title_modify>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, unsigned short titleid,int expiretime,char flag)
			{
				Make<single_data_header>::From(wrapper,NOTIFY_TITLE_MODIFY);
				wrapper << titleid;
				wrapper << expiretime;
				wrapper << flag;

				return wrapper;
			}

		};

		template<>
		struct Make<CMD::change_bodysize>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,const XID & player,bool isChange,float ratio)
			{
				Make<single_data_header>::From(wrapper,CHANGE_BODYSIZE);
				wrapper << player.id;
				wrapper << isChange;
				wrapper << ratio;
				return wrapper;
			}
		};

		template<>
		struct Make<CMD::modify_cooldown>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int type,int skill_id,int msec)
			{
				Make<single_data_header>::From(wrapper,MODIFY_COOLDOWN);
				wrapper << type;
				wrapper << skill_id;
				wrapper << msec;
				return wrapper;
			}
		};
		
		template <>
		struct Make<CMD::pet_property>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int index,const struct extend_prop & prop)
			{
				Make<single_data_header>::From(wrapper,PET_PROPERTY);
				return wrapper << index << prop;
			}
		};
		
		template <>
		struct Make<CMD::player_summon_plant_pet>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int plant_tid, int plant_id, int life_time)
			{
				Make<single_data_header>::From(wrapper,PLAYER_SUMMON_PLANT_PET);
				return wrapper << plant_tid << plant_id << life_time;
			}
		};
		
		template <>
		struct Make<CMD::plant_pet_disappear>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int id, char reason)
			{
				Make<single_data_header>::From(wrapper,PLANT_PET_DISAPPEAR);
				return wrapper << id << reason;
			}
		};
		
		template <>
		struct Make<CMD::plant_pet_hp_notify>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int id, float hp_factor, int cur_hp, float mp_factor, int cur_mp)
			{
				Make<single_data_header>::From(wrapper,PLANT_PET_HP_NOTIFY);
				return wrapper << id << hp_factor << cur_hp << mp_factor << cur_mp;
			}
		};
		
		template<>
		struct Make<CMD::use_giftcard_result>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int retcode)
			{
				Make<single_data_header>::From(wrapper,USE_GIFTCARD_RESULT);
				return wrapper << retcode;
			}
		};

		template<>
		struct Make<CMD::player_apply_trick_battle>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,int retcode)
			{
				Make<single_data_header>::From(wrapper,PLAYER_APPLY_TRICK_BATTLE);
				return wrapper << retcode;
			}
		};

		template<>
		struct Make<CMD::player_prepare_trick_battle>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				Make<single_data_header>::From(wrapper,PLAYER_PREPARE_TRICK_BATTLE);
				return wrapper;
			}
		};

		template<>
		struct Make<CMD::trickbattle_personal_score>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper,size_t count)
			{
				Make<single_data_header>::From(wrapper,TRICKBATTLE_PERSONAL_SCORE);
				return wrapper << count; 
			}
			
			template <typename WRAPPER>
			inline static WRAPPER & Add(WRAPPER & wrapper,int roleid,int kill_count,int infect_count,int state)
			{
				return wrapper << roleid << kill_count << infect_count << state;
			}
		
		};

		template <>
		struct Make<CMD::enter_trickbattle>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper, int role, int battle_id, int end_time)
			{
				Make<single_data_header>::From(wrapper,ENTER_TRICKBATTLE);
				return wrapper << role << battle_id << end_time;
			}
		};

		template <>
		struct Make<CMD::trickbattle_result>
		{
			template <typename WRAPPER>
			inline static WRAPPER &From(WRAPPER &wrapper,int battle_result)
			{
				Make<single_data_header>::From(wrapper,TRICKBATTLE_RESULT);
				return wrapper << battle_result;
			}
		};

		template <>
		struct Make<CMD::battle_faction_change>
		{
			template <typename WRAPPER>
			inline static WRAPPER &From(WRAPPER &wrapper,int roleid,int old_faction,int new_faction)
			{
				Make<single_data_header>::From(wrapper,BATTLE_FACTION_CHANGE);
				return wrapper << roleid << old_faction << new_faction;
			}
		};

		template<>
		struct Make<CMD::trickbattle_survivor_pos>
		{
			template <typename WRAPPER>
			inline static WRAPPER & From(WRAPPER & wrapper)
			{
				Make<single_data_header>::From(wrapper,TRICKBATTLE_SURVIVOR_POS);
				return wrapper;
			}
		};

        template<>
        struct Make<CMD::calc_network_delay>
        {
            template <typename WRAPPER>
            inline static WRAPPER & From(WRAPPER & wrapper, int timestamp)
            {
                Make<single_data_header>::From(wrapper,CALC_NETWORK_DELAY);
                return wrapper << timestamp;
            }
        };

        template<>
        struct Make<CMD::pray_distance_change>
        {
            template <typename WRAPPER>
            inline static WRAPPER & From(WRAPPER & wrapper, float pd)
            {
                Make<single_data_header>::From(wrapper,PRAY_DISTANCE_CHANGE);
                return wrapper << pd;
            }
        };

	};
};

#endif
