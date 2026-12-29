/**
 * 解除关系申请操作内联实现
 * 操作类型：_O_FACTION_REMOVERELATIONAPPLY=19
 * 参数结构体：removerelationapply_param_st（含 dst_fid）
 * NeedSync=true, NeedAddInfo=false
 * 权限：帮主
 * 条件：需消耗金钱和帮贡
 */

private:
	GFactionServer::Player player;
	removerelationapply_param_st params;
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
	OpRemoverelationapply() : Operation(_O_FACTION_REMOVERELATIONAPPLY) { }
	~OpRemoverelationapply() { }
	OpRemoverelationapply* Clone() { return new OpRemoverelationapply(); }

	bool NeedSync() { return true; }
	bool NeedAddInfo() { return false; }

	int oper_roleid;
