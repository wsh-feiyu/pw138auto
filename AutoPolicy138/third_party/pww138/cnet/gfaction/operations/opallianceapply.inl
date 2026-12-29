/**
 * 同盟申请操作内联实现
 * 操作类型：_O_FACTION_ALLIANCEAPPLY=15
 * 参数结构体：allianceapply_param_st（含 dst_fid、duration）
 * NeedSync=true, NeedAddInfo=false
 * 权限：帮主
 * 条件：申请时长 0~2，且金钱和帮贡满足配置要求
 */

private:
	GFactionServer::Player player;
	allianceapply_param_st params;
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
	OpAllianceapply() : Operation(_O_FACTION_ALLIANCEAPPLY) { }
	~OpAllianceapply() { }
	OpAllianceapply* Clone() { return new OpAllianceapply(); }

	bool NeedSync() { return true; }
	bool NeedAddInfo() { return false; }

	int oper_roleid;
