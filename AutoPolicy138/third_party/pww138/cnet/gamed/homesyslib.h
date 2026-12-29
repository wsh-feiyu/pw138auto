#ifndef __GNET_HOMESYSLIB_H
#define __GNET_HOMESYSLIB_H
namespace GNET
{
	// Lib function for gameserver
	bool ForwardHome1SysOP( unsigned int type,const void* pParams,size_t param_len,object_interface obj_if );
	bool ForwardHome2SysOP( unsigned int type,const void* pParams,size_t param_len,
														object_interface obj_if, int tid );
}
#endif
