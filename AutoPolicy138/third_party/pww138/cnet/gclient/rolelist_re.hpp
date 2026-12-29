
#ifndef __GNET_ROLELIST_RE_HPP
#define __GNET_ROLELIST_RE_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"
#include "roleinfo"
#include "rolelist.hpp"
#include "conv_charset.h"
#include "selectrole.hpp"
namespace GNET
{

class RoleList_Re : public GNET::Protocol
{
	#include "rolelist_re"
	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		if (result==ERR_SUCCESS)
		{
			GLinkClient* cm = (GLinkClient*)manager;
			if (handle!=_HANDLE_END)
			{
				for (size_t i=0;i<rolelist.size();i++)
				{
					Octets name_gbk; 
					CharsetConverter::conv_charset_u2g(rolelist[i].name,name_gbk);
					DEBUG_PRINT("Recv Protocol RoleList_Re. userid=%d handle=%d roleid=%d name=%.*s level=%d\n",userid,handle,rolelist[i].roleid,name_gbk.size(),(char*)name_gbk.begin(),rolelist[i].level);
					cm->SetRole(rolelist[i].roleid);	
				}
				cm->Send(sid,RoleList(userid,localsid,handle));
			}
			else
			{
				if(cm->roleid)
				{
					cm->Send(sid,SelectRole(cm->roleid));
				}
				else
				{
					RoleInfo info;
					info.occupation = rand() % 10;
					if(info.occupation == 4)
						info.gender = 0;
					else if(info.occupation == 3)
						info.gender = 1;
					else
						info.gender = rand()%2;
					info.name.resize(cm->identity.size()*2);
					char * s = (char*)cm->identity.begin();
					char * d = (char*)info.name.begin();
					while(s != cm->identity.end())
					{
						*(d++) = *(s++);
						*(d++) = 0;
					}
					cm->Send(sid,CreateRole(cm->userid,0,info));
				}
			}
		}
		return;				
	}
};

};

#endif
