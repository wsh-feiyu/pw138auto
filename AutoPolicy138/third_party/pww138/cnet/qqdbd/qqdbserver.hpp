#ifndef __GNET_QQDBSERVER_HPP
#define __GNET_QQDBSERVER_HPP

#include "protocol.h"

namespace GNET
{

class QQDBServer : public Protocol::Manager
{
	static QQDBServer instance;
	size_t		accumulate_limit;
	const Session::State *GetInitState() const;
	bool OnCheckAccumulate(size_t size) const { return accumulate_limit == 0 || size < accumulate_limit; }
	void OnAddSession(Session::ID sid);
	void OnDelSession(Session::ID sid);
public:
	static QQDBServer *GetInstance() { return &instance; }
	std::string Identification() const { return "QQDBServer"; }
	void SetAccumulate(size_t size) { accumulate_limit = size; }
	QQDBServer() : accumulate_limit(0) { }
};

};
#endif
