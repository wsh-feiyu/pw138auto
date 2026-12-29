/**
 * 退帮操作内联实现
 * 操作类型：_O_FACTION_LEAVE=8
 * 参数结构体：leave_param_st（含 paddings）
 * NeedSync=false, NeedAddInfo=false
 * 权限：帮主、副帮主、堂主、香主、帮众
 */

private:
	GFactionServer::Player player;
	leave_param_st params;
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
	OpLeave() : Operation(_O_FACTION_LEAVE) { }
	~OpLeave() { }
	OpLeave* Clone() { return new OpLeave(); }

	bool NeedSync() { return false; }
	bool NeedAddInfo() { return false; }

	int oper_roleid;
