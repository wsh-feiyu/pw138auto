#ifndef __ONLINEGAME_COMMON_MESSAGE_H__
#define __ONLINEGAME_COMMON_MESSAGE_H__

#include <stdlib.h>
#include "ASSERT.h"
#include <amemory.h>
struct MSG 
{
	int 	message;	//ÏûÏ¢µÄÀàÐÍ
	struct XID target;	//ÊÕÏûÏ¢µÄÄ¿±ê£¬¿ÉÄÜÊÇ·þÎñÆ÷£¬Íæ¼Ò£¬ÎïÆ·£¬NPCµÈ
	struct XID source;	//´ÓÄÄÀï·¢¹ýÀ´µÄ£¬¿ÉÄÜµÄidºÍÉÏÃæÒ»Ñù
	A3DVECTOR pos;		//ÏûÏ¢·¢³öÊ±µÄÎ»ÖÃ£¬ÓÐµÄÏûÏ¢¿ÉÄÜÎ»ÖÃ²¢ÎÞ×÷ÓÃ
	int	ttl;		//time to live,Õâ¸öÖµÈç¹ûÐ¡ÓÚ0£¬ÄÇÃ´¾Í²»»á½øÐÐÔÙ´Î×ª·¢ÁË
	int	param;		//Ò»¸ö²ÎÊý£¬Èç¹ûÕâ¸ö²ÎÊý¹»ÓÃ£¬ÄÇÃ´¾ÍÊ¹ÓÃÕâ¸ö²ÎÊý
	int	param2;		//µÚ¶þ²ÎÊý£¬Õâ¸ö²ÎÊýÊÇÐÂ¼ÓµÄ£¬ÒòÎª·¢ÏÖ³£³£ÐèÒªµÚ¶þ²ÎÊý
	size_t 	content_length;	//ÏûÏ¢µÄ¾ßÌåÊý¾Ý³¤¶È
	const void * content;	//ÏûÏ¢µÄ¾ßÌåÊý¾Ý ÍøÂçÉÏ´«²¥Ê±Õâ¸ö×Ö¶ÎÎÞÐ§
private:
	enum {FAST_ALLOC_LEN = 128};
	friend void * SerializeMessage(const MSG &);
	friend void FreeMessage(MSG *);
};

inline void * SerializeMessage(const MSG & msg)
{
	void * buf;
	size_t length = msg.content_length;
	if(length <= MSG::FAST_ALLOC_LEN)
	{
	//	printf("%d %dalloced\n",sizeof(MSG) + length,msg.message);
		buf = abase::fast_allocator::align_alloc(sizeof(MSG) + length);		//±ØÐë¶ÔÆë£¬¿¼ÂÇ¶à¸ömsg
		memcpy(buf,&msg,sizeof(MSG));
		if(length)
		{
			memcpy((char*)buf + sizeof(MSG),msg.content,length);
		}
	}
	else
	{
		buf = abase::fast_allocator::raw_alloc(sizeof(MSG) + length);
		memcpy(buf,&msg,sizeof(MSG));
		memcpy((char*)buf + sizeof(MSG),msg.content,msg.content_length);
	}
	return buf;
}

inline MSG * DupeMessage(const MSG & msg)
{
	MSG * pMsg = (MSG*)SerializeMessage(msg);
	pMsg->content = ((char*)pMsg) + sizeof(MSG);
	return pMsg;
}

inline void FreeMessage(MSG * pMsg)
{
//	ASSERT(pMsg->content == ((char*)pMsg) + sizeof(MSG)); ÕâÀï²»ÅÐ¶ÏÁË,ÃâµÃÇ°ÃæÅÐ¶ÏÁËÕâÀïÈÔÈ»·Ç·¨,·´ÕýÕâÀïÃ»ÓÐ³öÏÖ¹ý´íÎó
	size_t length = pMsg->content_length;
	if(length <= MSG::FAST_ALLOC_LEN)
	{
		abase::fast_allocator::align_free(pMsg, sizeof(MSG) + length);
	}
	else
	{
		abase::fast_allocator::raw_free(pMsg);
	}
}
inline void BuildMessage(MSG & msg, int message, const XID &target, const XID & source,
			const A3DVECTOR & pos,int param = 0,
			const void * content = NULL,size_t content_length = 0, int param2 = 0)
{
	msg.message = message;
	msg.target = target;
	msg.source = source;
	msg.pos = pos;
	msg.ttl = 2;
	msg.param = param;
	msg.param2 = param2;
	msg.content_length = content_length;
	msg.content = content;
}

enum
{
//	normal message
	GM_MSG_NULL,				//¿ÕÏûÏ¢
	GM_MSG_FORWARD_USERBC,			//×ª·¢µÄÓÃ»§¹ã²¥
	GM_MSG_FORWARD,				//×ª·¢µÄÏûÏ¢£¬ÄÚÈÝÓ¦¸Ã×÷ÎªÒ»ÌõÐÂµÄÏûÏ¢ÄÚÈÝÀ´½âÊÍ
	GM_MSG_FORWARD_BROADCAST,		//×ª·¢µÄÏûÏ¢¹ã²¥ÏûÏ¢,contentÊÇÁíÍâÒ»ÌõÍêÕûµÄÏûÏ¢
	GM_MSG_USER_GET_INFO,			//ÓÃ»§È¡µÃ±ØÒªµÄÊý¾Ý

//5
	GM_MSG_IDENTIFICATION,			//·þÎñÆ÷¸æÖª×Ô¼ºµÄÉí·Ý,Ô­µÄÀàÐÍ±ØÐëÊÇserver²¢ÇÒidÊÇËûµÄ·ûºÅ
	GM_MSG_SWITCH_GET,			//È¡µÃÓÃ»§Êý¾Ý,·þÎñÆ÷ÇÐ»»£¬È¡µÃÓÃ»§Êý¾Ý paramÊÇ tag,contentÊÇkey
	GM_MSG_SWITCH_USER_DATA,		//ÓÃ»§Êý¾Ý,SWITCH_GETµÄ»ØÓ¦
	GM_MSG_SWITCH_NPC,			//NPCÇÐ»»·þÎñÆ÷
	GM_MSG_USER_MOVE_OUTSIDE,		//ÓÃ»§ÔÚ±ß½çÒÆ¶¯

//10	
	GM_MSG_USER_NPC_OUTSIDE,		//NPCÔÚ±ß½ç´¦ÒÆ¶¯£¬²»Í¬Ö®´¦ÔÚÓÚNPC²»ÐèÒªÈ¡µÃÐÂ¿´µ½ÇøÓòµÄ¶ÔÏó
	GM_MSG_ENTER_WORLD,			//¸øcontrollerµÄ£¬±íÊ¾ÓÃ»§ÒÑ¾­½øÈëÁËÊÀ½ç
	GM_MSG_ATTACK,				//Ä¿±êºÍÔ´¶¼±ØÐëÊÇ¸öÌå
	GM_MSG_SKILL,				//Ä¿±êºÍÔ´¶¼±ØÐëÊÇ¸öÌå
	GM_MSG_PICKUP,				//¼ðÆðÎïÆ·,Ä¿±êÒ»°ãÊÇÎïÆ·

//15
	GM_MSG_FORCE_PICKUP,			//Ç¿ÖÆ¼ñÆðÎïÆ·£¬²»Ð£ÑéËùÊéÕßIDºÍ×é¶ÓID
	GM_MSG_PICKUP_MONEY,			//ÎïÆ·Í¨ÖªÓÃ»§¼ðµ½Ç® paramÊÇÇ®Êý  contentÊÇË­¶ªÆúµÄ
	GM_MSG_PICKUP_TEAM_MONEY,		//ÎïÆ·Í¨Öª¶Ó³¤¼ðµ½Ç® paramÊÇÇ®Êý  contentÊÇË­¶ªÆúµÄ
	GM_MSG_RECEIVE_MONEY,			//Í¨ÖªÍæ¼ÒµÃµ½Ç®£¨¿ÉÄÜÊÇ×é¶Ó)
	GM_MSG_PICKUP_ITEM,			//ÎïÆ·Í¨ÖªÓÃ»§¼ðµ½ÎïÆ· paramÊÇ palyer_id | 0x80000000(Èç¹û×é¶Ó£©

//20
	GM_MSG_ERROR_MESSAGE,			//ÈÃplayer·¢ËÍÒ»¸öerror message
	GM_MSG_NPC_SVR_UPDATE,			//NPC·¢ÉúÁË·þÎñÆ÷ÇÐ»»£¬Õâ¸öÏûÏ¢Ö»·¢¸ø´¦ÓÚÒÆ×ß×´Ì¬µÄÔ­ÉúNPC
	GM_MSG_EXT_NPC_DEAD,			//Íâ²¿µÄNPCµÄËÀÍöÏûÏ¢(ÕæÕýÉ¾³ý)£¬Õâ¸öÏûÏ¢Ö»·¢¸ø´¦ÓÚÒÆ×ß×´Ì¬µÄÔ­ÉúNPC
	GM_MSG_EXT_NPC_HEARTBEAT,		//Íâ²¿NPCµÄÐÄÌø£¬ÓÃÓÚÅÐ¶ÏÊÇ·ñ³¬Ê± 
	GM_MSG_WATCHING_YOU,			//Ö÷¶¯¹ÖÎï¼¤»îµÄÏûÏ¢,ÓÉÍæ¼Ò»ònpc·¢³ö£¬ºóÃæÊÇÒ»¸öwatching_tµÄ½á¹¹

//25
//	AGGRO  message 
	GM_MSG_GEN_AGGRO,			//Éú³Éaggro£¬ºóÃæ¸½¼ÓÁËÒ»¸öaggro_info_tµÄ½á¹¹
	GM_MSG_TRANSFER_AGGRO,			//aggroµÄ´«ËÍ Ä¿Ç°Ö»´«ËÍµÚÒ»Î» contentÊÇÒ»¸öXID,Èç¹û¸ÃXIDµÄidÎª-1    ÔòÇå¿Õ³ðºÞÁÐ±í paramÊÇ¸ÃÈË³ðºÞÖµ
	GM_MSG_AGGRO_ALARM,			//aggro¾¯±¨£¬µ±ÊÜµ½¹¥»÷Ê±»á·¢ËÍ£¬ºóÃæ¸½¼ÓÁËÒ»¸öaggro_alarm_tÎ´Ê¹ÓÃ
	GM_MSG_AGGRO_WAKEUP,			//aggro¾¯±¨£¬½«ÐÝÃßµÄ¹ÖÎï¾ªÐÑ,ºóÃæ¸½¼ÓÁËÒ»¸öaggro_alarm_tÎ´Ê¹ÓÃ
	GM_MSG_AGGRO_TEST,			//aggro²âÊÔ,Ö»ÓÐµ±·¢ËÍÕßÔÚaggroÁÐ±íÖÐ£¬²Å»áÒý·¢ÐÂµÄaggro£¬ºóÃæ¸½¼ÓÁËÒ»¸öaggro_info_tÎ´Ê¹ÓÃ
	
//30
	GM_MSG_OBJ_SESSION_END,			//¶ÔÏóµÄsessionÍê³É
	GM_MSG_OBJ_SESSION_REPEAT,		//±íÊ¾sessionÒª¼ÌÐøÖ´ÐÐ 
	GM_MSG_OBJ_ZOMBIE_END,			//±íÊ¾Òª½áÊø½©Ê¬×´Ì¬
	GM_MSG_EXPERIENCE,			//µÃµ½¾­ÑéÖµ	content ÊÇÒ»¸ömsg_exp_t
	GM_MSG_GROUP_EXPERIENCE,		//µÃµ½×é¶Ó¾­ÑéÖµ conennt ÊÇ¶à¸ömsg_grp_exp_t , param Ôì³ÉµÄ×ÜÉËº¦
	
//35
	GM_MSG_TEAM_EXPERIENCE,			//µÃµ½×é¶Ó¾­ÑéÖµ conennt ÊÇmsg_exp_t ³¬¹ý¾àÀë¾­ÑéÖµ»á±»ºöÂÔ param ÊÇÉ±ËÀµÄnpcid Èç¹Îª0Ôò²»ÊÇ±¾¶ÓÎéÉ±ËÀµÄ
	GM_MSG_QUERY_OBJ_INFO00,		//È¡µÃ¶ÔÏóµÄinfo00 paramÊÇ·¢ËÍÕßµÄsid ,contentÊÇÒ»¸öint´ú±ícs_index
	GM_MSG_HEARTBEAT,			//·¢¸ø×Ô¼ºµÄÐÄÌøÏûÏ¢  ²ÎÊýÊÇÕâ´ÎHeartbeatµÄÃëÊý
	GM_MSG_HATE_YOU,
	GM_MSG_TEAM_INVITE,			//ÇëÇóÄ³ÈË¼ÓÈë¶ÓÎéparamÊÇteamseq, contentÊÇÒ»¸öint ±íÊ¾pickup_flag

//40	
	GM_MSG_TEAM_AGREE_INVITE,		//±»ÑûÇëÈËÍ¬Òâ¼ÓÈë¶ÓÎé contentÊÇÒ»¸öint(±íÊ¾Ö°Òµ)+ team_mutable_prop
	GM_MSG_TEAM_REJECT_INVITE,		//¾Ü¾ø¼ÓÈëÑûÇë
	GM_MSG_JOIN_TEAM,			//¶Ó³¤Í¬ÒâÄ³ÈË¼ÓÈë¶ÓÎé param¸ßÎ»ÊÇ¼ñÈ¡·½Ê½ paramµÍÎ»ÊÇ¶ÓÔ±¸öÊý£¬contentÊÇmember_entryµÄ±í 
	GM_MSG_JOIN_TEAM_FAILED,		//¶ÔÏóÎÞ·¨¼ÓÈë¶ÓÎé£¬Ó¦¸Ã´Ó¶ÓÎéÖÐÈ¥³ý
	GM_MSG_MEMBER_NOTIFY_DATA,		//×é¶Ó³ÉÔ±Í¨ÖªÆäËûÈË×Ô¼ºµÄ»ù´¡ÐÅÏ¢ content ÊÇÒ»¸öteam_mutable_prop

//45	
	GM_MSG_NEW_MEMBER,			//leaderÍ¨ÖªÐÂ³ÉÔ±¼ÓÈë£¬contentÊÇÒ»¸ömember_entry list paramÊÇÊýÁ¿
	GM_MSG_LEAVE_PARTY_REQUEST,
	GM_MSG_LEADER_CANCEL_PARTY,
	GM_MSG_MEMBER_NOT_IN_TEAM,
	GM_MSG_LEADER_KICK_MEMBER,

//50	
	GM_MSG_MEMBER_LEAVE,
	GM_MSG_LEADER_UPDATE_MEMBER,
	GM_MSG_GET_MEMBER_POS,			//ÒªÇó¶ÓÓÑ·¢ËÍÎ»ÖÃ paramÊÇ·¢ËÍÕßµÄsid ,contentÊÇÒ»¸öint´ú±ícs_index
	GM_MSG_QUERY_PLAYER_EQUIPMENT,		//È¡µÃÌØ¶¨Íæ¼ÒµÄÊý¾Ý£¬ÒªÇóÆ½Ãæ¾àÀëÔÚÒ»¶¨·¶Î§Ö®ÄÚparamÊÇ·¢ËÍÕßµÄsid ,contentÊÇÒ»¸öint´ú±ícs_index
	GM_MSG_TEAM_PICKUP,			//¶ÓÓÑ·ÖÅäµ½ÎïÆ·£¬ param ÊÇ type, content ÊÇcount

//55	
	GM_MSG_TEAM_CHAT,			//×é¶ÓÁÄÌì param ÊÇchannel, content ÊÇÄÚÈÝ
	GM_MSG_SERVICE_REQUEST,			//playerÒªÇó·þÎñµÄÏûÏ¢ param ÊÇ·þÎñÀàÐÍ content ÊÇ¾ßÌåÊý¾Ý ¾
	GM_MSG_SERVICE_DATA,			//·þÎñµÄÊý¾Ýµ½´ï param ÊÇ·þÎñÀàÐÍ  content ÊÇ ¾ßÌåÊý¾Ý
	GM_MSG_SERVICE_HELLO,			//player Ïò·þÎñÉÌÎÊºÃ  param ÊÇ player×Ô¼ºµÄfaction
	GM_MSG_SERVICE_GREETING,		//·þÎñÉÌ½øÐÐ»Ø»° ¿ÉÄÜÐèÒªÔÚÀïÃæ·µ»Ø·þÎñÁÐ±í$$$$(ÏÖÔÚÎ´×ö)

//60	
	GM_MSG_SERVICE_QUIERY_CONTENT,		//È¡µÃ·þÎñÄÚÈÝ 	 param ÊÇ·þÎñÀàÐÍ, content¿É¿´×÷pair<cs_index,sid>
	GM_MSG_EXTERN_OBJECT_APPEAR,		//content ÊÇextern_object_manager::object_appear
	GM_MSG_EXTERN_OBJECT_DISAPPEAR,		//ÏûÊ§»òÕß
	GM_MSG_EXTERN_OBJECT_REFRESH,		//¸üÐÂÎ»ÖÃºÍÑªÖµ£¬paramÖÐ±£´æµÄÊÇÑªÖµ 
	GM_MSG_USER_APPEAR_OUTSIDE,		//ÓÃ»§ÔÚÍâÃæ³öÏÖ£¬Òª·¢ËÍ±ØÒªµÄÊý¾Ý¸ø¸ÃÍæ¼Ò£¬content ÀïÊÇsid,paramÊÇlinkd id

//65
	GM_MSG_FORWARD_BROADCAST_SPHERE,	//×ª·¢µÄÏûÏ¢¹ã²¥ÏûÏ¢,contentÊÇÁíÍâÒ»ÌõÍêÕûµÄÏûÏ¢
	GM_MSG_FORWARD_BROADCAST_CYLINDER,	//×ª·¢µÄÏûÏ¢¹ã²¥ÏûÏ¢,contentÊÇÁíÍâÒ»ÌõÍêÕûµÄÏûÏ¢
	GM_MSG_FORWARD_BROADCAST_TAPER,		//×ª·¢µÄÏûÏ¢¹ã²¥ÏûÏ¢,contentÊÇÁíÍâÒ»ÌõÍêÕûµÄÏûÏ¢
	GM_MSG_ENCHANT,				//Ê¹ÓÃ¸¨ÖúÄ§·¨
	GM_MSG_ENCHANT_ZOMBIE,			//Ê¹ÓÃ¸¨ÖúÄ§·¨,×¨ÃÅ¸øËÀÈËÓÃµÄ

//70
	GM_MSG_OBJ_SESSION_REPEAT_FORCE,	//±íÊ¾sessionÒªrepeat £¬ºóÃæ¼´Ê¹ÓÐÈÎÎñÒ²Òª¼ÌÐøÖ´ÐÐ
	GM_MSG_NPC_BE_KILLED,			//ÏûÏ¢·¢¸øÉ±ËÀnpcµÄÍæ¼Ò£¬param ±íÊ¾±»É±ËÀnpcµÄÀàÐÍ contentÊÇNPCµÄ¼¶±ð
	GM_MSG_NPC_CRY_FOR_HELP,		//npc ½øÐÐÇó¾È²Ù×÷
	GM_MSG_PLAYER_TASK_TRANSFER,		//ÈÎÎñÔÚplayerÖ®¼ä½øÐÐ´«ËÍºÍÍ¨Ñ¶µÄº¯Êý
	GM_MSG_PLAYER_BECOME_INVADER,		//³ÉÎª·ÛÃû msg.param ÊÇÔö¼ÓµÄÊ±¼ä

//75
	GM_MSG_PLAYER_BECOME_PARIAH,		//³ÉÎªºìÃû 
	GM_MSG_FORWARD_CHAT_MSG,		//×ª·¢µÄÓÃ»§ÁÄÌìÐÅÏ¢,paramÊÇrlevel,sourceÊÇXID(-channel,self_id)
	GM_MSG_QUERY_SELECT_TARGET,		//È¡µÃ¶ÓÓÑÑ¡ÔñµÄ¶ÔÏó
	GM_MSG_NOTIFY_SELECT_TARGET,		//È¡µÃ¶ÓÓÑÑ¡ÔñµÄ¶ÔÏó
	GM_MSG_SUBSCIBE_TARGET,			//ÒªÇó¶©ÔÄÒ»¸ö¶ÔÏó

//80
	GM_MSG_UNSUBSCIBE_TARGET,		//ÒªÇó¶©ÔÄÒ»¸ö¶ÔÏó
	GM_MSG_SUBSCIBE_CONFIRM,		//È·ÈÏ¶©ÔÄÊÇ·ñ´æÔÚ
	GM_MSG_PRODUCE_MONEY,			//Í¨ÖªÏµÍ³²úÉú½ðÇ® ·¢ËÍÔ´ÊÇËùÊôÕß£¬paramÊÇ×éid£¬ contentÊÇÇ®Êý
	GM_MSG_PRODUCE_MONSTER_DROP,		//Í¨ÖªÏµÍ³²úÉú¹ÖÎïµôÂäÎïÆ·ºÍ½ðÇ®£¬ ·¢ËÍÔ´ÊÇËùÊôÕß£¬paramÊÇmoney£¬ content ÊÇ struct { int team_id; int team_seq;int npc_id;int item_count; int item[];}
	GM_MSG_GATHER_REQUEST,			//ÇëÇóÊÕ¼¯Ô­ÁÏ£¬  param ÊÇÍæ¼ÒµÄfaction, content ·Ö±ðÊÇÍæ¼Ò¼¶±ð¡¢²É¼¯¹¤¾ßºÍÈÎÎñID

//85
	GM_MSG_GATHER_REPLY,			//Í¨Öª¿ÉÒÔ½øÐÐ²É¼¯  param ÊÇ²É¼¯ÐèÒªµÄÊ±¼ä
	GM_MSG_GATHER_CANCEL,			//È¡Ïû²É¼¯
	GM_MSG_GATHER,				//½øÐÐ²É¼¯£¬ÒªÇóÈ¡µÃÎïÆ·
	GM_MSG_GATHER_RESULT,			//²É¼¯Íê³É£¬param ÄÚÊÇ²É¼¯µ½µÄÎïÆ·id, contentÊÇÊýÁ¿ ºÍ¿ÉÄÜ¸½¼ÓµÄÈÎÎñID
	GM_MSG_EXTERN_HEAL,			//¸øÄ³Ä³¶ÔÏó¼ÓÑªµÄÏûÏ¢

//90
	GM_MSG_INSTANCE_SWITCH_GET,		//È¡µÃÓÃ»§Êý¾Ý,·þÎñÆ÷ÇÐ»»£¬È¡µÃÓÃ»§Êý¾Ý ÓÃÓÚ¸±±¾¼äµÄÇÐ»» paramÊÇkey
	GM_MSG_INSTANCE_SWITCH_USER_DATA,	//ÓÃ»§Êý¾Ý,SWITCH_SWITCH_GETµÄ»ØÓ¦
	GM_MSG_EXT_AGGRO_FORWARD,		//Í¨ÖªÔ­Éúnpc½øÐÐ³ðºÞ×ª·¢ param ÊÇrage´óÐ¡£¬ contentÊÇ²úÉú³ðºÞµÄid
	GM_MSG_TEAM_APPLY_PARTY,		//ÉêÇë½øÈë¶ÓÎéÑ¡Ïî
	GM_MSG_TEAM_APPLY_REPLY,		//ÉêÇë³É¹¦»Ø¸´ ÆäÖÐµÄparamÊÇseq	

//95
	GM_MSG_QUERY_INFO_1,			//²éÑ¯INFO1£¬¿ÉÒÔ·¢¸øÍæ¼Ò»òÕßNPC,paramµÄÄÚÈÝÊÇcs_index,contentÊÇsid
	GM_MSG_CON_EMOTE_REQUEST,		//½øÐÐÐ­Í¬¶¯×÷µÄÇëÇó param ÊÇ action
	GM_MSG_CON_EMOTE_REPLY,			//½øÐÐÐ­Í¬¶¯×÷µÄ»ØÓ¦ param ÊÇactionºÍÍ¬ÒâÓë·ñµÄÁ½¸ö×Ö½ÚµÄ×éºÏ
	GM_MSG_TEAM_CHANGE_TO_LEADER,		//Í¨Öª±ðÈËÒª³ÉÎªleader
	GM_MSG_TEAM_LEADER_CHANGED,		//Í¨Öª¶ÓÓÑ¶Ó³¤µÄ¸Ä±ä

//100
	GM_MSG_OBJ_ZOMBIE_SESSION_END,		//ËÀÍöºó½øÐÐsessionµÄ²Ù×÷£¬ÆäËû¶¨ÒåºÍÕý³£µÄsession²Ù×÷Ò»Ñù
	GM_MSG_QUERY_PERSONAL_MARKET_NAME,	//È¡µÃ°ÚÌ¯µÄÃû×Ö£¬paramÊÇ·¢ËÍÕßµÄsid ,contentÊÇÒ»¸öint´ú±ícs_index
	GM_MSG_HURT,				//¶ÔÏó²úÉúÉËº¦ content Èç¹ûÓÐ¶«Î÷£¬±íÊ¾ÊÇ·Ç·¨¹¥»÷
	GM_MSG_DEATH,				//Ç¿ÐÐÈÃ¶ÔÏóËÀÍö
	GM_MSG_PLANE_SWITCH_REQUEST,		//ÇëÇó¿ªÊ¼´«ËÍ£¬contentÊÇkey£¬Èç¹û½øÐÐ´«ËÍ£¬Ôò·µ»Ø SWITCH_REPLAY

//105
	GM_MSG_PLANE_SWITCH_REPLY,		//´«ËÍÇëÇó±»È·ÈÏ£¬contentÊÇkey
	GM_MSG_SCROLL_RESURRECT,		//¾íÖá¸´»î  param±íÊ¾¸´»îÕßÊÇ·ñ¿ªÆôÁËpvpÄ£Ê½1±íÊ¾¿ªÆôÁË
	GM_MSG_LEAVE_COSMETIC_MODE,		//ÍÑÀëÕûÈÝ×´Ì¬
	GM_MSG_DBSAVE_ERROR,			//Êý¾Ý¿â±£´æ´íÎó
	GM_MSG_SPAWN_DISAPPEAR,			//Í¨ÖªNPCºÍÎïÆ·ÏûÊ§ paramÊÇcondition

//110
	GM_MSG_PET_CTRL_CMD,			//Íæ¼Ò·¢À´µÄ¿ØÖÆÏûÏ¢»áÓÃÕâ¸öÏûÏ¢·¢¸ø³èÎï
	GM_MSG_ENABLE_PVP_DURATION,		//¼¤»îPVP×´Ì¬
	GM_MSG_PLAYER_KILLED_BY_NPC,		//Íæ¼Ò±»NPCÉ±ËÀºóNPCµÄÂß¼­
	GM_MSG_PLAYER_DUEL_REQUEST,             //Íæ¼Ò·¢³öÒªÇóduelµÄÇëÇó
	GM_MSG_PLAYER_DUEL_REPLY,               //Íæ¼Ò»ØÓ¦duelµÄÇëÇó£¬paramÊÇÊÇ·ñ´ðÓ¦duel

//115
	GM_MSG_PLAYER_DUEL_PREPARE,      	//¾ö¶·×¼±¸¿ªÊ¼ 3Ãëµ¹¼ÆÊ±ºó¿ªÊ¼
	GM_MSG_PLAYER_DUEL_START,               //¾ö¶·¿ªÊ¼ 
	GM_MSG_PLAYER_DUEL_CANCEL,		//Í£Ö¹¾ö¶·
	GM_MSG_PLAYER_DUEL_STOP,		//¾ö¶·½áÊø
	GM_MSG_DUEL_HURT,			//PVP¶ÔÏó²úÉúÉËº¦content ±»ºöÂÔ

//120
	GM_MSG_PLAYER_BIND_REQUEST,		//ÇëÇóÆïÔÚ±ðÈËÉíÉÏ
	GM_MSG_PLAYER_BIND_INVITE,		//ÑûÇë±ðÈËÆïÔÚ×Ô¼ºÉíÉÏ
	GM_MSG_PLAYER_BIND_REQUEST_REPLY,	//ÇëÇóÆïµÄ»ØÓ¦
	GM_MSG_PLAYER_BIND_INVITE_REPLY,	//ÑûÇëÆïµÄ»ØÓ¦
	GM_MSG_PLAYER_BIND_PREPARE,		//×¼±¸¿ªÊ¼Á¬½Ó

//125
	GM_MSG_PLAYER_BIND_LINK,		//Á¬½Ó¿ªÊ¼
	GM_MSG_PLAYER_BIND_STOP,		//Í£Ö¹Á¬½Ó
	GM_MSG_PLAYER_BIND_FOLLOW,		//ÒªÇóÍæ¼Ò¸úËæ
	GM_MSG_QUERY_EQUIP_DETAIL,		//param Îªfaction, content Îªcs_index ºÍcs_sid
	GM_MSG_PLAYER_RECALL_PET,		//ÈÃÍæ¼ÒÇ¿ÖÆÏû³ýÕÙ»½×´Ì¬

//130
	GM_MSG_CREATE_BATTLEGROUND,		//ÒªÇóÕ½³¡·þÎñÆ÷´´½¨Ò»¸öÕ½³¡µÄÏûÏ¢£¬Ö÷ÒªÓÃÓÚ²âÊÔ
	GM_MSG_BECOME_TURRET_MASTER,		//³ÉÎª¹¥³Ç³µµÄmaster,paramÊÇtid, content ÊÇfaction
	GM_MSG_REMOVE_ITEM,			//É¾³ýÒ»¸öÎïÆ·µÄÏûÏ¢£¬ÓÃÓÚ¹¥³Ç³µ¿ØÖÆºóµÄÎïÆ·¼õÉÙ paramÊÇtid
	GM_MSG_NPC_TRANSFORM,			//NPC±äÐÎÐ§¹û£¬contentÀï±£´æ ÖÐ¼ä×´Ì¬£¬ÖÐ¼äÊ±¼ä ÖÐ¼ä±êÖ¾ ×îºó×´Ì¬
	GM_MSG_NPC_TRANSFORM2,			//NPC±äÐÎÐ§¹û2£¬param ÊÇÄ¿±êID Èç¹û±¾À´¾ÍºÍÄ¿±êIDÒ»ÖÂÁË£¬ÄÇÃ´¾Í²»±äÐÎÁË

//135
	GM_MSG_TURRET_NOTIFY_LEADER,		//¹¥³Ç³µÍ¨Öªleader×Ô¼º´æÔÚ£¬ÈÃÆäÎÞ·¨ÔÙ´Î½øÐÐÕÙ»½
	GM_MSG_PET_RELOCATE_POS,		//³èÎïÒªÇóÖØÐÂ¶¨Î»×ø±ê
	GM_MSG_PET_CHANGE_POS,			//Ö÷ÈËÐÞ¸ÄÁË³èÎïµÄ×ø±ê
	GM_MSG_PET_DISAPPEAR,			//Êý¾Ý²»ÕýÈ·,»òÕßÆäËüÇé¿ö,Ö÷ÈËÒªÇó³èÎïÏûÊ§
	GM_MSG_PET_NOTIFY_HP,			//³èÎïÍ¨ÖªÖ÷ÈË£¬¸æÖª×Ô¼ºµÄÑªÁ¿ param ÊÇ stamp,content ÊÇfloat hp ratio

//140
	GM_MSG_PET_NOTIFY_DEATH,		//³èÎïÍ¨ÖªÖ÷ÈË×Ô¼ºµÄËÀÍö
	GM_MSG_PET_MASTER_INFO,			//Ö÷ÈËÍ¨Öª³èÎï×Ô¼ºµÄÊý¾Ý
	GM_MSG_PET_LEVEL_UP,			//Ö÷ÈËÍ¨Öª³èÎïÉý¼¶ÁË ,contentÊÇ level
	GM_MSG_PET_HONOR_MODIFY,		//Ö÷ÈËÍ¨Öª³èÎïµÄÖÒ³Ï¶È·¢Éú±ä»¯
	GM_MSG_MASTER_ASK_HELP,			//Ö÷ÈËÒªÇó³èÎï°ïÖú

//145	
	GM_MSG_PET_SET_COOLDOWN,		//³èÎïÍ¨ÖªÖ÷ÈËÉèÖÃÀäÈ´Ê±¼ä msg.paramÊÇ cooldown id, content ÊÇ msec
	GM_MSG_MOB_BE_TRAINED,			//¹ÖÎï±»Ñ±·þ£¬´«ËÍ³èÎïµ°¸øÊ©·¨Õß
	GM_MSG_PET_AUTO_ATTACK,			//Ö÷ÈËÍ¨Öª³èÎï×Ô¶¯¹¥»÷ msg.param ÊÇforce attack, contentÊÇÄ¿±ê
	GM_MSG_PET_SKILL_LIST,			//Ö÷ÈËÍ¨Öª³èÎïÐÂµÄ¼¼ÄÜÁÐ±í
	GM_MSG_SWITCH_FAILED,			//¸±±¾Í¨ÖªËµ´«ËÍÊ§°Ü
	
//150	
	GM_MSG_BUTLER_DISABLE,			//manager Í¨Öª¼ÒÔ°¹Ü¼ÒÏûÊ§
	GM_MSG_HOME_EDIT_BEGIN,			//Í¨ÖªÆäËûÍæ¼Ò¼ÒÔ°±à¼­¿ªÊ¼
	GM_MSG_PLAYER_ENTER_HOME,		//Íæ¼ÒÏë´Ó´óÊÀ½ç½øÈë¼ÒÔ° param ÊÇ tid
	GM_MSG_PLAYER_ENTER_HOME_RE,		//¼ÒÔ°»ØÓ¦
	GM_MSG_FULL_HURT,			//×ª·¢ÉËº¦ÐÅÏ¢£¬paramÊÇdamage, param2ÊÇ (invader << 8) + attacker_mode, contentÊÇattacker_info_t

//155
	GM_MSG_CHANGE_PK_STATUS,		//¸Ä±äÍæ¼Òpk×´Ì¬£¬paramÊÇ1(¿ªpk),2(±ä·ÛÃû),3(±äºìÃû)
	GM_MSG_CONTRIBUTION_TO_KILL_NPC, //Íæ¼ÒÉ±ËÀnpcºó£¬npc·¢ËÍ¸øÍæ¼ÒµÄÏûÏ¢,paramÊÇnpc wolrd_tag contentÊÇ½á¹¹msg_contribution_t
	GM_MSG_GROUP_CONTRIBUTION_TO_KILL_NPC,//¶ÓÎéÉ±ËÀnpcºó£¬npc·¢ËÍ¸øÍæ¼ÒµÄÏûÏ¢£¬paramÊÇnpc world_tag contentÊÇ½á¹¹msg_group_contribution_t
	GM_MSG_TRY_CLEAR_AGGRO, 	//Íæ¼Ò½øÈëÒþÉíºó£¬×ÔÉíÒþÉíµÈ¼¶´óÓÚNPCµÄ·´Òþ¼¶±ðÔòÇå³ýnpc¶Ô×Ô¼ºµÄ³ðºÞ£¬paramÊÇÍæ¼ÒµÄÒþÉíµÈ¼¶
	GM_MSG_EXCHANGE_POS,		//½»»»¼¼ÄÜÊ±£¬npc»òÕßÍæ¼Ò»Ø¸øÊ©·¨ÕßµÄÏûÏ¢£¬Í¨ÖªÆä¸Ä±äÎ»ÖÃ£¬ÎÞparam

//160
	GM_MSG_CONGREGATE_REQUEST,	//¼¯½áÇëÇó,²ÎÊýparam±íÊ¾¼¯½áÀàÐÍ,dataÎªmsg_congregate_req_t
	GM_MSG_REJECT_CONGREGATE,	//¼¯½áÏìÓ¦,¾Ü¾ø¼¯½á
	GM_MSG_REDUCE_CD,			//¼õÉÙ¼¼ÄÜcdµÄÏûÏ¢
	GM_MSG_TRANSFER_FILTER_DATA,		//filter×ªÒÆ£¬paramÊÇfilter¸öÊý£¬contentÊÇfilterÊý¾Ý
	GM_MSG_TRANSFER_FILTER_GET,		//filter×ªÒÆ, paramÊÇfilter_mask contentÊÇmsg_transfer_filter_get
//165
	GM_MSG_MASTER_NOTIFY_LAYER,		//Ö÷ÈËÍ¨Öª³èÎï×ÔÉílayer,²ÎÊýÊÇpetstamp dataÊÇchar layer
	GM_MSG_PLANT_PET_NOTIFY_DEATH,		//Ö²Îï³èÍ¨ÖªÖ÷ÈËËÀÍö£¬²ÎÊýÊÇpet_stamp
	GM_MSG_PLANT_PET_NOTIFY_HP,			//Ö²Îï³èÍ¨ÖªÖ÷ÈËÐÅÏ¢£¬²ÎÊýÊÇpet_stamp£¬dataÊÇmsg_plant_pet_hp_notify
	GM_MSG_PLANT_PET_NOTIFY_DISAPPEAR,	//Ö²Îï³èÍ¨ÖªÖ÷ÈËÏûÊ§£¬²ÎÊýÊÇpet_stamp
	GM_MSG_PLANT_PET_SUICIDE,			//Ö÷ÈËÍ¨ÖªÖ²ÎïÊ¹Æä×Ô±¬£¬²ÎÊýÊÇpet_stamp
	
//170
	GM_MSG_DRAIN_HP_MP,				//Ê¹Ä¿±êÏûºÄhpºÍmp,dataÊÇmsg_hp_mp_t
	GM_MSG_EXCHANGE_HP,				//½»»»ÉúÃüÖµÊ±£¬Í¨ÖªÊ©·¨ÕßµÄÏûÏ¢£¬Ê¹Æä¸Ä±äÉúÃüÖµ,paramÊÇÉúÃüÖµ±ÈÀý

//GMËù²ÉÓÃµÄÏûÏ¢	
	GM_MSG_GM_GETPOS=600,			//È¡µÃÖ¸¶¨Íæ¼ÒµÄ×ø±ê param ÊÇ cs_index, content ÊÇsid
	GM_MSG_GM_MQUERY_MOVE_POS,		//GMÒªÇó²éÑ¯×ø±ê ÓÃÓÚÏÂÒ»²½Ìø×ªµ½Íæ¼Ò´¦ 
	GM_MSG_GM_MQUERY_MOVE_POS_REPLY,	//GMÒªÇó²éÑ¯×ø±êµÄ»ØÓ¦,ÓÃÓÚGMµÄÌø×ªÃüÁî contentÊÇµ±Ç°µÄinstance key
	GM_MSG_GM_RECALL,			//GMÒªÇó½øÐÐÌø×ª
	GM_MSG_GM_CHANGE_EXP,			//GMÔö¼Óexp ºÍsp , param ÊÇ exp , content ÊÇsp
	GM_MSG_GM_ENDUE_ITEM,			//GM¸øÓëÁËÈô¸ÉÎïÆ· £¬param ÊÇitem id, content ÊÇÊýÄ¿ 
	GM_MSG_GM_ENDUE_SELL_ITEM,		//GM¸øÓëÁËÉÌµêÀïÂôµÄÎïÆ·£¬ÆäËûÍ¬ÉÏ
	GM_MSG_GM_REMOVE_ITEM,			//GMÒªÇóÉ¾³ýÄ³Ð©ÎïÆ·£¬param ÊÇitem id, content ÊÇÊýÄ¿
	GM_MSG_GM_ENDUE_MONEY,			//GMÔö¼Ó»òÕß¼õÉÙ½ðÇ®
	GM_MSG_GM_RESURRECT,			//GMÒªÇó¸´»î
	GM_MSG_GM_OFFLINE,			//GMÒªÇóÏÂÏß 
	GM_MSG_GM_DEBUG_COMMAND,		//GMÒªÇóÏÂÏß 
	GM_MSG_GM_RESET_PP,			//GM½øÐÐÏ´µã²Ù×÷

	GM_MSG_MAX,

};

struct msg_usermove_t	//ÓÃ»§ÒÆ¶¯²¢ÇÒ¿çÔ½±ß½çµÄÏûÏ¢
{
	int cs_index;
	int cs_sid;
	int user_id;
	A3DVECTOR newpos;	//ÏûÏ¢ÀïÃæÓÐoldpos
	size_t leave_data_size;	//Àë¿ª·¢ËÍµÄÏûÏ¢´óÐ¡£¨¸ÃÏûÏ¢¸½¼ÓÔÚºóÃæ)
	size_t enter_data_size;	//Àë¿ª·¢ËÍµÄÏûÏ¢´óÐ¡£¨¸ÃÏûÏ¢¸½¼ÓÔÚºóÃæ)
};

struct msg_aggro_info_t
{
	XID source;		//Ë­Éú³ÉÁËÕâÐ©³ðºÞ
	int aggro;		//³ðºÞµÄ´óÐ¡
	int aggro_type;		//³ðºÞµÄÀàÐÍ
	int faction;		//¶Ô·½ËùÊôµÄÅÉÏµ
	int level;		//¶Ô·½µÄ¼¶±ð
};

struct msg_watching_t
{
	int level;		//Ô´µÄ¼¶±ð
	int faction;		//Ô´µÄÅÉÏµ
	int invisible_degree;	//Ô´µÄÒþÉíµÈ¼¶
};

struct msg_aggro_list_t
{
	int count;
	struct 
	{
		XID id;
		int aggro;
	}list[1];
};

struct msg_cry_for_help_t
{
	XID attacker;
	int lamb_faction;
	int helper_faction;
};

struct msg_aggro_alarm_t
{
	XID attacker;	//¹¥»÷Õß
	int rage;	
	int faction;	//·¢ËÍÕßµÄÅÉÏµ
	int target_faction;	//Ä¿±êµÄ½ÓÊÜÇó¾ÈÀàÐÍ
};

struct team_exp_entry
{
	int exp;
	int sp;
	XID who;
};

struct msg_exp_t
{
	int level;
	int exp;
	int sp;
};

struct msg_grp_exp_t
{
	int level;
	int exp;
	int sp;
	float rand;
};

struct msg_grpexp_t
{
	XID who;
	int damage;
	int reserve;
	/*
		×é¶ÓµÄÊý¾Ý½Ï¶à
		×é¶ÓµÄ¾­ÑéÓÉ¶à¸öÈËµÄÉËº¦×é³É
		ËùÒÔ¸½´øÁËËùÓÐÈËµÄÉËº¦ÁÐ±í,
		ÁÐ±íµÄµÚÒ»¸öÔªËØ·Ö±ðÔÚwho.type,who.id damageÀï±£´æÁË ¾­ÑéÖµ level/sp ºÍ¶ÓÎéµÄteam_seq
		ÆäÖÐwho.idµÄ¸ß16Î»Îª¼¶±ð£¬µÍ16Î»ÎªspµÄÊýÄ¿
		Õâ¸ö½á¹¹ÔÚnpc.cppÄÚ²¿µÄ¶ÔÏóÀàÐÍÎªTempDmgNode(±¸²é)

		Èç¹ûÊÇ¸Ã¶ÓÎéÔì³ÉÁË×î´óÉËº¦£¬ÔòÁÐ±íµÄµÚ¶þ¸öÔªËØ±£´æÁËÉ±ËÀµÄ¹ÖÎïÃû³ÆºÍ¼¶±ð
		ÆäÖÐwho.type ±£´ænpc tid,who.id ±£´æÁËÒ»¸öËæ»úÊý,Ê¹µÃ´ó¼ÒÈÎÎñ½±ÀøÒ»ÖÂ

		µÚ¶þ¸öÔªËØµÄdamage Ê¼ÖÕ±£´æ¹ÖÎïµÄÊÀ½çtag£¬ÎÞÂÛÊÇ·ñ¸Ã¶ÓÎéÔì³É×î´óÉËº¦
	*/
};

struct gather_reply
{
	int can_be_interrupted;
	int eliminate_tool;	//ÏûºÄ¹¤¾ßµÄID
};

struct gather_result
{
	int amount;
	int task_id;
	int eliminate_tool;		//Èç¹ûÉ¾³ýÎïÆ·Ôò¸½¼Ó´ËID
};

struct msg_pickup_t
{
	XID who;
	int team_seq;
};

struct msg_gen_money
{
	int team_id;
	int team_seq;
};

struct msg_npc_transform
{
	int id_in_build;
	int time_use;
	int flag;
	int id_buildup;
	enum 
	{
		FLAG_DOUBLE_DMG_IN_BUILD = 1,
	};
};

struct msg_pet_hp_notify
{
	float ratio;
	int   cur_hp;
	char  aggro_state;		//ÈýÖÖ³ðºÞ×´Ì¬  0 ±»¶¯ 1 Ö÷¶¯ 2 ·¢´ô
	char  stay_mode;		//Á½ÖÖ¸úËæ·½Ê½: 0 ¸úËæ£¬1¡¡Í£Áô
	char  combat_state;		//ÊÇ·ñÔÚÕ½¶·
};
struct msg_contribution_t
{
	int npc_id;				//NPCµÄÄ£°åid
	bool is_owner;			//ËùÊô
	float team_contribution;
	int team_member_count;
	float personal_contribution;
};

struct msg_group_contribution_t
{
	int npc_id;
	bool is_owner;
	int count;
	struct _list{
		XID xid;
		float contribution;
	}list[];
};

struct attack_ext_data
{
	bool orange;
	int attacker_mafia_id;
};

struct msg_congregate_req_t
{
	int world_tag;
	int level_req;
	int sec_level_req;
};

struct msg_reduce_cd_t
{
	int skill_id;
	int msec;
};

struct msg_transfer_filter_get_t
{
	int num;
	int period;
};

struct msg_pet_pos_t
{
	A3DVECTOR pos;
	char inhabit_mode;
};

struct msg_plant_pet_hp_notify
{
	float hp_ratio;
	int   cur_hp;
};

struct msg_hp_mp_t
{
	int hp;
	int mp;
};
#endif

