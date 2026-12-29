
#ifndef __GNET_FACTIONOPREQUEST_HPP
#define __GNET_FACTIONOPREQUEST_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "operwrapper.h"
#include "gfs_io.h"

namespace GNET
{

class FactionOPRequest : public GNET::Protocol
{
	#include "factionoprequest"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// 入帮操作只允许由邀请成功的内部回调触发。
		if (optype==_O_FACTION_ACCEPTJOIN && sid!=_SID_INVALID)
		{
			gfs_send_factionrequest_re(optype,roleid,ERR_FC_NO_PRIVILEGE);
			return;
		}
		unsigned int tid=OperWrapper::CreateWrapper(roleid,(GNET::Operations)optype);
		if (tid!=0/*invalid tid*/)
		{
			DEBUG_PRINT("Create OperWrapper,tid=%d,roleid=%d,optype=%d\n",tid,roleid,optype);
			OperWrapper::href_t op=OperWrapper::href_t( OperWrapper::FindWrapper(tid) );
			if ( op )
			{
				op->SetParams(params);
				op->Execute();
			}
		}
		else
			Log::log(LOG_ERR,"Create OperWrapper failed.tid=%d,roleid=%d,optype=%d\n",tid,roleid,optype);
	}
};

};

#endif
