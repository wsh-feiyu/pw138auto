#ifndef __GNET_CHEATERLOG
#define __GNET_CHEATERLOG

#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <mysql.h>

namespace GNET
{

class CheaterLog
{
	std::string ip;
	std::string user;
	std::string pwd;
	std::string dbname;

	std::string appname;
	int appid;

	MYSQL *conn;
	CheaterLog();
public:
	~CheaterLog() { mysql_close(conn); }
	void Init(std::string _user, std::string _pwd, std::string _ip, std::string _dbname, std::string, std::string);
	static CheaterLog* GetInstance() { static CheaterLog tmp; return &tmp; }
	bool AssureConnect();
	void Append(int zoneid, int roleid, int cheatid, int subid, int ctime);
	void LogOnlineNumber(int zn, int tn, int on);
};

};

#endif
