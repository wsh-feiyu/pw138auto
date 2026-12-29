/**
 * 帮派降级操作内联实现 —— 修复说明
 *
 * 对应 opdegrade.h 中的 OpDegrade 类。
 * 参数结构体：degrade_param_st（含 padding 字段）
 * 操作类型：_O_FACTION_DEGRADE=12
 * NeedSync=false, NeedAddInfo=false
 */

private:
	GFactionServer::Player player;
	degrade_param_st params;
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
	OpDegrade() : Operation(_O_FACTION_DEGRADE) { }
	~OpDegrade() { }
	OpDegrade* Clone() { return new OpDegrade(); }

	bool NeedSync() { return false; }
	bool NeedAddInfo() { return false; }

	int oper_roleid;
