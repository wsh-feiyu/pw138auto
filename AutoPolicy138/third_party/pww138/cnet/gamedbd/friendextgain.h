#ifndef __GNET_FRIENDEXTGAIN_H
#define __GNET_FRIENDEXTGAIN_H

#include "log.h"
#include "dbfriendextlist_re.hpp"
#include "thread.h"
#include <iostream>
#include "gamedbserver.hpp"

namespace GNET
{
	typedef struct
	{
		int roleid;
		int friend_roleid;
	}FriendExt_Need_Gain;

	class FriendExtGainManager
	{
		private:
			std::vector<FriendExt_Need_Gain> FriendExtGain_vec;
			Thread::Mutex f_lock;
		public:
			~FriendExtGainManager() {}
			static FriendExtGainManager* GetInstance()
			{
				static FriendExtGainManager instance;
				return &instance;
			}
		public:
			void InsertFriendExtGain2Vec(const int rid,const std::vector<int> roleidlist)
			{
				Thread::Mutex::Scoped   lock(f_lock);
				FriendExt_Need_Gain ws;
				for(size_t i=0;i<roleidlist.size();i++)
				{
					ws.roleid = rid;
					ws.friend_roleid = roleidlist[i];
					FriendExtGain_vec.push_back(ws);		
				}
				ws.roleid = rid;
				ws.friend_roleid = -1;
				FriendExtGain_vec.push_back(ws);
				return;
			}

			void GetFriendExtGainVec(std::vector<FriendExt_Need_Gain> & fngv)
			{
				Thread::Mutex::Scoped   lock(f_lock);
				if(FriendExtGain_vec.empty())
					return;
				fngv.reserve(FriendExtGain_vec.size());
				fngv.swap(FriendExtGain_vec);
				return;
			}

			bool IsFriendExtGainVecEmpty()
			{
				return FriendExtGain_vec.empty();
			}

			static void * UpdateLoginTime(void *tmp)
			{
				pthread_detach( pthread_self() );

				sigset_t sigs;
				sigfillset(&sigs);
				pthread_sigmask(SIG_BLOCK, &sigs, NULL);

				std::vector<FriendExt_Need_Gain> tmpList;

				while(1)
				{
					while(FriendExtGainManager::GetInstance()->IsFriendExtGainVecEmpty())
					{
						usleep(10000);
					}
					tmpList.clear();
					FriendExtGainManager::GetInstance()->GetFriendExtGainVec(tmpList);

					DBFriendExtList_Re pro;
					for(size_t i=0;i<tmpList.size();i++)
					{
						usleep(2000);
						if(tmpList[i].friend_roleid == -1)
						{
							pro.retcode = 0;
							pro.rid = tmpList[i].roleid;
							GameDBServer::GetInstance()->Send2Delivery(pro);
							pro.friendext.clear();
						}
						else
						{
							try
							{
								//查找
								StorageEnv::Storage * pbase = StorageEnv::GetStorage("base");
								StorageEnv::Storage * pstatus = StorageEnv::GetStorage("status");
								StorageEnv::Storage * pstatus_bak = StorageEnv::GetStorage("status_bak");
								StorageEnv::AtomTransaction txn;
								GRoleBase base;
								GRoleStatus status;
								GFriendExtInfo info;
								Marshal::OctetsStream key,value,value1,value2;
								try
								{
									key<<tmpList[i].friend_roleid;
									if(pbase->find(key,value,txn))
									{
										value >> base;
										if(base.version == 2)
										{
											info.uid = base.userid;
										}
										else
										{
											info.uid = LOGICUID(base.userid);
										}
										info.rid = tmpList[i].friend_roleid;
										info.last_logintime = base.lastlogin_time;
										if(pstatus->find(key,value1,txn))
										{
											value1 >> status;
											info.level = status.level;
										}
										else
										{
											if(pstatus_bak->find(key,value2,txn))
											{
												value2 >> status;
												info.level = status.level;
											}
										}
										pro.friendext.push_back(info);
									}
								}
								catch( DbException e ) { throw; }
								catch( ... )
								{
									DbException e( DB_OLD_VERSION );
									txn.abort(e);
									throw e;
								}
							}
							catch(DbException e)
							{
								Log::log( LOG_ERR,"FriendExtGainManager::UpdateLoginTime,roleid = %d,friendid = %d,what=%s\n",tmpList[i].roleid,tmpList[i].friend_roleid,e.what());

								if(e.get_errno()!=DB_LOCK_DEADLOCK)
								{
									GFriendExtInfo info;
									info.uid = 0;
									info.rid = tmpList[i].friend_roleid;
									info.last_logintime = 0;
									info.level = 1;
									pro.friendext.push_back(info);
								}
							}		
						}
					}
				}
				return NULL;
			}
	};

}

#endif
