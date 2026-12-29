#ifndef __ONLINEGAME_GS_OBJECT_INTERFACE_H__
#define __ONLINEGAME_GS_OBJECT_INTERFACE_H__

#include "property.h"
#include "attack.h"

class gactive_imp;
class filter;
class world;
struct pet_data;
namespace GNET { class SkillWrapper; }
namespace GDB { struct itemdata; struct shoplog; struct pet; struct petcorral; }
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
	void SendHurtMsgToSelf(const XID & attacker, int damage, bool invader, char attack_mode);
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
	bool ActionOnAttacked(int action_id);

	void SetATDefenseState(char state);

	//·ÉĞĞÏà¹Ø
	int SpendFlyTime(int tick);
	int GetFlyTime();	//È¡µÃ¿ÉÒÔÊ¹ÓÃµÄÊ£Óà·ÉĞĞÊ±¼ä
	void TakeOff();	//Æğ·É
	void Landing(); //½µÂä
	bool IsPlayerClass();

	//Íæ¼ÒËùÔÚÎ»ÖÃ
	bool IsOnGround();
	bool IsInAir();
	bool IsInWater();
	bool IsMountMode();
	bool IsInSanctuary(const A3DVECTOR & pos);

	void Say(const char * msg);

	//Íæ¼ÒÏŞÖÆ
	void SetNoFly(bool b);
	void SetNoChangeSelect(bool b);
	void SetNoMount(bool b);
	void SetNoBind(bool b);
	void SetNoAmulet(bool b);
	void SetNoLongJump(bool b);
	void SetNoSpeedUp(bool b);
	void SetNoInvisible(bool b);

    bool GetNoInvisible();

	void DenyAttackCmd();
	void AllowAttackCmd();
	void DenyElfSkillCmd();
	void AllowElfSkillCmd();
	void DenyUseItemCmd();
	void AllowUseItemCmd();
	void DenyNormalAttackCmd();
	void AllowNormalAttackCmd();
	void DenyPetCmd();
	void AllowPetCmd();
public:
	//filter Ïà¹Ø
	void AddFilter(filter*);
	void RemoveFilter(int filter_id);
	void ClearSpecFilter(int mask);
	bool IsFilterExist(int id);
	int  QueryFilter(int filterid,int index);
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

	int GenerateEquipDamage();
	int GenerateEquipMagicDamage();
	//¹¥»÷
	bool UseProjectile(size_t count);
	bool CanAttack(const XID & target);	//ÊÇ·ñ¿ÉÒÔ½øĞĞÎïÀí¹¥»÷
	void SetRetortState();			//ÉèÖÃÏÂ´Î¹¥»÷Îª·´Õğ¹¥»÷£¬Ò»´ÎÓĞĞ§
	bool GetRetortState();                  //²âÊÔÏÂ´Î¹¥»÷ÊÇ·ñÎª·´Õğ£¬ÒÔ±ÜÃâ´íÎóµÄTranslateSendAttack
	void SetAuraAttackState();		//ÉèÖÃÏÂ´Î¹¥»÷Îª¹â»·¹¥»÷£¬Ò»´ÎÓĞĞ§
	bool GetAuraAttackState();		//²âÊÔÏÂ´Î¹¥»÷Îª·´Õğ£¬ÒÔ±ÜÃâ´íÎóµÄTranslateSendAttack
	void SetReboundState();			//ÉèÖÃÏÂ´Î¹¥»÷Îª·´µ¯¹¥»÷£¬Ò»´ÎÓĞĞ§
	void SetBeatBackState();		//ÉèÖÃÏÂ´Î¹¥»÷Îª·´»÷¹¥»÷£¬Ò»´ÎÓĞĞ§
	void Attack(const XID & target, attack_msg & attack,int use_projectile);
	void RegionAttack1(const A3DVECTOR& pos, float radius,attack_msg & attack,int use_projectile,const XID& target);		//Çò
	void RegionAttack2(const A3DVECTOR& pos, float radius,attack_msg & attack,int use_projectile);		//Öù
	void RegionAttack3(const A3DVECTOR& pos, float cos_half_angle,attack_msg & attack,int use_projectile);	//×µ
	void MultiAttack(const XID * target,size_t size, attack_msg & attack,int use_projectile);
	void MultiAttack(const XID * target,size_t size, attack_msg & attack,MsgAdjust & adj,int use_projectile);
	void DelayAttack(const XID & target, attack_msg & attack,int use_projectile, size_t delay_tick);//½öÔÚ»÷ÖĞĞ§¹ûÖĞÊ¹ÓÃÁË
	void SendAttack(const XID * target, attack_msg & attack);
	
	//¼¼ÄÜ
	void Enchant(const XID & target, enchant_msg & msg);
	void EnchantZombie(const XID & target, enchant_msg & msg);

	void TransferPetEgg(const XID & target, int pet_egg_id);

	void RegionEnchant1(const A3DVECTOR& pos, float radius,enchant_msg & msg, const XID& target);		//Çò
	void RegionEnchant2(const A3DVECTOR& pos, float radius,enchant_msg & msg );		//Öù
	void RegionEnchant3(const A3DVECTOR& pos, float cos_half_angle,enchant_msg & msg );	//×µ
	void MultiEnchant(const XID * target,size_t size, enchant_msg & msg);
	void TeamEnchant(enchant_msg & msg,bool exclude_self);
	void DelayEnchant(const XID & target, enchant_msg & msg, size_t delay_tick);//½öÔÚ»÷ÖĞĞ§¹ûÖĞÊ¹ÓÃÁË

	void SetAttackMonster();
	void EnterCombatState();
	bool IsCombatState();

	void KnockBack(const XID & attacker, const A3DVECTOR &source,float distance,int time=0/*ºÁÃë*/,int stun_time=0/*Ãë*/);
	void PullOver(const XID & attacker, const A3DVECTOR &source,float distance, int time);
	void KnockUp(float distance,int time=0/*ºÁÃë*/);

	//¸´»î
	bool Resurrect(float exp_reduce, float hp_factor, float mp_factor); //0.0 ~ 1.0
	void SendHealMsg(const XID & target, int hp);		//¸øÄ³¸ö¶ÔÏó¼ÓÑª
	void Reclaim();					//ËÀÍöºóÏûÊ§

	//²éÑ¯ 
	bool IsPet();
	bool IsDead();
	bool IsMember(const XID & member);
	bool IsInTeam();
	bool IsTeamLeader();
	bool IsPalsyImmune();
	int  GetClass();
	int  GetFaction();
	int  GetEnemyFaction();
	bool IsMafiaMember();
	int  GetMafiaID();
	char  GetMafiaRank();
	int GetSpouseID();
	int GetWorldTag();
	const A3DVECTOR & GetPos();
	const XID & GetSelfID();
	const XID & GetCurTargetID();
	const XID & GetLeaderID();
	float GetBodySize();
	void SetBodyScale(float scale);
	int QueryObject(const XID & who, A3DVECTOR & pos, float & body_size); 	//0 ²»´æÔÚ 1: Õı³£ 2: ËÀÍö
	int QueryObject(const XID & who, A3DVECTOR & pos, int & hp, int & mp); 	//0 ²»´æÔÚ 1: Õı³£ 2: ËÀÍö
	int QueryObject(const XID & who, int & invisible_degree, int & anti_invisible_degree); 	//0 ²»´æÔÚ 1: Õı³£ 2: ËÀÍö
	bool CheckGMPrivilege();
	bool IsPVPEnable();	//ÊÇ·ñ¿ªÆôÁËPK¿ª¹Ø
	char GetForceAttack();
	int GetInvaderState();	//È¡µÃºì·Û°×ÃûµÄ×´Ì¬
	int GetPetEggID();
	XID GetPetID();
	int GetSpherePlayerListSize(const A3DVECTOR& pos,float radius);
	float GetHpScale();
	int  GetTargetClass(const XID & target);
	int  GetTargetHp(const XID & target);
	int  GetTargetMp(const XID & target);
	int  GetTargetMaxhp(const XID & target);
	int  GetTargetLevel(const XID & target);

	//¸ø¿Í»§¶Ë²Ù×÷
	void SendClientMsgSkillCasting(const XID &target, int skill, unsigned short time,unsigned char level);
	void SendClientMsgRuneSkillCasting(const XID &target, int skill, unsigned short time,unsigned char level);
	void SendClientMsgSkillInterrupted(char reason);
	void SendClientMsgSkillPerform();
	void SendClientNotifyRoot(unsigned char type);	//¹ã²¥ĞĞÎª
	void SendClientDispelRoot(unsigned char type);	//Ö»·¢ËÍ¸ø¸öÈË
	void SendClientCurSpeed();		//·¢ËÍËÙ¶È¸ø¿Í»§¶Ë
	void SendClientEnchantResult(const XID & caster, int skill, char level, bool invader,int at_state,unsigned char section);
	void SendClientInstantSkill(const XID & target, int skill, unsigned char level);
	void SendClientRuneInstantSkill(const XID & target, int skill, unsigned char level);
	void SendClientElfSkill(const XID & target, int skill, unsigned char level);	//lgc
	void SendClientSkillAbility(int id, int ability);
	void SendClientCastPosSkill(const A3DVECTOR & pos, const XID &target, int skill,unsigned short time, unsigned char level);
	void SendClientRushMode(unsigned char is_active);
	void SendClientAttackData();
	void SendClientDefenseData();
	void SendClientMsgFlySwordTime(int time);
	void SendClientDuelStart(const XID & target);
	void SendClientDuelStop(const XID & target);
	void SendClientScreenEffect(int effectid, int state);
	void SendClientGfxEffect(int effectid, int state);
	void SendClientComboSkillPerpare(int skillid,int timestamp,int arg1, int arg2, int arg3);
	void SendClientPrayDistanceChange(float pd);
public:
	//±íÃæ×´Ì¬²Ù×÷
	void IncVisibleState(unsigned short state);
	void DecVisibleState(unsigned short state);
	void ClearVisibleState(unsigned short state);

	void InsertTeamVisibleState(unsigned short state);
	void RemoveTeamVisibleState(unsigned short state);
	void InsertTeamVisibleState(unsigned short state, int param);
	void InsertTeamVisibleState(unsigned short state, int param, int param2);
	void ModifyTeamVisibleState(unsigned short state, int param);
	void ModifyTeamVisibleState(unsigned short state, int param, int param2);

	//ÉèÖÃ±äÉí±êÖ¾	
	void ChangeShape(int shape);
	int GetForm();

	void LockEquipment(bool is_lock);
	void BindToGound(bool is_bind);

	//²ßÂÔ×´Ì¬²Ù×÷
	//void SetIdleMode(bool sleep,bool stun);	//ÈÃ¶ÔÏó´¦ÓÚÕğÔÎ»òÕßË¯Ãß×´Ì¬£¬²»ÓÃÁË
	//void SetSealMode(bool silent,bool root);//ÈÃ¶ÔÏó´¦ÓÚ¶¨Éí»òÕßÎŞ·¨¹¥»÷×´Ì¬ 

	//void GetIdleMode(bool & sleep, bool & stun);
	//void GetSealMode(bool & silent, bool & root);

	void IncIdleSealMode(unsigned char mode);//lgc
	void DecIdleSealMode(unsigned char mode);

	bool IsAggressive();
	void SetAggressive(bool isActive = true);

	void DuelStart(const XID & target);
	void DuelStop();
	
	//ÔÚ×Ô¼ºµÄ³ğºŞÁĞ±íÖĞÌí¼ÓÒ»¶¨³ğºŞ
	void AddAggro(const XID & attacker , int rage);
	void AddAggroToEnemy(const XID & helper, int rage);

    void RemoveAggro(const XID& src, const XID& dest, float ratio);

	void BeTaunted(const XID & who,int aggro);

	void AddPlayerEffect(short effect);
	void RemovePlayerEffect(short effect);

	void AddMultiObjEffect(const XID& target, char type);
	void RemoveMultiObjEffect(const XID& target, char type);

	//È¡µÃÃâÒßÄÄ²¿·ÖÄÚÈİ
	int GetImmuneMask();
	//void SetImmuneMask(int mask);		//Îª1µÄÎ»ÊÇÒªÉèÖÃÃâÒßµÄÊôĞÔ,²»ÓÃÁË
	//void ClearImmuneMask(int mask);		//Îª1µÄÎ»ÊÇÒªÇå³ıµÄÃâÒßÊôĞÔ
	void IncImmuneMask(int mask);
	void DecImmuneMask(int mask);

	//Å­ÆøÏà¹Ø
	void ModifyAP(int ap);

    void ModifyScaleHP(int hp);

	void ActiveMountState(int mount_id, unsigned short mount_color);
	void DeactiveMountState();

	void ResurrectPet();

	void Disappear();
	void Die();
public:
	//ÔöÇ¿ÊôĞÔ
	void EnhanceHPGen(int hpgen);		//ÎŞĞèµ÷ÓÃ¸üĞÂº¯Êı
	void ImpairHPGen(int hpgen);		//ÎŞĞèµ÷ÓÃ¸üĞÂº¯Êı

	void EnhanceScaleHPGen(int hpgen);
	void ImpairScaleHPGen(int hpgen);

	void EnhanceScaleMPGen(int mpgen);
	void ImpairScaleMPGen(int mpgen);

	void EnhanceMPGen(int mpgen);		//ÎŞĞèµ÷ÓÃ¸üĞÂº¯Êı
	void ImpairMPGen(int mpgen);		//ÎŞĞèµ÷ÓÃ¸üĞÂº¯Êı

	void EnhanceMaxHP(int hp);		//ÎŞĞèµ÷ÓÃ¸üĞÂº¯Êı
	void ImpairMaxHP(int hp);		//ÎŞĞèµ÷ÓÃ¸üĞÂº¯Êı

	void EnhanceMaxMP(int mp);		//ÎŞĞèµ÷ÓÃ¸üĞÂº¯Êı
	void ImpairMaxMP(int mp);		//ÎŞĞèµ÷ÓÃ¸üĞÂº¯Êı

	void EnhanceScaleMaxHP(int hp,bool update=true);		//ÎŞĞèµ÷ÓÃ¸üĞÂº¯Êı
	void ImpairScaleMaxHP(int hp,bool update=true);		//ÎŞĞèµ÷ÓÃ¸üĞÂº¯Êı

	void EnhanceScaleMaxMP(int mp);		//ÎŞĞèµ÷ÓÃ¸üĞÂº¯Êı
	void ImpairScaleMaxMP(int mp);		//ÎŞĞèµ÷ÓÃ¸üĞÂº¯Êı

    void EnhanceScaleExp(float exp_sp_factor, float realm_exp_factor);
    void ImpairScaleExp(float exp_sp_factor, float realm_exp_factor);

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

    void IncAntiDefenseDegree(int val);
    void DecAntiDefenseDegree(int val);

    void IncAntiResistanceDegree(int val);
    void DecAntiResistanceDegree(int val);

	void EnhanceDamage(int dmg);
	void ImpairDamage(int dmg);

	void EnhanceMagicDamage(int dmg);
	void ImpairMagicDamage(int dmg);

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
	
	void EnhanceScaleFlySpeed(int speedup);
	void ImpairScaleFlySpeed(int speedup);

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

	void EnhanceAttackDegree(int value);
	void ImpairAttackDegree(int value);

	void EnhanceDefendDegree(int value);
	void ImpairDefendDegree(int value);

	void EnableEndlessBreath(bool bVal);
	void InjectBreath(int value);
	void AdjustBreathDecPoint(int offset);

	void EnhanceCrit(int val);
	void ImpairCrit(int val);
	//Ôö¼Ó¼õÉÙ±©»÷ÉËº¦°Ù·Ö±È
	void EnhanceCritDamage(int percent);
	void ImpairCritDamage(int percent);

	void EnhanceCritDamageReduce(int percent);
	void ImpairCritDamageReduce(int percent);

	void EnhanceCritResistance(int val);
	void ImpairCritResistance(int val);
	
	//ÓÃÓÚ±»¶¯¼¼ÄÜÌáÉı·´ÒşÉí¼¶±ğ£¬´Ì¿Í×¨ÓÃ
	void IncAntiInvisiblePassive(int val);
	void DecAntiInvisiblePassive(int val);
	//ÓÃÓÚ¼¼ÄÜÎïÆ·ÌáÉı·´ÒşÉí¼¶±ğ
	void IncAntiInvisibleActive(int val);
	void DecAntiInvisibleActive(int val);
	//ÓÃÓÚ±»¶¯¼¼ÄÜÌáÉıÒşÉí¼¶±ğ£¬´Ì¿Í×¨ÓÃ
	void IncInvisiblePassive(int val);
	void DecInvisiblePassive(int val);
	//Ôö¼Ó¼õÉÙÉËº¦ÉÁ±Ü¸ÅÂÊ
	void EnhanceDamageDodge(int val);
	void ImpairDamageDodge(int val);
	//Ôö¼Ó¼õÉÙ×´Ì¬ÉÁ±Ü¸ÅÂÊ
	void EnhanceDebuffDodge(int val);
	void ImpairDebuffDodge(int val);
	//Ôö¼Ó¼õÉÙÎüÑª°Ù·Ö±È
	void EnhanceHpSteal(int val);
	void ImpairHpSteal(int val);
	//Ôö¼Ó¼õÉÙºì·ûÀäÈ´Ê±¼ä
	void IncHealCoolTime(int ms);
	void DecHealCoolTime(int ms);
	//Ôö¼Ó¼õÉÙÊÜÉËº¦Ê±²úÉúµÄ³ğºŞ
	void IncAggroOnDamage(const XID & attacker, int val);
	void DecAggroOnDamage(const XID & attacker, int val);
	
	void EnhanceSkillDamage(int value);
	void ImpairSkillDamage(int value);
	void EnhanceSkillDamage2(int value);
	void ImpairSkillDamage2(int value);

	void IncApPerHit(int value);
	void DecApPerHit(int value);

	void ReduceResurrectExpLost(int value);
	void IncreaseResurrectExpLost(int value);

	void IncPenetration(int val);
	void DecPenetration(int val);
	void IncResilience(int val);
	void DecResilience(int val);

	void IncVigour(int val);
	void DecVigour(int val);

	void EnhanceNearNormalDmgReduce(float scale);
	void ImpairNearNormalDmgReduce(float scale);
	void EnhanceNearSkillDmgReduce(float scale);
	void ImpairNearSkillDmgReduce(float scale);
	void EnhanceFarNormalDmgReduce(float scale);
	void ImpairFarNormalDmgReduce(float scale);
	void EnhanceFarSkillDmgReduce(float scale);
	void ImpairFarSkillDmgReduce(float scale);

	//µ¥ÈË¸±±¾×´Ì¬°üÊôĞÔ²Ù×÷
	void ImpairPlusDamage(int dmg);
	void EnhancePlusDamage(int dmg);
	void ImpairPlusMagicDamage(int dmg);
	void EnhancePlusMagicDamage(int dmg);
	void ImpairPlusDefense(int defence);
	void EnhancePlusDefense(int defence);
	void ImpairPlusResistance(size_t cls, int res);
	void EnhancePlusResistance(size_t cls, int res);
	void ImpairPlusMaxHP(int hp, bool update = true);
	void EnhancePlusMaxHP(int hp);

	void EnhanceSoulPower(int value);
	void ImpairSoulPower(int value);
	void EnhanceAllScaleResistance(int res);
	void ImpairAllScaleResistance(int res);

	//ÊôĞÔµÄÖØĞÂ¼ÆËã
	void UpdateDefenseData();
	void UpdateAttackData();
	void UpdateMagicData();	//°üº¬Ä§·¨·ÀÓù
	void UpdateSpeedData();
	void UpdateHPMPGen();

	void SetInvincibleFilter(bool is_vin, int timeout,bool immune);
	void SetInvincibleFilter2(bool is_vin, int timeout,bool immune);
	

//ÀäÈ´
	bool TestCoolDown(unsigned short id);
	void SetCoolDown(unsigned short id, int ms);
	void ResetCoolDown(unsigned short id, int ms = 1);
	void SendReduceCDMsg(const XID& target,int id, int ms);
	void ResetAllCoolDown(int ms, int except_id);

	bool TestCommonCoolDown(unsigned short i);		//i:0-4 ¼¼ÄÜÀäÈ´0-4, 5-9ÎïÆ·ÀäÈ´0-4
	void SetCommonCoolDown(unsigned short i, int ms);
	
	void ReturnToTown();
	bool CanReturnToTown();

	void ReturnWaypoint(int point);
	bool CheckWaypoint(int point_index, int & point_domain);

	bool SkillMove(const A3DVECTOR & pos, bool notarget);
	void BreakCurAction();

	int CalcPhysicDamage(int raw_damage, int attacker_level);
	int CalcMagicDamage(int dmg_class, int raw_damage, int attacker_level);

	float CalcLevelDamagePunish(int atk_level , int def_level);
	int CalcPenetrationEnhanceDamage(int penetration, int raw_damage);
	int CalcVigourEnhanceDamage(int atk_vigour,int def_vigour,bool pvp, int raw_damage);

	bool IsInvisible();
	void SetInvisible(int invisible_degree);	//Ö»ÔÚfilter_invisibleÖĞ±»µ÷ÓÃ
	void ClearInvisible();						//Ö»ÔÚfilter_invisibleÖĞ±»µ÷ÓÃ
	void SetInvisibleFilter(bool is_invisible, int time, int mana_per_sec,int invisible_degree,int speeddown);	//ÇĞ»»ÒşÉí/·ÇÒşÉí×´Ì¬,playerÊ¹ÓÃ
	bool IsGMInvisible();
	void SetGMInvisible();		//Ö»ÔÚgm_invisible_filterÖĞ±»µ÷ÓÃ
	void ClearGMInvisible();	//Ö»ÔÚgm_invisible_filterÖĞ±»µ÷ÓÃ
	void SetGMInvisibleFilter(bool is_invisible, int time, int mask);	//ÇĞ»»gmÒşÉí/·ÇÒşÉí×´Ì¬,playerÊ¹ÓÃ

	bool ActivateSharpener(int id, int equip_index);
	void TransferSpecFilters(int filter_mask, const XID & target, int count);	
	void AbsorbSpecFilters(int filter_mask, const XID & target, int count);	
	bool SummonPet2(int pet_egg_id, int skill_level, int life_time);
	bool PetSacrifice();
	bool SummonPlantPet(int pet_egg_id, int skill_level, int life_time, const XID & target, char force_attack);
	bool PlantSuicide(float distance, const XID & target, char force_attack);
	void InjectPetHPMP(int hp, int mp);
	void DrainPetHPMP(const XID & pet_id, int hp, int mp);
	void DrainLeaderHPMP(const XID & attacker, int hp, int mp);
	void LongJump(A3DVECTOR & pos, int tag);
	void LongJumpToSpouse();
	void ShortJump(float distance,bool is_circle);
	void WeaponDisabled(bool disable);
	void DetectInvisible(float range);
	void ForceSelectTarget(const XID & target);
	void ExchangePosition(const XID & target);
	void SetSkillAttackTransmit(const XID & target);
	void ForbidBeSelected(bool b);
	void CallUpTeamMember(const XID& member);
	void QueryOtherInventory(const XID& target); 
	void TurretOutOfControl();
	void EnterNonpenaltyPVPState(bool b);
	void SetNonpenaltyPVPFilter(bool b, int time);
	void GiveMafiaPvPAward(const XID & target, int type); 
	void RequestPunish(const XID & target, int skillid, int skilllevel);
	int	 ChangeVisibleTypeId(int tid);
	bool ModifyFilter(int filterid, int ctrlname, void * ctrlval, size_t ctrllen);
	int GetTurretNumber();
	void SetInfectSkill(int skill,int level);
	void ClrInfectSkill(int skill);

	void SetSoloChallengeFilterData(int filter_id, int num);

public:
	//lgc Ğ¡¾«ÁéÏà¹Ø
	bool GetElfProp(short& level, short& str, short& agi, short& vit, short& eng);
	bool EnhanceElfProp(short str, short agi, short vit, short eng);
	bool ImpairElfProp(short str, short agi, short vit, short eng);
	int GetElfVigor();
	int GetElfStamina();
	bool DrainElfVigor(int dec);
	bool DrainElfStamina(int dec);

public:
	//ÔöÇ¿ÕÙ»½Îï
	void IncPetHp(int inc);
	void IncPetMp(int inc);
	void IncPetDamage(int inc);
	void IncPetMagicDamage(int inc);
	void IncPetDefense(int inc);
	void IncPetMagicDefense(int inc);
	void IncPetAttackDegree(int inc);
	void IncPetDefendDegree(int inc);

public:
	//ÎïÆ·
	int TakeOutItem(int item_id);			//È¥µôÒ»¸öÎïÆ·
	bool CheckItem(int item_id,size_t count);	//¼ì²éÊÇ·ñ´æÔÚÄ³ÖÖÎïÆ·
	bool CheckItem(int inv_index, int item_id, size_t count); //¼ì²éÖÆ¶¨Î»ÖÃÊÇ·ñ´æÔÚÄ³ÖÖÎïÆ·
	void DropSpecItem(bool isProtected, const XID & owner);
	bool IsInventoryFull();
	size_t GetMoney();
	void DecMoney(size_t money);
	void DropMoney(size_t money, bool isProtected);
	size_t GetInventorySize();
	size_t GetEmptySlotSize();
	size_t QueryItemPrice(int inv_index,int item_id);
	size_t QueryItemPrice(int item_id);
	size_t GetMallOrdersCount();
	int GetMallOrders(GDB::shoplog * list, size_t size);

	int GetSystime();
	int GetLinkIndex();
	int GetLinkSID();
	int GetInventoryDetail(GDB::itemdata * list, size_t size);
	int GetTrashBoxDetail(GDB::itemdata * list, size_t size);
	int GetTrashBox2Detail(GDB::itemdata * list, size_t size);
	int GetTrashBox3Detail(GDB::itemdata * list, size_t size);
	int GetTrashBox4Detail(GDB::itemdata * list, size_t size);
	int GetEquipmentDetail(GDB::itemdata * list, size_t size);
	bool GetMallInfo(int & cash, int & cash_used, int &cash_delta,  int &order_id);
	bool IsCashModified();
	size_t GetEquipmentSize();
	size_t GetTrashBoxCapacity();
	size_t GetTrashBox2Capacity();
	size_t GetTrashBox3Capacity();
	size_t GetTrashBox4Capacity();
	size_t GetTrashBoxMoney();
	bool IsTrashBoxModified();
	bool IsEquipmentModified();
	int TradeLockPlayer(int get_mask,int put_mask);
	int TradeUnLockPlayer();
	int GetDBTimeStamp();
	int InceaseDBTimeStamp();
	size_t GetSkillDataSize();					//»ñÈ¡¼¼ÄÜÊı¾İÕ¼ÓÃµÄ×Ö½ÚÊı
	bool GetSkillData(void * buf, size_t size);	//½«¼¼ÄÜÊı¾İ¿½±´µ½bufËùÖ¸ÏòµÄÄÚ´æ
	size_t GetPetsCount();					//»ñÈ¡³èÎïÊıÁ¿
	bool GetPetsData(GDB::petcorral pets);	//½«³èÎïÊı¾İ¿½±´µ½pets.listÖ¸ÏòµÄÄÚ´æ
	int GetPetType();

	int GetCityOwner(int city_id);
	bool TestSafeLock();


public:
	//ÔìÒ»¸öĞ¡µÜ
	struct minor_param
	{
		int mob_id;		//Ä£°åIDÊÇ¶àÉÙ
		int vis_id;		//¿É¼ûid£¬Èç¹ûÎª0´ËÖµÎŞĞ§
		int remain_time;	//0 ±íÊ¾ÓÀ¾Ã ·ñÔò±íÊ¾´æÁôµÄÃëÊı
		int policy_classid;	//²»ÄÜËæÒâÌîĞ´£¬ ºÜÖØÒªÄ¬ÈÏÌîĞ´0
		int policy_aggro;	//²»ÄÜËæÒâÌîĞ´£¬ ºÜÖØÒªÄ¬ÈÏÌîĞ´0
		float exp_factor;	//¾­ÑéÖµÒò×Ó
		float sp_factor;	//sp Òò×Ó
		float drop_rate;	//µôÂäÂÊĞŞÕı
		float money_scale;	//µôÂä½ğÇ®ĞŞÕı
		XID spec_leader_id;	//Ö¸¶¨µÄleaderÊÇË­ 
		bool parent_is_leader;	//µ÷ÓÃÕß¾ÍÊÇleader ´ËÊ± spec_leader_id ÎŞĞ§
		bool use_parent_faction;//Ê¹ÓÃµ÷ÓÃÕßµÄÕóÓªĞÅÏ¢£¬·ñÔòÊ¹ÓÃÄ¬ÈÏÊı¾İ
		//bool die_with_leader;	//leader ËÀÍö»òÏûÊ§Ôò×Ô¼ºÒ²ÏûÊ§
		char die_with_who;//mask, 0x01ÊÇËæleaderËÀÍö£¬0x02ÊÇËætargetËÀÍö
		XID	owner_id;	//ËùÓĞÕß£¬²»Îª0µÄ»°Ö»ÓĞ¸ÃËùÓĞÕßÄÜ¶Ô¹ÖÎï½øĞĞ¹¥»÷,ÉèÖÃµÄÊ±ºòÓÅÏÈÓÚÕÙ»½Õß
		XID target_id;
		int path_id;
		unsigned char mob_name_size;	//·Ç0ÔòÓÃÃû³Æ
		char mob_name[18];
	};

	struct mine_param
	{
		int mine_id;		//Ä£°åIDÊÇ¶àÉÙ
		int remain_time;	//0 ±íÊ¾ÓÀ¾Ã ·ñÔò±íÊ¾´æÁôµÄÃëÊı
		bool bind_target;
	};

	struct npc_param
	{
		int npc_id;
		int remain_time;
		int path_id;		// å·¡é€»è·¯å¾„IDï¼ˆpwwï¼‰
		int cid;			// -1 è¡¨ç¤ºéšæœº
		int policy_classid;	// ç­–ç•¥ç±»åˆ«ï¼ˆv29 è¡¥ï¼Œé»˜è®¤å†™0ï¼‰
		int home_tid;		// ç®¡å®¶NPCå¯¹åº”åœ°ç‚¹ï¼ˆv29 è¡¥ï¼Œæ²¡æœ‰åˆ™å†™0ï¼‰
	};

	//ÒÔÏÂÈı¸öº¯Êı·µ»ØnpcµÄid(×¢ÒâÊÇ¸ºÖµ)£¬ÈçÊ§°Ü·µ»Ø-1
	int CreateMinors(const A3DVECTOR & pos ,const minor_param & p);//ÔÚÖ¸¶¨Î»ÖÃ´´½¨Ğ¡µÜ
	int CreateMinors(const minor_param & p,float radius = 6.0f);	//ÔÚ¸½½üËæ»úµÄÎ»ÖÃ´´½¨Ğ¡µÜ
	int CreateMinors(const minor_param & p, const XID & target, float radius = 6.0f);	//ÔÚÄ¿±ê¸½½üËæ»úµÄÎ»ÖÃ´´½¨Ğ¡µÜ
	//ÒÔÏÂº¯Êı³É¹¦·µ»Ø0£¬Ê§°Ü·µ»Ø-1
	int CreateMine(const A3DVECTOR & pos , const mine_param & p, const XID & target = XID(-1,-1));	//ÔÚÖÆ¶¨Î»ÖÃ´´½¨¿óÎï
	int CreateMine(const mine_param & p, const XID & target, float radius = 6.0f);	//ÔÚÄ¿±ê¸½½üËæ»úÎ»ÖÃ´´½¨¿óÎï
	int CreateMine(const A3DVECTOR & pos , const mine_param & p, const int dir, const XID & target = XID(-1,-1));	//ÔÚÖÆ¶¨Î»ÖÃ´´½¨¿óÎï
	int CreateNPC(const A3DVECTOR & pos , const npc_param & p);	//ÔÚÖÆ¶¨Î»ÖÃÕÙ»½npc
	int CreateNPC(const npc_param & p, const XID & target, float radius = 6.0f);	//ÔÚÄ¿±ê¸½½üËæ»úÎ»ÖÃÕÙ»½npc
	
	struct  pet_param
	{
		int mob_id;		//´ÓÄÄÒ»ÖÖÄ£°åÀï´´½¨³öÀ´
		int vis_id;		//¿É¼ûid
		float body_size;	//ÌåĞÍ
		int exp;
		int sp;
		char use_pet_name;
		unsigned char pet_name_size;
		char pet_name[18];
	};
	
//	bool CreatePet(const A3DVECTOR & pos, const pet_param & p, XID & id);
	bool CreatePet(const A3DVECTOR & pos, char inhabit_mode, const pet_data * pData , unsigned char pet_stamp, int honor_level, XID & id, char aggro_state, char stay_state);
	bool CreatePet2(const A3DVECTOR & pos, char inhabit_mode, const pet_data * pData , unsigned char pet_stamp, int honor_level, XID & id, char aggro_state, char stay_state, int skill_level, extend_prop * pProp=NULL);
	bool CreatePet3(const A3DVECTOR & pos, char inhabit_mode, const pet_data * pData , unsigned char pet_stamp, int honor_level, XID & id, char aggro_state, char stay_state, extend_prop * pProp = NULL);

	static void CreateMob(world * pPlane,const A3DVECTOR & pos ,const minor_param & p);//´´½¨Ò»¸ö¹ÖÎï ·ÇĞ¡µÜ
	bool IsEquipWing();

public:
	//È¡µÃ»ù±¾²ÎÊı
	const basic_prop & 		GetBasicProp();
	const extend_prop & 		GetExtendProp();
	const enhanced_param & 		GetEnhancedParam();
	const scale_enhanced_param & 	GetScaleEnhanecdParam();
	const item_prop &		GetCurWeapon();
	GNET::SkillWrapper &		GetSkillWrapper();
	int GetDefendDegree();
	int GetAttackDegree();
	int GetCrit();
	int GetCritDamage();
	int GetSoulPower();
	int GetInvisibleDegree();
	int GetAntiInvisibleDegree();
	int GetReputation();
	int GetSkillEnhance();
	int GetSkillEnhance2();
	int GetHistoricalMaxLevel();
	int GetVigour();
	int GetRealm();
	int GetLocalVal(int index);



public:
	// ================= v29 ¼æÈİ²¹ÆëÇø =================
	// v29 gs Âß¼­µ÷ÓÃµÄ½Ó¿Ú£¨Ô­ÑùÈ¡×Ô v29 obj_interface.h£©£»
	// ÓëÉÏ·½ pww ½Ó¿ÚÍ¬Ãû²»Í¬Ç©ÃûµÄÒÔÖØÔØĞÎÊ½¹²´æ¡£
		void AbsorbSpecFilters(int filter_mask, const XID & target, int count,int period);
		void ActiveMountState(int mount_id, int mount_lvl);
		void BeInfected(const XID& performer);
		int CalcMagicDamage(int dmg_class, int raw_damage, int attacker_level, int magic_pierce);
		int CalcPenetrationEnhanceDamage(int atk_level, int penetration, int raw_damage,float adjust);
		int CalcPhysicDamage(int raw_damage, int attacker_level, int armor_pierce);
		bool CanAttack(const XID & target,bool checkweapon);	//ÊÇ·ñ¿ÉÒÔ½øĞĞÎïÀí¹¥»÷
		void ChangeBodySize(bool isChange,float ratio);
		void ClearImmuneMask(int mask);		//Îª1µÄÎ»ÊÇÒªÇå³ıµÄÃâÒßÊôĞÔ
		int ClearSpecFilter(int mask, int probability/*¸ÅÂÊÅĞ¶¨*/, int count/*É¾³ı¸öÊı*/);
		void ClearTaskCondition(int task_condition);
		void Comehere(const XID& performer,const A3DVECTOR &performer_pos,int move,bool sendback);
		static bool CreateNPC(world * pPlane,const A3DVECTOR & pos ,unsigned char dir,const npc_param & p, XID & npc_id);//´´½¨Ò»¸öNPC
		bool DecCp(int cp);
		bool DecGp(int gp);
		void DecInvisibleActive(int val);
		void EnhanceDebuffAttackRate(int val);
		void EnhanceHealByPotion(int val);
		void EnhanceHealBySkill(int val);
		void EnhancePenetration(int val);
		void EquipDisabled(int mask, bool disable);
		void ExchangeHP(const XID& performer,int hp_ratio,int max_ratio);
		bool ForceComehere(const A3DVECTOR &source);
		void ForceTakeoff();
		bool ForceTrans(const A3DVECTOR &destpos);
		int GetBroadcastPlayerListSize(const A3DVECTOR& pos,float radius);
		int GetCp();
		int GetGp();
		void GetIdleMode(bool & sleep, bool & stun);
	    int GetMemberAround(XID* member_around, A3DVECTOR* pos_around, float distance);
	    int GetMemberList(XID* list);
	    bool GetMemberPos(const XID& member, A3DVECTOR& pos, int& tag);
		int GetPenetration();
		int GetShape();
		filter *GetSpecFilter(int filter_id);
	    void HealByRatio(int ratio);
		void ImpairDebuffAttackRate(int val);
		void ImpairHealByPotion(int val);
		void ImpairHealBySkill(int val);
		void ImpairPenetration(int val);
		void IncInvisibleActive(int val);
		void ModifyCp(int cp);
		void NotifyTeleportPos(const A3DVECTOR &pos);
		bool QueryTargetHp(const XID & who, int &hp,int &maxhp);
		void RemoveAggro(const XID & who);
		void RemoveAggro(const XID & who, int rage);
		bool Resurrect(float exp_reduce); //0.0 ~ 1.0
		bool Resurrect(float exp_reduce,int ratio);//¿ÉÒÔ»ØÑªµÄ¸´»î,cy
		bool RushToTarget(const A3DVECTOR &target);
	    void SendAttackMsgToTargets(const XID* targets, int num, const attack_msg& attack, const XID& source, const A3DVECTOR& source_pos);
	    void SendAttackMsgWithSource(const XID& target, const attack_msg& attack, const XID& source, const A3DVECTOR& source_pos);
		void SendClientCastPosSkill(const A3DVECTOR & pos, int skill,unsigned short time, unsigned char level);
		void SendClientEnchantResult(const XID & caster, int skill, char level, bool invader,int at_state);
		void SendHurtMsgToSelf(const XID & attacker, int damage, bool invader, char attack_mode,int mafia_id);
		void SendTeamHealMsg(int hp,float radius);
		void SetImmuneMask(int mask);		//Îª1µÄÎ»ÊÇÒªÉèÖÃÃâÒßµÄÊôĞÔ
		void SetInsulateFilter(bool is_vin,int timeout);
		bool SetInvinciblenchantable(bool is_vin,int timeout);
		void SetInvisibleFilter2(int time,int man_per_sec,int invisible_degree,int slowdown);
		void SetTaskCondition(int task_condition,int timeout);
		bool SkillMove(const A3DVECTOR & pos);
		void SummonMonster(int mob_id,int count,int life,int die_with_who,const XID & target,float target_distance);
		bool TestTrashBoxPassword(const char * passwd, size_t size);
		void TransferSpecFilters(int filter_mask, const XID & target, int count,int period);

};
#endif

