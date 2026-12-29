/**
 * 同盟回复操作内联实现
 * 操作类型：_O_FACTION_ALLIANCEREPLY=16
 * 参数结构体：alliancereply_param_st（含 dst_fid、agree）
 * NeedSync=false, NeedAddInfo=false
 * 权限：帮主
 */

private:
	GFactionServer::Player player;
	alliancereply_param_st params;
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
	OpAlliancereply() : Operation(_O_FACTION_ALLIANCEREPLY) { }
	~OpAlliancereply() { }
	OpAlliancereply* Clone() { return new OpAlliancereply(); }

	bool NeedSync() { return false; }
	bool NeedAddInfo() { return false; }

	int oper_roleid;
