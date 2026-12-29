/*
 * 	处理连接服务器来的命令，主要是用户客户端发来的命令
 */
#ifndef __ONLINEGAME_GS_NETMSG_H__
#define __ONLINEGAME_GS_NETMSG_H__

#include <octets.h>
#include <common/packetwrapper.h>
#include <common/protocol_imp.h>
#include <sys/uio.h>
#include <hashmap.h>

#include <gsp_if.h>
#include "slice.h"

void handle_user_cmd(int cs_index,int sid,int user_id,const void * buf, size_t size);
void handle_user_msg(int cs_index,int sid, int uid, const void * msg, size_t size, const void * aux_data,size_t size2,char channel);
size_t handle_chatdata(int uid, const void * aux_data, size_t size, void * buffer, size_t len);
void trade_end(int trade_id, int role1,int role2,bool need_read1,bool need_read2);
void trade_start(int trade_id, int role1,int role2, int localid1,int localid2);
void psvr_ongame_notify(int * start , size_t size,size_t step);
void psvr_offline_notify(int * start , size_t size,size_t step);
void get_task_data_reply(int taskid, int uid, const void * env_data, size_t env_size, const void * task_data, size_t task_size);
void get_task_data_timeout(int taskid, int uid, const void * env_data, size_t env_size);

void user_kickout(int cs_index,int sid,int uid);
void user_lost_connection(int cs_index,int sid,int uid);

void faction_trade_lock(int trade_id,int roleid,int localsid);
void gm_shutdown_server();
void player_cosmetic_result(int user_id, int ticket_id, int result, unsigned int crc);
void battleground_start(int battle_id, int attacker, int defender,int end_time, int type, int map_type);
void player_enter_battleground(int role_id, int server_id, int world_tag, int battle_id);
void OnDeliveryConnected();
bool gm_control_command(int target_tag, const char * cmd);
bool query_player_level(int role, int & level);
void RecvFactionCongregateRequest(int factionid, int roleid, int sponsor, void * data, size_t size);
void OnTouchPointQuery(int roleid,int64_t income,int64_t remain);
void OnTouchPointCost(int roleid,int64_t orderid,unsigned int cost,int64_t income,int64_t remain,int retcode);
void OnAuAddupMoneyQuery(int roleid,int64_t addupmoney);

void use_giftcard_task(int roleid,int retcode,int type);
void notify_serverforbid(std::vector<int> &ctrl_list,std::vector<int> &item_list,std::vector<int> &service_list,std::vector<int> &task_list,std::vector<int> &skill_list);

void trick_battle_start(int battle_id,int player_limit,int end_time);
void player_enter_trick_battle(int role,int world_tag,int battle_id);
void handle_trick_battle_apply_re(int role,int retcode);
void trickbattle_check_player_ready(int role);


#endif

