/**
 * 改名操作内联实现
 * 操作类型：_O_FACTION_RENAME=14
 * 参数结构体：rename_param_st（含 dst_roleid、new_name）
 * NeedSync=false, NeedAddInfo=false
 * 权限：帮主、副帮主
 */

private:
	GFactionServer::Player player;
	rename_param_st params;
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
	OpRename() : Operation(_O_FACTION_RENAME) { }
	~OpRename() { }
	OpRename* Clone() { return new OpRename(); }

	bool NeedSync() { return false; }
	bool NeedAddInfo() { return false; }

	int oper_roleid;
