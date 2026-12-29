/**
 * 辞职操作内联实现
 * 操作类型：_O_FACTION_RESIGN=7
 * 参数结构体：resign_param_st（含 padding）
 * NeedSync=false, NeedAddInfo=false
 * 权限：副帮主、堂主、香主
 */

private:
	GFactionServer::Player player;
	resign_param_st params;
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
	OpResign() : Operation(_O_FACTION_RESIGN) { }
	~OpResign() { }
	OpResign* Clone() { return new OpResign(); }

	bool NeedSync() { return false; }
	bool NeedAddInfo() { return false; }

	int oper_roleid;
