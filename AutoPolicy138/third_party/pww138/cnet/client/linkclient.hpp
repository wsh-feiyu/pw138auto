#ifndef __GNET_LINKCLIENT_HPP
#define __GNET_LINKCLIENT_HPP

#include "protocol.h"
#include "thread.h"

namespace GNET
{

class LinkClient : public Protocol::Manager
{
	static LinkClient instance;
	size_t		accumulate_limit;
	Session::ID	sid;
	bool		conn_state;
	Thread::Mutex	locker_state;
	const Session::State *GetInitState() const;
	bool OnCheckAccumulate(size_t size) const { return accumulate_limit == 0 || size < accumulate_limit; }
	void OnAddSession(Session::ID sid);
	void OnDelSession(Session::ID sid);
	void OnAbortSession(Session::ID sid);
	void OnCheckAddress(SockAddr &) const;
public:
	static LinkClient *GetInstance() { return &instance; }
	std::string Identification() const { return "LinkClient"; }
	void SetAccumulate(size_t size) { accumulate_limit = size; }
	LinkClient() : accumulate_limit(0), conn_state(false) { }

	bool SendProtocol(const Protocol &protocol) { return conn_state && Send(sid, protocol); }
	bool SendProtocol(const Protocol *protocol) { return conn_state && Send(sid, protocol); }

	Octets identity;
	Octets password;
	int userid;
};

};
#endif
