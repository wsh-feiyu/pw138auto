/**
 * 帮派升级操作内联实现
 * 操作类型：_O_FACTION_UPGRADE=11
 * 参数结构体：upgrade_param_st（含 money、padding）
 * NeedSync=true, NeedAddInfo=false
 * 权限：帮主
 * 升级需消耗金钱，操作前需与游戏服务器同步玩家金钱
 */

private:
	GFactionServer::Player player;
	upgrade_param_st params;
	bool PrepareContext()
	{
		if (pWrapper==NULL) return false;
		oper_roleid=pWrapper->GetOperator();
		params.Create(pWrapper->GetParams());
		return true;
	}
	bool PrivilegeCheck()
	{
		if (!GFactionServer::GetInstance()->GetPlayer(oper_roleid,player)) player.froleid=_R_UNMEMBER;
		return PrivilegePolicy((GNET::Roles)player.froleid);
	}
public:
	OpUpgrade() : Operation(_O_FACTION_UPGRADE) { }
	~OpUpgrade() { }
	OpUpgrade* Clone() { return new OpUpgrade(); }

	bool NeedSync() { return true; }
	bool NeedAddInfo() { return false; }

	int oper_roleid;
