#ifndef __ONLINEGAME_GS_GLOBAL_MANAGER_H__
#define __ONLINEGAME_GS_GLOBAL_MANAGER_H__

#include "world.h"
#include <string>

class global_world_manager : public world_manager
{
protected:
	world  _plane;  
	MsgQueueList _msg_queue; 
	std::string _restart_shell;
	player_cid   _cid;
	cs_user_map alignment_list[2];
	int align_list_lock;
	bool InitNetClient(const char * gmconf);
	friend class global_world_message_handler;
public:
	global_world_manager()
	{}
	int Init(const char * gmconf_file,const char * servername);
	virtual void Heartbeat();
public:
	virtual void RestartProcess();
	virtual bool InitNetIO(const char * servername);
	virtual void GetPlayerCid(player_cid & cid);
	virtual int GetServerNear(const A3DVECTOR & pos) const;
	virtual int GetServerGlobal(const A3DVECTOR & pos) const;
	virtual gplayer* FindPlayer(int uid, int & world_index); 
	virtual world * GetWorldByIndex(size_t index);
	virtual size_t GetWorldCapacity();
	virtual void HandleSwitchRequest(int lid,int uid, int sid,int source, const instance_key & key);
	virtual int GetOnlineUserNumber();
	virtual void GetLogoutPos(gplayer_imp * pImp, int &world_tag, A3DVECTOR & pos);
	virtual void SwitchServerCancel(int link_id,int user_id, int localsid);
	virtual void UserLogin(int cs_index,int cs_sid,int uid,const void * auth_data, size_t auth_size);
	virtual bool IsUniqueWorld();
	virtual bool TriggerSpawn(int sid);
	virtual bool ClearSpawn(int sid);
	virtual world_message_handler * CreateMessageHandler();
	virtual void AddPlayerAlignmentNode(gplayer *pPlayer,int alignment);
	virtual void DelPlayerAlignmentNode(gplayer *pPlayer,int alignment);
	virtual void SendPlayerAlignmentChat(int alignment,const void* buf,size_t size,int channel,const void* data,size_t dsize,int id,int level);

public:
	virtual int SendRemotePlayerMsg(int uid, const MSG & msg);
	virtual void SendRemoteMessage(int id, const MSG & msg);
	virtual int  BroadcastSvrMessage(const rect & rt,const MSG & message,float extend_size);
	virtual void PostMessage(world * plane, const MSG & msg); 
	virtual void PostMessage(world * plane, const MSG & msg,int latancy);
	virtual void PostMessage(world * plane, const XID * first, const XID * last, const MSG & msg);
	virtual void PostPlayerMessage(world * plane, int * player_list, size_t count, const MSG & msg);
	virtual void PostMultiMessage(world * plane,abase::vector<gobject*,abase::fast_alloc<> > &list, const MSG & msg);
};

class global_world_message_handler : public world_message_handler
{
protected:
	global_world_manager * _manager;
	world * _plane;
	virtual ~global_world_message_handler(){}
	int PlayerComeIn(world * pPlane,const MSG &msg);
public:
	global_world_message_handler(global_world_manager * pManager, world * plane):_manager(pManager),_plane(plane){}
	virtual int HandleMessage(world * pPlane, const MSG& msg);
	virtual int RecvExternMessage(int msg_tag,const MSG & msg);
};

#endif

