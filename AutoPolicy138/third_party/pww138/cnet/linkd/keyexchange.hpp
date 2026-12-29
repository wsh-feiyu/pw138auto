
#ifndef __GNET_KEYEXCHANGE_HPP
#define __GNET_KEYEXCHANGE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "linkserver.hpp"
#include "deliveryclient.hpp"
#include "userlogin.hrp"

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
		// TODO
		LinkServer *lsm = (LinkServer *)manager;
		Octets key;
		Thread::RWLock::RDScoped l(lsm->locker_map);
		if (!lsm->ValidSid(sid)) return;
		
		lsm->ChangeState(sid,&state_KeyExchangeRecv);

		manager->SetOSecurity(sid, ARCFOURSECURITY, GenerateKey(lsm->identitymap[sid], lsm->responsemap[sid], nonce, key));
		UserLogin *rpc = (UserLogin *)Rpc::Call(RPC_USERLOGIN, UserLoginArg(lsm->useridmap[sid],sid));
		rpc->link_save_sid = sid;
		DeliveryClient::GetInstance()->SendProtocol(rpc);
		DEBUG_PRINT ("linkd::send userlogin RPC to deliveryd.\n");	
	}
};

};

#endif
