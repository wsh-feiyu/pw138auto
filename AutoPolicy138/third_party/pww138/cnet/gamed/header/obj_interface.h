#ifndef __ONLINEGAME_GS_OBJECT_INTERFACE_H__
#define __ONLINEGAME_GS_OBJECT_INTERFACE_H__

#include "property.h"
#include "attack.h"

class gactive_imp;
class filter;
class world;
struct pet_data;
namespace GNET { class SkillWrapper; }
namespace GDB { struct itemdata;}
class object_interface
{
	gactive_imp * _imp;
public: 
	object_interface():_imp(0)
	{}

	object_interface(gactive_imp * imp):_imp(imp)
	{}

	void Attach(gactive_imp * imp)
	{
		_imp = imp;
	}
	gactive_imp * GetImpl() { return _imp;}
public:
	void BeHurt(const XID & who,const attacker_info_t & info, int damage,char attacker_mode = 0);
	void BeHurt(const XID & who,const attacker_info_t & info, int damage,bool invader, char attacker_mode = 0);
	void SendHurtMsgToSelf(const XID & attacker, int damage, bool invader, char attack_mode,int mafia_id);
	void Heal(const XID & healer,size_t life);
	void Heal(size_t life);
	void HealBySkill(const XID & healer,size_t life);
	void HealBySkill(size_t life);
	void HealByPotion(size_t life);
	void InjectMana(int mana);
	bool DrainMana(int mana);
	void DecHP(int hp);
	void DecSkillPoint(int sp);
	bool SessionOnAttacked(int session_id);
	bool DecGp(int gp);
	bool DecCp(int cp);
	void ModifyCp(int cp);
	void SetATDefenseState(char state);

	//飞行相关
	int SpendFlyTime(int tick);
	int GetFlyTime();	//取得可以使用的剩余飞行时间
	void TakeOff();	//起飞
	void Landing(); //降落
	bool IsPlayerClass();

	//玩家所处的地形
	bool IsOnGround();
	bool IsInAir();
	bool IsInWater();
	bool IsMountMode();

	//玩家限制
	void SetNoChangeSelect(bool);

public:
	//filter 相关
	void AddFilter(filter*);
	void RemoveFilter(int filter_id);
	void ClearSpecFilter(int mask);
	int ClearSpecFilter(int mask, int probability/*概率判定*/, int count/*删除个数*/);
	filter *GetSpecFilter(int filter_id);
public:
	class MsgAdjust
	{
	public:
		virtual void AdjustAttack(attack_msg & attack) {}
	};

	int GenerateDamage();
	int GenerateMagicDamage();

	int GenerateDamage(int scale_enhance, int point_enhance);
	int GenerateMagicDamage(int scale_enhance, int point_enhance);


	int GenerateDamageWithoutRune();
	int GenerateMagicDamageWithoutRune();

	int GenerateDamageWithoutRune(int scale_enhance, int point_enhance);
	int GenerateMagicDamageWithoutRune(int scale_enhance, int point_enhance);

	//攻击
	bool UseProjectile(size_t count);
	bool CanAttack(const XID & target,bool checkweapon);	//是否可以进行物理攻击
	void SetRetortState();			//设置下次攻击为反震攻击，一次有效
	bool GetRetortState();                  //测试下次攻击是否为反震，以避免错误的TranslateSendAttack
	void SetAuraAttackState();		//设置下次攻击为光环攻击，一次有效
	bool GetAuraAttackState();		//测试下次攻击为反震，以避免错误的TranslateSendAttack
	void SetReboundState();			//设置下次攻击为反弹，一次有效
	void Attack(const XID & target, attack_msg & attack,int use_projectile);
	void RegionAttack1(const A3DVECTOR& pos, float radius,attack_msg & attack,int use_projectile);		//球
	void RegionAttack2(const A3DVECTOR& pos, float radius,attack_msg & attack,int use_projectile);		//柱
	void RegionAttack3(const A3DVECTOR& pos, float cos_half_angle,attack_msg & attack,int use_projectile);	//椎
	void MultiAttack(const XID * target,size_t size, attack_msg & attack,int use_projectile);
	void MultiAttack(const XID * target,size_t size, attack_msg & attack,MsgAdjust & adj,int use_projectile);
	
	//技能
	void Enchant(const XID & target, enchant_msg & msg);
	void EnchantZombie(const XID & target, enchant_msg & msg);

	void TransferPetEgg(const XID & target, int pet_egg_id);

	void RegionEnchant1(const A3DVECTOR& pos, float radius,enchant_msg & msg);		//球
	void RegionEnchant2(const A3DVECTOR& pos, float radius,enchant_msg & msg );		//柱
	void RegionEnchant3(const A3DVECTOR& pos, float cos_half_angle,enchant_msg & msg );	//椎
	void MultiEnchant(const XID * target,size_t size, enchant_msg & msg);
	void TeamEnchant(enchant_msg & msg,bool exclude_self);

	void EnterCombatState();

	//复活
	bool Resurrect(float exp_reduce); //0.0 ~ 1.0
	bool Resurrect(float exp_reduce,int ratio);//可以回血的复活,cy
	void SendHealMsg(const XID & target, int hp);		//给某个对象加血
	void Reclaim();					//死亡后消失

	//查询 
	bool IsPet();
	bool IsDead();
	bool IsMember(const XID & member);
	bool IsInTeam();
	bool IsTeamLeader();
	int  GetClass();
	int  GetFaction();
	int  GetEnemyFaction();
	bool IsMafiaMember();
	int  GetMafiaID();
	const A3DVECTOR & GetPos();
	const XID & GetSelfID();
	float GetBodySize();
	int QueryObject(const XID & who, A3DVECTOR & pos, float & body_size); 	//0 不存在 1: 正常 2: 死亡
	bool CheckGMPrivilege();
	bool IsPVPEnable();	//是否开启了PK开关
	int GetInvaderState();	//取得红粉白名的状态
	int GetPetEggID();
	int GetInvisibleDegree();
	int GetAntiInvisibleDegree();
	const XID & GetCurTargetID();
	const XID & GetLeaderID();
	void NotifyTeleportPos(const A3DVECTOR &pos);	
	bool RushToTarget(const A3DVECTOR &target);	
	bool QueryTargetHp(const XID & who, int &hp,int &maxhp);
	void SetCommonCoolDown(unsigned short i,int ms);
	bool TestCommonCoolDown(unsigned short i);
	//给客户端操作
	void SendClientMsgSkillCasting(const XID &target, int skill, unsigned short time,unsigned char level);
	void SendClientMsgRuneSkillCasting(const XID &target, int skill, unsigned short time,unsigned char level);
	void SendClientMsgSkillInterrupted(char reason);
	void SendClientMsgSkillPerform();
	void SendClientNotifyRoot(unsigned char type);	//广播行为
	void SendClientDispelRoot(unsigned char type);	//只发送给个人
	void SendClientCurSpeed();		//发送速度给客户端
	void SendClientEnchantResult(const XID & caster, int skill, char level, bool invader,int at_state);
	void SendClientInstantSkill(const XID & target, int skill, unsigned char level);
	void SendClientRuneInstantSkill(const XID & target, int skill, unsigned char level);
	void SendClientSkillAbility(int id, int ability);
	void SendClientCastPosSkill(const A3DVECTOR & pos, int skill,unsigned short time, unsigned char level);
	void SendClientRushMode(unsigned char is_active);
	void SendClientAttackData();
	void SendClientDefenseData();
	void SendClientMsgFlySwordTime(int time);
	void SendClientDuelStart(const XID & target);
	void SendClientDuelStop(const XID & target);

public:
	//表面状态操作
	void IncVisibleState(unsigned short state);
	void DecVisibleState(unsigned short state);
	void ClearVisibleState(unsigned short state);

	void InsertTeamVisibleState(unsigned short state);
	void RemoveTeamVisibleState(unsigned short state);
	void InsertTeamVisibleState(unsigned short state, int param);
	void ModifyTeamVisibleState(unsigned short state, int param);

	//设置变身标志	
	void ChangeShape(int shape);
	int GetShape();

	void LockEquipment(bool is_lock);
	void BindToGound(bool is_bind);

	//策略状态操作
	//void SetIdleMode(bool sleep,bool stun);	//让对象处于震晕或者睡眠状态
	//void SetSealMode(bool silent,bool root);//让对象处于定身或者无法攻击状态 

	void GetIdleMode(bool & sleep, bool & stun);
	//void GetSealMode(bool & silent, bool & root);

	void IncIdleSealMode(unsigned char mode);
	void DecIdleSealMode(unsigned char mode);
	
	bool IsAggressive();
	void SetAggressive(bool isActive = true);

	void DuelStart(const XID & target);
	void DuelStop();
	
	//在自己的仇恨列表中添加一定仇恨
	void AddAggro(const XID & attacker , int rage);
	void AddAggroToEnemy(const XID & helper, int rage);
	void RemoveAggro(const XID & who);
	void RemoveAggro(const XID & who, int rage);
	
	void BeTaunted(const XID & who,int aggro);

	void AddPlayerEffect(short effect);
	void RemovePlayerEffect(short effect);


	//取得免疫哪部分内容
	int GetImmuneMask();
	void SetImmuneMask(int mask);		//为1的位是要设置免疫的属性
	void ClearImmuneMask(int mask);		//为1的位是要清除的免疫属性

	//怒气相关
	void ModifyAP(int ap);

	void ActiveMountState(int mount_id, int mount_lvl);
	void DeactiveMountState();

	void ResurrectPet();


	void Disappear();
	void Die();

	bool TestTrashBoxPassword(const char * passwd, size_t size);
public:
	//增强属性
	void EnhanceHPGen(int hpgen);		//无需调用更新函数
	void ImpairHPGen(int hpgen);		//无需调用更新函数

	void EnhanceScaleHPGen(int hpgen);
	void ImpairScaleHPGen(int hpgen);

	void EnhanceScaleMPGen(int mpgen);
	void ImpairScaleMPGen(int mpgen);

	void EnhanceMPGen(int mpgen);		//无需调用更新函数
	void ImpairMPGen(int mpgen);		//无需调用更新函数

	void EnhanceMaxHP(int hp);		//无需调用更新函数
	void ImpairMaxHP(int hp);		//无需调用更新函数

	void EnhanceMaxMP(int mp);		//无需调用更新函数
	void ImpairMaxMP(int mp);		//无需调用更新函数

	void EnhanceScaleMaxHP(int hp);		//无需调用更新函数
	void ImpairScaleMaxHP(int hp);		//无需调用更新函数

	void EnhanceScaleMaxMP(int mp);		//无需调用更新函数
	void ImpairScaleMaxMP(int mp);		//无需调用更新函数

	void EnhanceDefense(int def);
	void ImpairDefense(int def);
	void EnhanceScaleDefense(int def);
	void ImpairScaleDefense(int def);

	void EnhanceArmor(int ac);
	void ImpairArmor(int ac);
	void EnhanceScaleArmor(int ac);
	void ImpairScaleArmor(int ac);

	void EnhanceResistance(size_t cls, int res);	 //cls = [0,4]
	void ImpairResistance(size_t cls, int res);

	void EnhanceScaleResistance(size_t cls, int res);	 //cls = [0,4]
	void ImpairScaleResistance(size_t cls, int res);

	void EnhanceScaleDamage(int dmg);
	void ImpairScaleDamage(int dmg);

	void EnhanceScaleMagicDamage(int dmg);
	void ImpairScaleMagicDamage(int dmg);

	void EnhanceSpeed0(float speedup);
	void ImpairSpeed0(float speedup);

	void EnhanceOverrideSpeed(float speedup);
	void ImpairOverrideSpeed(float speedup);

	void EnhanceSpeed(int speedup);
	void ImpairSpeed(int speedup);

	void EnhanceSwimSpeed(int speedup);
	void ImpairSwimSpeed(int speedup);

	void EnhanceFlySpeed(float speedup);
	void ImpairFlySpeed(float speedup);

	void EnhanceMountSpeed(int speedup);
	void ImpairMountSpeed(int speedup);

	void EnhanceAttackSpeed(int speedup);
	void ImpairAttackSpeed(int speedup);
	
	void EnhanceScaleAttackSpeed(int speedup);
	void ImpairScaleAttackSpeed(int speedup);

	void EnhanceScaleAttack(int attack);
	void ImpairScaleAttack(int attack);

	void EnhanceBreathCapacity(int value);
	void ImpairBreathCapacity(int value);

	void EnhanceAttackRange(float range);
	void ImpairAttackRange(float range);

	void EnableEndlessBreath(bool bVal);
	void InjectBreath(int value);
	void AdjustBreathDecPoint(int offset);

	void EnhanceCrit(int val);
	void ImpairCrit(int val);

	void EnhanceHealBySkill(int val);
	void ImpairHealBySkill(int val);

	void EnhanceHealByPotion(int val);
	void ImpairHealByPotion(int val);

	//增加减少状态闪避概率
	void EnhanceDebuffDodge(int val);
	void ImpairDebuffDodge(int val);
	
	//增加减少攻击等级/防御等级
	void EnhanceAttackDegree(int val);
	void EnhanceDefendDegree(int val);
	void ImpairAttackDegree(int val);
	void ImpairDefendDegree(int val);

	//属性的重新计算
	void UpdateDefenseData();
	void UpdateAttackData();
	void UpdateMagicData();	//包含魔法防御
	void UpdateSpeedData();
	void UpdateHPMPGen();

	void SetInvincibleFilter(bool is_vin, int timeout,bool immune);
	void SetInsulateFilter(bool is_vin,int timeout);
//冷却
	bool TestCoolDown(unsigned short id);
	void SetCoolDown(unsigned short id, int ms);

	void ReturnToTown();
	bool CanReturnToTown();

	void ReturnWaypoint(int point);
	bool CheckWaypoint(int point_index, int & point_domain);

	bool SkillMove(const A3DVECTOR & pos);
	void BreakCurAction();

	int CalcPhysicDamage(int raw_damage, int attacker_level, int armor_pierce);
	int CalcMagicDamage(int dmg_class, int raw_damage, int attacker_level, int magic_pierce);

	float CalcLevelDamagePunish(int atk_level , int def_level);
	int CalcPenetrationEnhanceDamage(int atk_level, int penetration, int raw_damage);

	bool IsGMInvisible();
	void SetGMInvisible();
	void ClearGMInvisible();
	void SetGMInvisibleFilter(bool is_invisible, int time, int mask);
	void SetTaskCondition(int task_condition,int timeout);
	void ClearTaskCondition(int task_condition);
	bool IsInvisible();
	void SetInvisible(int invisible_degree);
	void ClearInvisible();
	void SetInvisibleFilter(bool in_invisible,int time,int mana_per_sec,int invisible_degree,int slowdown);
	void SetInvisibleFilter2(int time,int man_per_sec,int invisible_degree,int slowdown);
	void IncAntiInvisiblePassive(int val);
	void DecAntiInvisiblePassive(int val);
	void IncAntiInvisibleActive(int val);
	void DecAntiInvisibleActive(int val);
	void IncInvisiblePassive(int val);
	void DecInvisiblePassive(int val);
	void IncInvisibleActive(int val);
	void DecInvisibleActive(int val);
	bool IsCombatState();
	bool IsFilterExist(int id);
	int GetWorldTag();	
	void EnhancePenetration(int val);
	void ImpairPenetration(int val);
	int GetPenetration();
	int GetGp();	
	int GetCp();	
	
	void EnhanceCritDamage(int val);
	void ImpairCritDamage(int val);
	
public:
	//物品
	int TakeOutItem(int item_id);			//去掉一个物品
	bool CheckItem(int item_id,size_t count);	//检查是否存在某种物品
	bool CheckItem(int inv_index, int item_id, size_t count); //检查制定位置是否存在某种物品
	bool IsInventoryFull();
	size_t GetMoney();
	void DecMoney(size_t money);
	size_t GetInventorySize();
	size_t QueryItemPrice(int inv_index,int item_id);
	size_t QueryItemPrice(int item_id);

	int GetLinkIndex();
	int GetLinkSID();
	int GetInventoryDetail(GDB::itemdata * list, size_t size);
	int GetTrashBoxDetail(GDB::itemdata * list, size_t size);
	int GetTrashBox2Detail(GDB::itemdata * list, size_t size);
	int GetTrashBox3Detail(GDB::itemdata * list, size_t size);
	int GetEquipmentDetail(GDB::itemdata * list, size_t size);
	size_t GetEquipmentSize();
	size_t GetTrashBoxCapacity();
	size_t GetTrashBox2Capacity();
	size_t GetTrashBox3Capacity();
	size_t GetTrashBoxMoney();
	bool IsTrashBoxModified();
	bool IsEquipmentModified();
	int TradeLockPlayer(int get_mask,int put_mask);
	int TradeUnLockPlayer();
	int GetDBTimeStamp();
	int InceaseDBTimeStamp();

	int GetCityOwner(int city_id);
	
	void KnockBack(const XID & performer,const A3DVECTOR & performer_pos,float distance,int time=0/*毫秒*/);
	void LongJumpToSpouse();
	void Comehere(const XID& performer,const A3DVECTOR &performer_pos,int move,bool sendback);
	bool ForceComehere(const A3DVECTOR &source);
	bool ForceTrans(const A3DVECTOR &destpos);
	bool SetInvinciblenchantable(bool is_vin,int timeout);
	void ForceTakeoff();
	char GetForceAttack();
	void SendTeamHealMsg(int hp,float radius);
	void EquipDisabled(int mask, bool disable);
	void ForbidBeSelected(bool forbid);
	void ForceSelectTarget(const XID & target);
	void DenyAttackCmd();
	void AllowAttackCmd();
	void SetNoMount(bool b);
	void SetNoBind(bool b);
	void SetNoFly(bool b);
	int GetBroadcastPlayerListSize(const A3DVECTOR& pos,float radius);
	void KnockUp(float distance,int time=0/*毫秒*/);
	void ChangeBodySize(bool isChange,float ratio);
	void SendReduceCDMsg(const XID & target,int skill_id,int msec);
	void TransferSpecFilters(int filter_mask, const XID & target, int count,int period);	
	void AbsorbSpecFilters(int filter_mask, const XID & target, int count,int period);	
	bool SummonPet2(int pet_egg_id, int skill_level, int life_time);
	bool SummonPlantPet(int pet_egg_id, int skill_level, int life_time, const XID & target, char force_attack);
	bool PetSacrifice();
	bool PlantSuicide(float distance, const XID & target, char force_attack);
	void DrainLeaderHPMP(const XID & attacker, int hp, int mp);
	void ExchangeHP(const XID& performer,int hp_ratio,int max_ratio);
public:
	//造一个小弟
	struct minor_param
	{
		int mob_id;		//模板ID是多少
		int vis_id;		//可见id，如果为0此值无效
		int remain_time;	//0 表示永久 否则表示存留的秒数
		int policy_classid;	//不能随意填写， 很重要默认填写0
		int policy_aggro;	//不能随意填写， 很重要默认填写0
		float exp_factor;	//经验值因子
		float sp_factor;	//sp 因子
		float drop_rate;	//掉落率修正
		float money_scale;	//掉落金钱修正
		XID spec_leader_id;	//指定的leader是谁 
		bool parent_is_leader;	//调用者就是leader 此时 spec_leader_id 无效
		bool use_parent_faction;//使用调用者的阵营信息，否则使用默认数据
		//bool die_with_leader;	//leader 死亡或消失则自己也消失
		char die_with_who;//mask, 0x01是随leader死亡，0x02是随target死亡
		XID target_id;
		int path_id;
		unsigned char mob_name_size;	//非0则用名称
		char mob_name[18];
	};

	struct mine_param
	{
		int mine_id;		//模板ID是多少
		int remain_time;	//0 表示永久 否则表示存留的秒数
	};

	//以下三个函数返回npc的id(注意是负值)，如失败返回-1
	int CreateMinors(const A3DVECTOR & pos ,const minor_param & p);//在指定位置创建小弟
	int CreateMinors(const minor_param & p,float radius = 6.0f);	//在附近随机的位置创建小弟
	int CreateMinors(const minor_param & p, const XID & target, float radius = 6.0f);	//在目标附近随机的位置创建小弟
	//以下函数成功返回0，失败返回-1
	int CreateMine(const A3DVECTOR & pos , const mine_param & p);	//在制定位置创建矿物
	int CreateMine(const mine_param & p, const XID & target, float radius = 6.0f);	//在目标附近随机位置创建矿物
	//在target一定距离位置随机产生count只怪物
	void SummonMonster(int mob_id,int count,int life,int die_with_who,const XID & target,float target_distance);

	struct  pet_param
	{
		int mob_id;		//从哪一种模板里创建出来
		int vis_id;		//可见id
		float body_size;	//体型
		int exp;
		int sp;
		char use_pet_name;
		unsigned char pet_name_size;
		char pet_name[18];
	};
	struct  npc_param
	{
		int npc_id;		//模板ID是多少
		int remain_time;	//0 表示永久 否则表示存留的秒数
		int cid;		//-1 表示无用
		int policy_classid;	//不能随意填写， 很重要默认填写0
		int home_tid;		//如果是家园NPC，这里填写对应的地块号 如果没有则添入0
	};
	
//	bool CreatePet(const A3DVECTOR & pos, const pet_param & p, XID & id);
	bool CreatePet(const A3DVECTOR & pos, char inhabit_mode,const pet_data * pData , unsigned char pet_stamp, int honor_level, XID & id, char aggro_state, char stay_state);
	bool CreatePet2(const A3DVECTOR & pos,char inhabit_mode,const pet_data * pData ,unsigned char pet_stamp,int honor_level, XID & id,char aggro_state, char stay_state, int skill_level, extend_prop * pProp=NULL);

	static void CreateMob(world * pPlane,const A3DVECTOR & pos ,const minor_param & p);//创建一个怪物 非小弟
	static bool CreateNPC(world * pPlane,const A3DVECTOR & pos ,unsigned char dir,const npc_param & p, XID & npc_id);//创建一个NPC
	int CreateNPC(const npc_param & p, const XID & target, float radius = 6.0f);	//在目标附近随机位置召唤npc
	bool IsEquipWing();

public:
	//取得基本参数
	const basic_prop & 		GetBasicProp();
	const extend_prop & 		GetExtendProp();
	const enhanced_param & 		GetEnhancedParam();
	const scale_enhanced_param & 	GetScaleEnhanecdParam();
	const item_prop &		GetCurWeapon();
	GNET::SkillWrapper &		GetSkillWrapper();
	int GetDefendDegree();
	int GetAttackDegree();
};
#endif

