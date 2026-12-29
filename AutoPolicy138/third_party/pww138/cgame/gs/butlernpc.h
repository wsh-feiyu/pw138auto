#ifndef __ONLINEGAME_GS_SERVICE_NPC_H__
#define __ONLINEGAME_GS_SERVICE_NPC_H__

#include "servicenpc.h"

class butler_npc : public service_npc
{
	int _home_tid;
public:
DECLARE_SUBSTANCE(butler_npc);

public:
	butler_npc(){ _home_tid = 0;}
	~butler_npc();
	virtual void SetHomeTid(int tid) { _home_tid = tid;}
	virtual int  GetHomeTid() { return _home_tid;}
	virtual int MessageHandler(world * pPlane ,const MSG & msg);

};

#endif

