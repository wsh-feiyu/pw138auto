#ifndef __ONLINEGAME_GS_PLAYER_TRICKBATTLE_H__
#define __ONLINEGAME_GS_PLAYER_TRICKBATTLE_H__

class gplayer_trickbattle : public gplayer_imp
{
	int attack_faction; 	//攻击附加的faction
	int defense_faction;	//受到攻击时自己附加的faction
	bool notify_client; //是否通知客户端当前分数
	
	enum
	{
		FACTION_TYPE_NULL = 0,
		FACTION_TYPE_ZOMBIE,
		FACTION_TYPE_HUMAN,
	};
public:
	gplayer_trickbattle():attack_faction(0),defense_faction(0),notify_client(false)
	{
	}

private:
	static bool __GetPetAttackHook(gactive_imp * __this, const MSG & msg, attack_msg & amsg);
	static bool __GetPetEnchantHook(gactive_imp * __this, const MSG & msg,enchant_msg & emsg);
	static void __GetPetAttackFill(gactive_imp * __this, attack_msg & amsg);
	static void __GetPetEnchantFill(gactive_imp * __this, enchant_msg & emsg);

public:
	DECLARE_SUBSTANCE(gplayer_trickbattle);
	virtual	void OnHeartbeat(size_t tick);
	virtual int MessageHandler(world * pPlane ,const MSG & msg);
	virtual int ZombieMessageHandler(world * pPlane ,const MSG & msg);
	virtual void FillAttackMsg(const XID & target,attack_msg & attack,int dec_arrow);
	virtual void FillEnchantMsg(const XID & target,enchant_msg & enchant);
	virtual void PlayerEnterWorld();  
	virtual void PlayerEnterServer(); 
	virtual void PlayerLeaveServer(); 
	virtual void PlayerLeaveWorld();
	virtual int GetFaction();
	virtual int GetEnemyFaction();
	virtual attack_judge GetPetAttackHook();
	virtual enchant_judge GetPetEnchantHook();
	virtual attack_fill GetPetAttackFill();
	virtual enchant_fill GetPetEnchantFill();
	virtual void OnDeath(const XID & lastattack,bool is_pariah, int attacker_mafia_id);
	virtual bool CanResurrect();
	virtual void OnInfected(const XID & lastattack);
	virtual bool TrickBattleTransform(int type,bool infected = false);
	virtual bool PlayerGetTrickBattleSurvivorPos();
};

#endif
	
