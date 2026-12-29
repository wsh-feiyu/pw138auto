#ifndef __GNET_GACCONTROLSERVER_HPP
#define __GNET_GACCONTROLSERVER_HPP

#include "protocol.h"

namespace GNET
{

class GACControlServer : public Protocol::Manager
{
	static GACControlServer instance;
	size_t		accumulate_limit;
	const Session::State *GetInitState() const;
	bool OnCheckAccumulate(size_t size) const { return accumulate_limit == 0 || size < accumulate_limit; }
	void OnSetTransport(Session::ID sid, const SockAddr& local, const SockAddr& peer);
	void OnAddSession(Session::ID sid);
	void OnDelSession(Session::ID sid);
public:
	static GACControlServer *GetInstance() { return &instance; }
	std::string Identification() const { return "GACControlServer"; }
	void SetAccumulate(size_t size) { accumulate_limit = size; }
	GACControlServer() : accumulate_limit(0) { }
};

};
#endif
