/**
 * 广播操作内联实现
 * 操作类型：_O_FACTION_BROADCAST=9
 * 参数结构体：broadcast_param_st（含 msg）
 * NeedSync=false, NeedAddInfo=false
 * 权限：帮主、副帮主
 */

private:
	GFactionServer::Player player;
	broadcast_param_st params;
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
	OpBroadcast() : Operation(_O_FACTION_BROADCAST) { }
	~OpBroadcast() { }
	OpBroadcast* Clone() { return new OpBroadcast(); }

	bool NeedSync() { return false; }
	bool NeedAddInfo() { return false; }

	int oper_roleid;
