/**
 * 敌对回复操作内联实现
 * 操作类型：_O_FACTION_HOSTILEREPLY=18
 * 参数结构体：hostilereply_param_st（含 dst_fid、agree）
 * NeedSync=true, NeedAddInfo=false
 * 权限：帮主
 * 条件：拒绝时需消耗金钱和帮贡
 */

private:
	GFactionServer::Player player;
	hostilereply_param_st params;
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
	OpHostilereply() : Operation(_O_FACTION_HOSTILEREPLY) { }
	~OpHostilereply() { }
	OpHostilereply* Clone() { return new OpHostilereply(); }

	bool NeedSync() { return true; }
	bool NeedAddInfo() { return false; }

	int oper_roleid;
