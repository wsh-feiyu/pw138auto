#ifndef __GNET_AUTHSERVER_HPP
#define __GNET_AUTHSERVER_HPP

#include "protocol.h"

namespace GNET
{

class AuthServer : public Protocol::Manager
{
	static AuthServer instance;
	size_t		accumulate_limit;
	const Session::State *GetInitState() const;
	bool OnCheckAccumulate(size_t size) const { return accumulate_limit == 0 || size < accumulate_limit; }
	void OnAddSession(Session::ID sid);
	void OnDelSession(Session::ID sid);
public:
	static AuthServer *GetInstance() { return &instance; }
	std::string Identification() const { return "AuthServer"; }
	void SetAccumulate(size_t size) { accumulate_limit = size; }
	AuthServer() : accumulate_limit(0) { }
};

};
#endif
