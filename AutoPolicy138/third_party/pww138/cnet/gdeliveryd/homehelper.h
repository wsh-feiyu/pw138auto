#ifndef __GENT_HOMEHELPER
#define __GENT_HOMEHELPER

#include "protocol.h"

#include "mapuser.h"
#include "homemanager.h"
#include "gdeliveryserver.hpp"

namespace GNET
{

namespace HomeHelper
{

using namespace GNET;

template<class P>
class BroadcastQueryUser : public UserContainer::IQueryUser
{   
public:
	int roleid;
	int gsid;
	P pro;
    bool Update( int userid, UserInfo & ui )
    {   
		if( ui.status == _STATUS_ONGAME && ui.gs_id == gsid && ui.roleid != roleid )
		{
			pro.localsid = ui.localsid;
			GDeliveryServer::GetInstance()->Send(ui.sid, pro);
		}
        return true;
    }
};

template<class P>
void SendProtocolToClient(int roleid, P &pro)
{
	UserInfo * pinfo = UserContainer::GetInstance().FindUser( UserContainer::Roleid2Userid(roleid) );
    if ( NULL!=pinfo && pinfo->status==_STATUS_ONGAME )
    {
		pro.localsid = pinfo->localsid;
		GDeliveryServer::GetInstance()->Send(pinfo->sid, pro);
    }
}

template<class P>
void HomeBroadcastProtocol(int gsid, P &pro, int roleid = -1)
{
	BroadcastQueryUser<P> q;
	q.roleid = roleid;
	q.gsid = gsid;
	q.pro = pro;
	UserContainer::GetInstance().WalkUser(q);
}

};

};

#endif
