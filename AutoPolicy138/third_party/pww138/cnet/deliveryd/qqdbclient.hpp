#ifndef __GNET_QQDBCLIENT_HPP
#define __GNET_QQDBCLIENT_HPP

#include "protocol.h"
#include "thread.h"
#include <string>
namespace GNET
{
class QQDBClient : public Protocol::Manager
{
	typedef std::vector<QQDBClient*> ClientArray;
	static 	ClientArray clientarray;
	static  QQDBClient instance;
	static 	Thread::RWLock locker_clientarray;
	static 	unsigned char server_count;
	
	size_t		accumulate_limit;
	Session::ID	sid;
	bool		conn_state;
	Thread::Mutex	locker_state;
	enum { BACKOFF_INIT = 2, BACKOFF_DEADLINE = 256 };
	size_t		backoff;
	void Reconnect();
	const Session::State *GetInitState() const;
	bool OnCheckAccumulate(size_t size) const { return accumulate_limit == 0 || size < accumulate_limit; }
	void OnAddSession(Session::ID sid);
	void OnDelSession(Session::ID sid);
	void OnAbortSession(Session::ID sid);
	void OnCheckAddress(SockAddr &) const; 

	std::string m_identification;
private:	
	std::string Identification() const
	{
		if( !m_identification.empty() )
			return m_identification;
		return "QQDBClient";
	}

	static int GetHashKey(int userid)
	{
		static unsigned int index=1;
		int result=index++ % server_count;
		return result;
		//return (userid & 0xF);
	}	
	bool SendProtocol(const Protocol &protocol) { return conn_state && Send(sid, protocol); }
	bool SendProtocol(const Protocol *protocol) { return conn_state && Send(sid, protocol); }
public:
	static void Connect(unsigned char _server_count)
	{
		server_count=_server_count<1 ? 1:_server_count;
		char buf[128];
		Thread::RWLock::WRScoped l(locker_clientarray);
		for (int i=1;i<=server_count;i++)
		{
			sprintf(buf,"%d",i);
			QQDBClient* client=new QQDBClient(instance.Identification()+std::string(buf));
			Protocol::Client(client);
			clientarray.push_back(client);
		}
	}
	static bool DispatchProtocol(int userid,Protocol* protocol)
	{
		Thread::RWLock::RDScoped l(locker_clientarray);
		return clientarray[GetHashKey(userid)]->SendProtocol(protocol);
	}	
	static bool DispatchProtocol(int userid,Protocol& protocol)
	{
		return DispatchProtocol(userid,&protocol);
	}
public:
	static QQDBClient *GetInstance() { return &instance; }
	void SetAccumulate(size_t size) { accumulate_limit = size; }
	QQDBClient() : accumulate_limit(0), conn_state(false), backoff(BACKOFF_INIT) { }
	QQDBClient(const std::string& identity): accumulate_limit(0),conn_state(false),backoff(BACKOFF_INIT),m_identification(identity) {}
	
};
};
#endif
