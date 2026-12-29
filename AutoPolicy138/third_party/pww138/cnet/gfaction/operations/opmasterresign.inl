/**
 * 帮主辞职操作内联实现
 * 操作类型：_O_FACTION_MASTERRESIGN=6
 * 参数结构体：masterresign_param_st（含 newmaster）
 * NeedSync=false, NeedAddInfo=false
 * 权限：帮主
 */

private:
	GFactionServer::Player player;
	masterresign_param_st params;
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
	OpMasterresign() : Operation(_O_FACTION_MASTERRESIGN) { }
	~OpMasterresign() { }
	OpMasterresign* Clone() { return new OpMasterresign(); }

	bool NeedSync() { return false; }
	bool NeedAddInfo() { return false; }

	int oper_roleid;
