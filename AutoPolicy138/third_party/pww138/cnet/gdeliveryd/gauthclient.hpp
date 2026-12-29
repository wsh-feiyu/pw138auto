#ifndef __GNET_GAUTHCLIENT_HPP
#define __GNET_GAUTHCLIENT_HPP

#include "protocol.h"
#include "thread.h"
#include "timersender.h"
namespace GNET
{

class GAuthClient : public Protocol::Manager
{
	static GAuthClient instance;
	size_t		accumulate_limit;
	Session::ID	sid;
	bool		conn_state;
	Thread::Mutex	locker_state;
	enum { BACKOFF_INIT = 2, BACKOFF_DEADLINE = 256 };
	size_t		backoff;
	int version;
	
	void Reconnect();
	const Session::State *GetInitState() const;
	bool OnCheckAccumulate(size_t size) const { return accumulate_limit == 0 || size < accumulate_limit; }
	void OnAddSession(Session::ID sid);
	void OnDelSession(Session::ID sid);
	void OnAbortSession(Session::ID sid);
	void OnCheckAddress(SockAddr &) const;
	TimerSender timersender;

	bool blreset; //whether clear all onlineuser of this zoneid on Auth server
public:
	static GAuthClient *GetInstance() { return &instance; }
	std::string Identification() const { return "GAuthClient"; }
	void SetAccumulate(size_t size) { accumulate_limit = size; }
	void SetVersion(int ver){ version = ver;}
	int GetVersion() { return version; }
	void IdentifyFailed();
	GAuthClient() : 
		accumulate_limit(0),
	   	conn_state(false), 
		locker_state("GAuthClient::locker_state"),
		backoff(BACKOFF_INIT),
		timersender(this),
		locker_accntmap("GAuthClient::locker_accntmap"),
		identify_failed(false)
	{ blreset=true; } 
	
	Thread::RWLock locker_accntmap;
	typedef std::map<unsigned int,Protocol*> AccountingMap;
	AccountingMap accntmap;
	Octets shared_key; //used for accounting
	bool identify_failed;
	size_t GetActiveSid() { return sid; }
//	void RunTimerSender(size_t ticks=1) { timersender.Run(ticks); }
//	void AccumulateSend(Protocol *protocol) { if (conn_state) timersender.SendProtocol(sid,protocol); }

	bool SendProtocol(const Protocol &protocol) { return conn_state && Send(sid, protocol); }
	bool SendProtocol(const Protocol *protocol) { return conn_state && Send(sid, protocol); }
	bool SendProtocol(		Protocol &protocol) { return conn_state && Send(sid, protocol); }
	bool SendProtocol(		Protocol *protocol) { return conn_state && Send(sid, protocol); }

};
};
#endif
