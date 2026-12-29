#ifndef __GNET_HOMEMANAGER
#define __GNET_HOMEMANAGER

#include "protocol.h"

#include "ghomeinforequest"
#include "ghomeitem"
#include "groleinventory"
#include "ghomedata"
#include "ghomedatabrief"
#include "ghomedatabrief2"
#include "ghomedatabrief3"
#include "ghometerrain"
#include "ghometerraindraft"
#include "ghomeproduct"
#include "ghometreasure"
#include "ghometerrainbrief"
#include "ghomeplayerdata"
#include "ghomeplayerdatabrief"
#include "ghomemessageentry"
#include "ghomemessage"
#include "ghomesaveflag"
#include "dbhomedata"
#include "dbhomedata2"
#include "dbhomeid"
#include "dbsavehomearg"
#include "ghomeworldbriefinfo"
#include "ghomestoragesyncdata"
#include "ghomeownerpos"
#include "ghomematter"

#include "home.h"
#include "exptypes.h"

namespace GNET
{

const int HOME_SAVE_INTERVAL = 600;
const int HOME_SHUTDOWN_TIME = 30;
const int HOME_OP_INTERVAL = 0; // 5
const int HOME_EDIT_INTERVAL = 3600;
const int HOME_STORAGE_SIZE = 192;
const int HOME_HOMECOUNT_MAX = 1;
const int HOME_DRAFT_COOLING = 1; // 300
const int HOME_READ_INTERVAL = 60;
const int HOME_ANTIQUE_MAX = 6;
const int HOME_SHENQI_MAX = 3;
const int HOME_PRODUCT_MAX = 8;
const unsigned int HOME_MONEY_MAX = 20*10000*10000;
const int HOME_HUANJING_MAX = 150;
const int HOME_RENKOU_MAX = 999;
const int HOME_PRODUCE_TIME = 20*3600;
const int HOME_FREEZE_TIME = 7*86400;
const int HOME_MIN_QINGJIEDU = -300;

class HomeManager
{
public:
	enum
	{
		HOME_SAVE_STORAGE,
		HOME_SAVE_DATA,
		HOME_SAVE_TERRAIN,
		HOME_SAVE_DRAFT,
		HOME_SAVE_MESSAGE,
		HOME_SAVE_TREASURE,
	};
	enum
	{
		HOME_LOAD_PLAYERS,
		HOME_LOAD_STORAGES,
		HOME_LOAD_HOMES,
		HOME_LOAD_MESSAGES,
		HOME_LOAD_TERRAINS,
		HOME_LOAD_TREASURES,
		HOME_LOAD_DRAFTS,
		HOME_LOAD_COMPLETE
	};

	// save reason
	enum
	{
		HOME_SAVE_INIT,
		HOME_SAVE_TIMER,
		HOME_SAVE_EDIT,
		HOME_SAVE_LEASE,
		//HOME_SAVE_SWAP,
		//HOME_SAVE_SPLIT,
		//HOME_SAVE_MERAGE,
		//HOME_SAVE_RELET,
		//HOME_SAVE_FREEZE,
		//HOME_SAVE_RECOVER,
		HOME_SAVE_EXPIRE,
	};

	// get reason
	enum
	{
		HOME_GET_TRADE,
		HOME_GET_LEASE,
		//HOME_GET_FREEZE,
		//HOME_GET_RECOVER,
		//HOME_GET_SWAP,
		//HOME_GET_MERGE,
		//HOME_GET_SPLIT,
		HOME_GET_EXPIRE,
		HOME_GET_TRANSFER,
	};
private:

	// client defined
	struct HOMEBLOCKINFO 
	{
		int		nBlockID;
		char	szBlockName[21];
		bool	bCanEdit; // pack 2 bytes here
	};

	struct Home;
	struct Terrain
	{
		enum { TEF_DRAFT = 1 };

		int tid;
		Home *home;
		int timestamp;
		int flag;
		int draft_savetime;
		time_t terrain_savestamp;
		time_t draft_savestamp;
		time_t treasure_savestamp;
		int seq;

		unsigned int price;		// 价钱
		unsigned int req_tid; // 买这块地需要的物品
		int fengshuizhi;
		int fuguidu;
		int huanjing;

		Terrain* neighbors[9]; // 0 自己 1 上方，然后顺时针转转
		int lockedproductslot;
		GHomeTreasure treasure;

		HOMEBLOCKINFO *info;
		Octets name;
		Octets data;
		Octets draft;
		Octets defaultdata;
		Terrain() : tid(-1), home(NULL), timestamp(1), flag(0), draft_savetime(0),
				terrain_savestamp(0), draft_savestamp(0),treasure_savestamp(0)
			, seq(0), price(0), req_tid(0), fengshuizhi(0), fuguidu(0), huanjing(0), lockedproductslot(-1), info(NULL) { }
		void SetDraft() { flag |= TEF_DRAFT; }
		void ClearDraft() { flag &= ~TEF_DRAFT; }
		bool HasDraft() const { return flag&TEF_DRAFT; }
		void TouchTreasure() { treasure_savestamp = time(NULL); }
		void CheckProduct(time_t);
		void LockProductSlot(int index) { lockedproductslot = index; }
		void UnlockProductSlot() { lockedproductslot = -1; }
		bool IsTreasureEmpty() const;
		void ClearTreasure();
		bool IsProductSlotLocked() const { return -1 != lockedproductslot; }
		GHomeTerrain Data() const { return GHomeTerrain(tid, home==NULL?0:(home->hid), timestamp, data); }
		GHomeTerrainBrief Brief() const { return GHomeTerrainBrief(tid, home==NULL?0:(home->hid), timestamp); }
	};

	typedef std::vector<Terrain*> TerrainList;

	struct HomeWorld
	{
		HOMEWORLDID hwid;

		Octets name;
		int cols;
		int rows;
		size_t cross_size;
		size_t he_size;
		size_t ve_size;
		Terrain* terrain_datas[TERRAIN_TYPE_COUNT];
		std::map<int, HOMEBLOCKINFO*> blocks;

		Protocol::Manager *manager;
		Protocol::Manager::Session::ID sid;
		int gsid;
		bool sync;
		HomeWorld() : hwid(0), manager(NULL), sid(0), gsid(-1), sync(false) 
			{ cols = rows = he_size = ve_size = cross_size = 0;
				memset(terrain_datas, 0,  TERRAIN_TYPE_COUNT * sizeof(Terrain*)); }
		~HomeWorld() {
			for(int i=0; i< TERRAIN_TYPE_COUNT; ++i)
				delete[] terrain_datas[i];
			for(std::map<int, HOMEBLOCKINFO*>::iterator it = blocks.begin(), ie = blocks.end(); it != ie; ++it)
				delete it->second;
			blocks.clear();
		}

		TERRAINSEQ ROW(TERRAINSEQ seq) const { return seq/cols; }
		TERRAINSEQ COL(TERRAINSEQ seq) const { return seq%cols; }
		TERRAINSEQ RIGHT(TERRAINSEQ seq) const { return seq%cols == cols-1 ? -1 : seq+1; }
		TERRAINSEQ LEFT(TERRAINSEQ seq) const { return seq%cols == 0 ? -1 : seq-1; }
		TERRAINSEQ TOP(TERRAINSEQ seq) const { return seq < cols ? -1 : seq-cols; }
		TERRAINSEQ BOTTOM(TERRAINSEQ seq) const { return seq+cols>=rows*cols ? -1 : seq+cols; }

		int LoadFromTemplate(std::string homedir, std::map<int, Terrain*> &terrains);
		void GetTerrains(const std::vector<TERRAINSEQ> &tids, TerrainList &list);
		bool GetTerrains(int seq, std::vector<Terrain*> &list); 
		bool TestAdjacent(const std::vector<TERRAINSEQ> &tids); //是不是挨着，要先排序
		struct TerrainComp
		{
			bool operator()(Terrain* p1, Terrain* p2)
			{
				return ((p1->tid)&0xFFFFFF) < ((p2->tid)&0xFFFFFF);
			}
		};
		bool TestAndSortTerrains(TerrainList &v1, TerrainList &v2);
		bool IsPublicArea(short seq) const { return ! terrain_datas[TERRAIN_BLOCK][seq].info->bCanEdit; }
		bool IsSameArea(short seq1, short seq2) const { 
			return terrain_datas[TERRAIN_BLOCK][seq1].info->nBlockID == terrain_datas[TERRAIN_BLOCK][seq2].info->nBlockID; }
		bool Less(short seq1, short seq2) const;
		bool MakeName(const TerrainList &seqs, Octets &name) const;
			
	};
	typedef std::map<HOMEWORLDID, HomeWorld*> WorldMap;
	WorldMap worlds;

	typedef std::map<int, Terrain*> TerrainMap;
	TerrainMap terrains;

	Terrain *GetTerrain(int tid) {
		TerrainMap::iterator it = terrains.find(tid);
		return it == terrains.end() ? NULL : it->second;
	}

	struct MessageBoard
	{
		int timestamp;
		time_t message_savestamp;
		int maxseq;
		Home *home;
		std::vector<GHomeMessageEntry> msgs[2];
		MessageBoard() : timestamp(1), message_savestamp(0), maxseq(1), home(NULL) { }
		bool PutMessage(int roleid, int spouseid, int msgtype, int seq, const Octets &rolename, const Octets &content, int &newseq, int &newtime);
		bool GetMessage(int roleid, int msgtype, int _timestamp, std::vector<GHomeMessage> &list) const;
		bool EraseMessage(int msgtype, const std::vector<int> &seqs);
		void Clear();
	};

	struct Player
	{
		int roleid;
        int timestamp;

		int tradelock;
		
		int save_tick;
		int savestamp;
		time_t storage_savestamp;
		unsigned int storage_timestamp;
		int store_opener;

        std::vector<int> homeids;
        GHomeStorehouse storehouse;
		std::vector<Home*> homes;
		Player() : roleid(0), timestamp(0), tradelock(0), save_tick(0) , savestamp(1),
			storage_savestamp(0), storage_timestamp(1), store_opener(0) { }

		void TradeLock() { tradelock = 2; }
		void Lock() { tradelock = 1; }
		bool IsLocked() const { return tradelock != 0; }
		bool IsTradeLocked() const { return tradelock == 2; }
		void UnLock() { tradelock = 0; }

		void GetPutArg(DBHomeData &putarg);
		void SetSaveRes(const std::vector<GHomeSaveFlag> &flags);
		void HeartBeat(time_t);
	};

	struct Home
	{
		HOMEID hid;					// ID
		Octets name;				// 门牌号
		HOMEWORLDID hwid;
		//char lockmask;
		int owner;
		int editor;
		Octets ownername;
		std::vector<TERRAINSEQ> tids;	// 所占区域的索引
		//std::vector<GHomeItem> items;	// 物品列表
		//std::map<int, int> friends;// 好友 -> 权限 列表
		int spouse;
		int timestamp;				// 修改时戳
		int status;					// 状态
		time_t cooltime;			// 修改冷却时间
	
		//time_t timelimit; 			// 使用期限
		time_t transfertime;    // 激活期限
		int setting;				// 各种设置

		int fuguidu;					// 财富值
		int fengshuizhi;				// 风水值
		int huanjing;			// 环境美化度
		int qingjiedu;			// 清洁度
		int renkou;				// 人口
		int huoli;				// 活力

		time_t home_savestamp;

		Terrain *edit_terrain;
		int tick;
		unsigned optick;
		//time_t cleanliness_time;
		time_t savedraft_time;
		Player *player;
		HomeWorld *world;
		TerrainList terrains;
		MessageBoard msgboard;

		Home() : hid(0), hwid(0), /*lockmask(0),*/ owner(0), editor(0), spouse(0), timestamp(0), status(HOME_STATE_WORKING),
			cooltime(0), /*timelimit(0), */transfertime(0), setting(0), fuguidu(0), fengshuizhi(0),
			huanjing(0), qingjiedu(0), renkou(0), huoli(0), 
			home_savestamp(0), edit_terrain(NULL), optick(0), player(NULL), world(NULL) { 
					msgboard.home = this; tick = 0;
					/*cleanliness_time = */savedraft_time = time(NULL);
			}
		bool DraftCooling() const { return savedraft_time && time(NULL) - savedraft_time < HOME_DRAFT_COOLING; }
		bool TestOPTick() { if( optick < (unsigned)HOME_OP_INTERVAL ) return false; optick = 0; return true;}
		void Touch() { home_savestamp = time(NULL); ++timestamp; }
		//bool IsActive() const { return status == HOME_STATE_FROZEN && durability > 0; }
		bool TestOP(int roleid, int spouseid, bool owneronly) const;
		void HeartBeat(time_t now);
		GHomeData Data() const;
		GHomeData SaveData() const;
		GHomeDataBrief Brief() const;
		int GetTID() const;
		void NoticeOwner();
	};
	typedef std::map<HOMEID, Home*> HomeMap;
	HomeMap homes;
	int max_homeid;
	unsigned int tick;
	int closing_tick;

	typedef std::map<int, Player*> PlayerMap;
	PlayerMap players;

	typedef std::map<int, int> OpenStoreMap; // opener to tid
	OpenStoreMap open_stores;
	typedef std::map<int, int> EditingHomeMap; // editor to hid
	EditingHomeMap editing_homes;

	std::set<int> lock_tids;
	std::set<int> lock_pids;

	enum
	{
		HOME_SERVICE_START,
		HOME_SERVICE_RUNNING,
		HOME_SERVICE_CLOSING,
		HOME_SERVICE_END,
		HOME_SERVICE_LOAD_FAILED
	};
	int state; // homeservice state
	DBHomeID deletearg;
	bool load_config_ready;
	int load_stage;
	Octets load_handle;
	std::set<std::string> load_handles;
	std::set<std::pair<int, int> > load_records;
	struct tm oldtime;

	bool mattersynced;
	std::map<unsigned int, HOMEMATTER_ESSENCE*> matters;
	std::map<unsigned int, HOMEANTIQUE_ESSENCE*> antiques;
	std::map<unsigned int, HOMEANTIQUE_SUITE_ESSENCE*> antique_suites;
	std::map<unsigned int, HOMESHENQI_ESSENCE*> shenqimen;
	std::map<unsigned int, HOME_RECIPE_ESSENCE*> recipes;

	std::set<unsigned int> free_home_items;
	
	HomeManager() : max_homeid(0), tick(0), closing_tick(0), state(HOME_SERVICE_START),
		load_config_ready(false), load_stage(HOME_LOAD_PLAYERS), mattersynced(false) { }
	~HomeManager() { 
		state = HOME_SERVICE_END;
		for(WorldMap::iterator it = worlds.begin(), ie = worlds.end(); it != ie; ++it )
			delete it->second;
		for(HomeMap::iterator it = homes.begin(), ie = homes.end(); it != ie; ++it )
			delete it->second;
		for(PlayerMap::iterator it = players.begin(), ie = players.end(); it != ie; ++it )
			delete it->second;
	}

private:
	HomeManager(const HomeManager &rhs);
	HomeManager& operator=(const HomeManager &rhs);
	static HomeManager* _instance;
public:
	static HomeManager* GetInstance() { 
		if ( NULL == _instance ) _instance = new HomeManager();
		return _instance;
	}

	void Init(); 
	void FailHomeLoad(const char *reason, int detail = 0);
	bool CheckHomeLoadPage(int stage, const Octets &request, const Octets &next, int retcode);
	void SendHomeLoadRequest(int rpc, const Rpc::Data &arg);

	bool SearchStorage(const GHomeStorehouse &storage, const std::vector<GRoleInventory> &objs);
	bool GetStorage(GHomeStorehouse &storage, const std::vector<GRoleInventory> &objs, GRoleInventoryVector &items, std::vector<GRoleInventory> &changes, bool);
	bool GetStorageByPos(GHomeStorehouse &storage, const std::vector<GRoleInventory> &objs, GRoleInventoryVector &items, std::vector<GRoleInventory> &changes, bool);
	bool AddStorage(GHomeStorehouse &storage, GRoleInventory &obj, std::vector<GRoleInventory> &changes, bool);

	bool IsRunning() const { return state == HOME_SERVICE_RUNNING; }
	bool IsStarting() const { return state == HOME_SERVICE_START; }
	bool IsClosing() const { return state == HOME_SERVICE_CLOSING; }

	void HandleWorldTag(int gsid, int worldtag, unsigned sid, Protocol::Manager *manager);

	void HomeClientAnnounce(HOMEWORLDID hwid, Protocol::Manager *manager, 
			Protocol::Manager::Session::ID sid, int gsid, int worldtag, bool sync);
	int HandleUserOffline(int roleid);

	void HeartBeat();
	void TryStartHomeService();

	void InsertPlayers(std::vector<GHomeBase> &players, bool over);
	void InsertHomes(std::vector<GHomeData> &homes, bool over);
	void InsertStorages(std::vector<GHomeStorehouse> &storages, bool over);
	void InsertTerrains(std::vector<GHomeTerrain> &homes, bool over);
	void InsertTerrainDrafts(std::vector<GHomeTerrainDraft> &drafts, bool over);
	void InsertPlayerDatas(std::vector<GHomePlayerData> &homes, bool over);
	void InsertMessages(std::vector<GHomeMessage> &msgs, bool over);
	void InsertTreasures(std::vector<GHomeTreasure> &treasures, bool over);
	bool GetHomeWorldList(std::vector<GHomeWorldBriefInfo> &list) const;

	void HomeSyncMatterData(unsigned total, unsigned pos, unsigned count, std::vector<GHomeMatter> &_matters,
		Protocol::Manager *manager, Protocol::Manager::Session::ID sid);

	bool GetHomeBriefInfo(int roleid, int hid, int timestamp,std::vector<GHomeDataBrief> &list) const;
	bool GetHomeBriefInfo3(int roleid, int hid, int timestamp,std::vector<GHomeDataBrief3> &list) const;
	bool GetHomeInfo(int roleid, int hid, int timestamp, std::vector<GHomeData> &list) const;
	bool GetPlayerBriefInfo(int roleid, int qroleid, std::vector<GHomePlayerDataBrief> &list) const;
	bool GetPlayerInfo(int roleid, int qroleid, std::vector<GHomePlayerData> &list) const;
	bool IsPlayerHasHome(int roleid) const;
	bool GetTerrainBriefInfo(int roleid, int tid, std::vector<GHomeTerrainBrief> &list) const;
	bool GetTerrainBindInfo(int roleid, int tid, std::vector<GHomeTerrain> &list) const;
	bool GetTreasureInfo(int roleid, int spouseid, int tid, std::vector<GHomeTreasure> &list) const;
	size_t GetTerrainInfo(int roleid, int tid, int timestamp, std::vector<GHomeTerrain> &list) const;
	size_t GetTerrainDraft(int roleid, int tid, std::vector<GHomeTerrainDraft> &list) const;

	int OpenStorage(int tid, int roleid, int spouseid);
	int CloseStorage(int roleid);

	int GetHomeStorage(int roleid, int spouseid, int tid, int byt, unsigned int &money, unsigned int &timestamp, 
		std::vector<GRoleInventory> &items, std::vector<GHomeItem> &recycle, int &size) const;

	bool GetMessage(int roleid, int msgtype, int hid, int timestamp,std::vector<GHomeMessage> &list) const;

	void GetHomeList(int roleid, int hwid, std::vector<GHomeDataBrief2> &list) const;

	int SetTerrainInfo(int roleid, int saveflag, std::vector<GHomeTerrain> &list,
		std::vector<GHomeItem> &items, int &gsid);

	int Lease(int roleid, const Octets &rolename, int tid, unsigned int money, const GHomeStorageSyncData &data, int gsid);
	//int MergeHome(int roleid, std::vector<int> &hids, unsigned int money, const GHomeStorageSyncData &data, int gsid);
	//int SplitHome(int roleid, int hid, size_t size, std::vector<int> &tids, unsigned int money, const GHomeStorageSyncData &data, int gsid);
	//int ReletHome(int roleid, int hid, std::vector<std::pair<int, int> > &mhids);
	//int SwapHome (int roleid, int hid, int anotherhid, unsigned int money, const GHomeStorageSyncData &data, int gsid);

	int StartEditing(int roleid, int spouseid, int &hid, std::vector<std::pair<int, int> > &mhids);
	int EndEditing(int roleid, int spouseid, int hid, int force, std::vector<std::pair<int, int> > &mhids);

	//int SetFriends(int roleid, int hid, int spouse, const std::vector<int> &friends, std::vector<std::pair<int, int> > &mhids);

	int FreezeHome(int roleid, int &tid, bool pwdok, int &transtime);
	//int FreezeHome(int roleid, int hid, unsigned int money, const GHomeStorageSyncData &data, int gsid);
	int RecoverHome(int roleid, int &tid);
	//int RecoverHome(int roleid, const Octets &name, int hid, unsigned int money, const GHomeStorageSyncData &data, int gsid);
	int TransferHome(int roleid, int &tid, int dstroleid, Octets dstname, bool pwdok);

	void FindRoleidRet(int roleid, int tid, int dstroleid, Octets dstname, bool pwdok);

	int EraseMessage(int roleid, int spouseid, int hid, int msgtype, std::vector<int> &seqs);
	int PutMessage(int roleid, int spouseid, int hid, int msgtype, std::vector<int> &ids, const Octets &rolename, const Octets &content);

	int ChangeSetting(int roleid, int spouseid, int hid, int _setting, std::vector<std::pair<int, int> > &mhids);
	int CleanHouse(int roleid, int spouseid, int hid, unsigned  points, int &money);
	void SetSaveRes(int roleid, const std::vector<GHomeSaveFlag> &flags);

	void ServerShutdown(int gmroleid, int remaintime);

	int MountAntique(int roleid, int spouseid, int &tid, int pos, std::vector<int> &ids);
	int MountShenqi(int roleid, int spouseid, int &tid, int pos, std::vector<int> &ids);

	int DismountAntique(int roleid, int spouseid, int &tid, int pos);
	int DismountShenqi(int roleid, int spouseid, int &tid, int pos);
	int GetProduct(int roleid, int spouseid, int &tid, int pos);

	int StartShenqi(int roleid, int spouseid, int &tid, int pos, std::vector<int> &ids);
	int StopShenqi(int roleid, int spouseid, int &tid, int pos);

	void RequestItemDataFailed(int tid, int productindex);
	void RequestItemDataSucceed(int roleid, int tid, int huoli, int productindex, int shenqiindex, int recipeindex, GRoleInventory &item);

	int StorageTrade(const GHomeStorageSyncData &syncdata, int roleid, int spouseid, int homeowner, int tradetype, 
		unsigned money, const std::vector<GRoleInventory> &items, unsigned sid,unsigned lsid,int gsid);
	int StorageTradeRet(int roleid, int retcode, const GHomeStorehouse *pstorage, const GHomeTreasure *ptreasure);

	int DBHomeLeaseRet(int roleid, int tid, int hid, unsigned int money, bool ok);
	//int DBHomeFreezeRet(int roleid, int hid, unsigned int money, bool ok);
	//int DBHomeRecoverRet(int roleid, Octets rolename, int hid, unsigned int money, bool ok);
	//int DBHomeSwapRet(int roleid, int hid1, int hid2, unsigned int money, bool ok);
	//int DBHomeMergeRet(int roleid, std::vector<int> &oldhids, GHomeData *pnewhome, unsigned int money, bool ok);
	//int DBHomeSplitRet(int roleid, int oldhid, std::vector<GHomeData> &newhomes, unsigned int money, bool ok);
	int DBHomeExpireRet(int roleid, int hid, bool ok);

	int DBGetHomeSucceed(int reason, Octets &xid, std::vector<int> pids, std::vector<int> tids, DBHomeData2 *res, bool found);
	int DBGetHomeFail(int reason, Octets &xid, std::vector<int> &pids, std::vector<int> &tids, DBHomeID *arg);
	int DBHomeTransferRet(int roleid, Octets rolename, int hid, bool ok);

private:
	bool CheckHomeLoadStage(int stage);
	bool CheckHomeLoadRecord(int id, int part = 0);
	void FinishHomeLoadPage();
	void HomeStatusChange(int op, Home *home, int oldstatus, GHomeOwnerPos *pos);
	void LockT(int tid) { lock_tids.insert(tid); }
	void UnLockT(int tid) { lock_tids.erase(tid); }
	bool IsTLocked(int tid) { return lock_tids.find(tid) != lock_tids.end(); }
	bool IsPLocked(int pid) { return lock_pids.find(pid) != lock_pids.end(); }
	void HomeExpire(int hid);
	int  LoadTemplateData();
	void DBSave(const DBSaveHomeArg &arg);
	int  GetMaxHomeID() { return ++max_homeid; }
	const HOMEANTIQUE_ESSENCE* MakeAntique(unsigned int id, GRoleInventory &item) const;
	const HOMESHENQI_ESSENCE* MakeShenqi(unsigned int id, GRoleInventory &item) const;
	void DispatchProtocol(HOMEWORLDID hwid, const Protocol *pro)
	{
		WorldMap::iterator it = worlds.find(hwid);
		if( it != worlds.end() && it->second->manager && it->second->sync )
			it->second->manager->Send(it->second->sid, pro);
	}
	void DispatchProtocol(HOMEWORLDID hwid, const Protocol &pro)
	{
		DispatchProtocol(hwid, &pro);
	}
	bool IsFreeHomeItem(unsigned tid) const { return free_home_items.find(tid) != free_home_items.end(); }
	bool LoadFreeHomeItems();
	bool IsAntiqueSlotValid(int antiqueid, int slot);
};

};


#endif
