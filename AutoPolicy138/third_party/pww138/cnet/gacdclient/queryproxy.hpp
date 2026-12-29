#ifndef __GNET_QUERYPROXY_HPP
#define __GNET_QUERYPROXY_HPP

#include <vector>
#include <map>

#include "thread.h"
#include "acq"

#define CHECK_QUERY ACQ ord_acq; \
        unsigned int ord_sid;\
        QueryProxy::GetInstance()->CheckQuery(acq, ord_acq, ord_sid);\
        if( ord_sid != 0xffffffff )\
        {\
            acq = ord_acq;\
            GACControlServer::GetInstance()->Send(ord_sid, this);\
        }

namespace GNET
{

class QueryProxy 
{
	static QueryProxy instance;
	int xid;
	Thread::Mutex xid_locker;
	enum { TIMEOUT_ADJUST = 0 };
public:
	typedef std::map<unsigned int, std::pair<ACQ, ACQ> > ProxyMap;
	ProxyMap proxy_map;
	Thread::Mutex locker;

	int GetXID();

	void CheckQuery(const ACQ &acq, ACQ &ord_acq, unsigned int &sid);
	void SendQuery(ACQ acq, unsigned int sid, const IntOctetsVector &params);
	void SendQuery(ACQ acq, unsigned int sid);
	void TimerUpdate();
	static QueryProxy *GetInstance() { return &instance; }
	QueryProxy() : xid(1), xid_locker("xid_locker"), locker("proxy_map_locker") { }
};

};
#endif
