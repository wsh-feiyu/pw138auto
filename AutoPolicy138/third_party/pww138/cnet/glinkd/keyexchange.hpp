
#ifndef __GNET_KEYEXCHANGE_HPP
#define __GNET_KEYEXCHANGE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "glinkserver.hpp"
#include "gdeliveryclient.hpp"
#include "userlogin.hrp"
#include "userlogin2.hrp"

namespace GNET
{

class KeyExchange : public GNET::Protocol
{
	#include "keyexchange"

private:
	Octets& GenerateKey(Octets &identity, Octets &password, Octets &nonce, Octets &key)
	{
		HMAC_MD5Hash hash;
		hash.SetParameter(identity);
		hash.Update(password);
		hash.Update(nonce);
		return hash.Final(key);
	}

public:
	void Setup(Octets &identity, Octets &password, Manager *manager, Manager::Session::ID sid)
	{
		Security *random = Security::Create(RANDOM);
		random->Update(nonce.resize(16));
		random->Destroy();

		Octets key;
		manager->SetISecurity(sid, ARCFOURSECURITY, GenerateKey(identity, password, nonce, key));
	}

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		GLinkServer *lsm = (GLinkServer *)manager;
		Rpc *rpc = NULL;
		Octets key;
		SessionInfo * sinfo = lsm->GetSessionInfo(sid);
		if (!sinfo) return;
		// 账号及挑战响应必须先由 Response/MatrixPasswd 验证成功。
		if (sinfo->userid <= 0 || sinfo->response.size() != 16 || nonce.size() != 16)
		{
			lsm->SessionError(sid, ERR_INVALID_PASSWORD, "Authentication required.");
			return;
		}
		manager->SetOSecurity(sid,COMPRESSARCFOURSECURITY,GenerateKey(sinfo->identity,sinfo->response,nonce,key));
		int client_ip = ((struct sockaddr_in*)(sinfo->GetPeer()))->sin_addr.s_addr;

		
		if(lsm->GetAUVersion() == 0)
		{
			rpc = Rpc::Call(RPC_USERLOGIN, UserLoginArg(sinfo->userid, sid, blkickuser, lsm->GetFreeCreatime(), client_ip, sinfo->identity));
			((UserLogin *)rpc)->link_save_sid = sid;
		}
		else //GetAUVersion() == 1
		{
			rpc = Rpc::Call(RPC_USERLOGIN2, UserLogin2Arg(sinfo->userid, sid, blkickuser, lsm->GetFreeCreatime(),sinfo->used_elec_num,0,Octets(0),client_ip, sinfo->identity));
			((UserLogin2 *)rpc)->link_save_sid = sid;
		}
		
		
		if ( GDeliveryClient::GetInstance()->SendProtocol(rpc) )
		{
			lsm->ChangeState(sid,&state_GKeyExchgSucc);
			DEBUG_PRINT("\t*************glinkd::Change to GKeyExchgSucc State(sid=%d) ****************\n",sid);
		}
		else
			GLinkServer::GetInstance()->SessionError(sid,ERR_COMMUNICATION,"Server Network Error.");
	}
};

};

#endif
