/**
 * 升职/任命操作内联实现
 * 操作类型：_O_FACTION_APPOINT=5
 * 参数结构体：appoint_param_st（含 memberid、newoccup）
 * NeedSync=false, NeedAddInfo=false
 * 权限：帮主、副帮主、堂主
 * 条件：只能任命比自己职位低的成员（newoccup > 自己的 roleid）
 */

private:
	GFactionServer::Player player;
	appoint_param_st params;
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
	OpAppoint() : Operation(_O_FACTION_APPOINT) { }
	~OpAppoint() { }
	OpAppoint* Clone() { return new OpAppoint(); }

	bool NeedSync() { return false; }
	bool NeedAddInfo() { return false; }

	int oper_roleid;
