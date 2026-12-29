
#ifndef __GNET_PRIVATECHAT_HPP
#define __GNET_PRIVATECHAT_HPP

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "conv_charset.h"
namespace GNET
{

class PrivateChat : public GNET::Protocol
{
	#include "privatechat"

	void Process(Manager *manager, Manager::Session::ID sid)
	{
		// TODO
		Octets msg_gbk;
		Octets srcname_gbk;
		CharsetConverter::conv_charset_u2g(msg,msg_gbk);
		CharsetConverter::conv_charset_u2g(src_name,srcname_gbk);
		printf("\nReceive privatechat from roleid %.*s(%d): %.*s\n",srcname_gbk.size(),(char*) srcname_gbk.begin(),
				srcroleid,msg_gbk.size(),(char*)msg_gbk.begin());
	}
};

};

#endif
