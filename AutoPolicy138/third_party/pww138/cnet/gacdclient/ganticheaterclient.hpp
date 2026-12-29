#ifndef __GNET_GANTICHEATERCLIENT_HPP
#define __GNET_GANTICHEATERCLIENT_HPP

#include "protocol.h"
#include "thread.h"

namespace GNET
{

class GAntiCheaterClient : public Protocol::Manager
{
	unsigned seq;
	int zoneid;
	std::string name;
	std::string ident;

	typedef std::map<int, GAntiCheaterClient*> ClientMap;
	static ClientMap clientmap;
	static GAntiCheaterClient *clients;

	size_t		accumulate_limit;
	Session::ID	sid;
	bool		conn_state;
	enum { BACKOFF_INIT = 2, BACKOFF_DEADLINE = 64 };
    size_t      backoff;

    void Reconnect();
	const Session::State *GetInitState() const;
	bool OnCheckAccumulate(size_t size) const { return accumulate_limit == 0 || size < accumulate_limit; }
	void OnAddSession(Session::ID sid);
	void OnDelSession(Session::ID sid);
	void OnAbortSession(const SockAddr &sa);
	void OnCheckAddress(SockAddr &) const;

public:
	static size_t GetServerCount() { return clientmap.size(); }
	static void ShowServer();
	static void InitClients(size_t count);
	static GAntiCheaterClient* GetClientBySeq(unsigned i) { return &clients[i]; }

	void SetName(std::string ip, std::string port);
	unsigned GetServerSeq() const { return seq; }
	std::string GetServerName() const { return name; }
	bool IsConnecting() const { return conn_state == true && zoneid != -1; }
	void SetZoneID(int _zoneid);
	int GetZoneID() const { return zoneid; }
	static void SendProtocol(const Protocol &protocol, int _aid);
	static void SendProtocol(const Protocol *protocol, int _aid);
	std::string Identification() const { return ident; }
	void SetAccumulate(size_t size) { accumulate_limit = size; }
	GAntiCheaterClient();

	bool SendProtocol(const Protocol &protocol) { return conn_state && Send(sid, protocol); }
	bool SendProtocol(const Protocol *protocol) { return conn_state && Send(sid, protocol); }
};

};
#endif
