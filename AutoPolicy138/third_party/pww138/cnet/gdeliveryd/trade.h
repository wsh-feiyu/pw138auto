#ifndef __GNET_TRADE_H
#define __GNET_TRADE_H
#include <vector>
#include <set>
#include <map>

#include "../common/octets.h"
#include "../common/thread.h"
#include "../common/itimer.h"
#include "../rpc/macros.h"
#include "../rpc/errcode.h"
#include "../rpcdata/groleinventory"

//#define CONTAINER_CAPACITY 32
#define	TRADER_SERVER 0

//物品属性的定义：(true的含义)
//0. 死亡时不能掉落
//1. 不可以仍在地上
//2. 不可以卖给NPC
//3. 记录详细log信息
//4. 不可以玩家间交易
//5. 是任务相关物品

#define __GOOD_NODROP_WHENDEAD	(1<<0)
#define __GOOD_NODROP_ONFLOOR	(1<<1)
#define __GOOD_NOSELL_TONPC		(1<<2)
#define __GOOD_LOG_DETAIL		(1<<3)
#define __GOOD_NOTRADE_PLAYER	(1<<4)
#define __GOOD_ISTASKGOOD		(1<<5)

namespace GNET
{
class Goods : public GRoleInventory
{
public:	
	/*
	unsigned int id;
	int pos;
	int count;
	int max_count;
	unsigned char container_id;
	Octets data;*/
public:
	Goods(unsigned int _id=0,int _pos=0, int _count=0,int _max_count=0,unsigned char _cid=0,const Octets& _data=Octets(0)) : GRoleInventory(_id,_pos,_count,_max_count,_cid,_data) { }
	Goods(const Goods& rhs) : GRoleInventory(rhs){ }
	Goods(const GRoleInventory& rhs) : GRoleInventory(rhs) { }
	bool operator==(const Goods& rhs) const { return id==rhs.id && pos==rhs.pos; }
	bool operator==(const Goods& rhs) { return id==rhs.id && pos==rhs.pos; }
	//bool operator==(const Goods& rhs) const { return id==rhs.id && pos==rhs.pos && max_count==rhs.max_count && container_id==rhs.container_id; }
	//bool operator==(const Goods& rhs) { return id==rhs.id && pos==rhs.pos && max_count==rhs.max_count && container_id==rhs.container_id; }
	Goods* Clone() { return new Goods(*this); }
	void Destroy() { delete this; }
};	

class Transaction;
class Trader
{
	friend class Transaction;
public:
	struct id_t
	{
		char zoneid;
		int roleid;
		unsigned int localsid;
		id_t() { }
		id_t(char _z,int _r,unsigned int _l=0) : zoneid(_z),roleid(_r),localsid(_l) { }
		bool operator ==(const id_t& rhs) { return zoneid==rhs.zoneid && roleid==rhs.roleid; }
		bool operator ==(const id_t& rhs) const { return zoneid==rhs.zoneid && roleid==rhs.roleid; }
		bool operator() (const id_t& _id1, const id_t& _id2) const
		{
			if (_id1.zoneid == _id2.zoneid) return _id1.roleid < _id2.roleid;
			return _id1.zoneid < _id2.zoneid;
		}	
	};
	enum Options
	{ OPT_ATTACHTRADER,OPT_SETPSSN, OPT_UPDATEGOODS, OPT_SUBMIT, OPT_CONFIRM, OPT_DISCARD, OPT_MOVEOBJ };

private:
	enum State
	{ INIT, INIT_HALF, EXCHANGE, READY, CONFIRM };

	typedef std::vector<Goods> GoodsList;
private:
	id_t				id;
	unsigned int 		tid;			//Transaction ID, which this trader joined in	
	bool				pssn_modified;	//Trader's possession is modified
	Trader::State		state;
	
	unsigned int 		exchg_money;  	//exchange money	
	unsigned int		pssn_money;		//possess money
	GoodsList		 	exchg_obj;		//exchange objects
	GoodsList			possession;		//possess objects
	
	unsigned int		inventory_size;
	explicit Trader(const id_t& _id) : id(_id),tid(0),pssn_modified(false),state(INIT),exchg_money(0),pssn_money(0),inventory_size(0) {  }	
	bool GetPossession();
	void SetPossession(GoodsList& pssn,unsigned int money,unsigned int inv_size);
	Trader::State GetState() { return state; }
	void ChangeState(Trader::State _state) { state=_state; }
	bool StatePolicy(Trader::Options opt) const
	{ 
		if (state==READY && opt==OPT_UPDATEGOODS) return false;
		if (state==CONFIRM && opt==OPT_DISCARD) return false;
		if (opt==OPT_CONFIRM && state!=READY) return false;
		if (opt==OPT_MOVEOBJ && state!=EXCHANGE) return false;
		return true;
	}
	
	bool VerifyGoods(const Goods& goods,const GoodsList& goods_list);	
	bool AddExchgObject(Goods* goods,unsigned int money);
	bool AddExchgObject(Goods& goods,unsigned int money) { return AddExchgObject(&goods,money); }
	bool RemoveExchgObject(const Goods* goods,unsigned int money);
	bool RemoveExchgObject(const Goods& goods,unsigned int money) { return RemoveExchgObject(&goods,money); }
	bool MoveObject(Goods* goods,int toPos);
	bool MoveObject(Goods& goods,int toPos) { return MoveObject(&goods,toPos); }

	bool Submit(); 
	bool Confirm();
public:
	~Trader() 
	{ 
		exchg_obj.clear();
		possession.clear();
	}
};

class Transaction : public IntervalTimer::Observer
{
public:
	class State
	{
		int		timeout;
		std::set<Trader::Options> set;
	public:
		State(int t) : timeout(t) { }
		State(int t,Trader::Options* first,size_t size) : timeout(t),set(first,first+size) { }
		bool TimePolicy(int elapse_time) { return timeout==-1 ? true:elapse_time<timeout; }
		bool OptionPolicy(Trader::Options opt) { return set.find(opt) != set.end(); }
	};	

	typedef void (*CallBack) (unsigned int,bool/*timeout*/,bool/*Alice modified*/,bool/*Bob modified*/);
   	CallBack OnDestroy;
	int gs_id;	//game server id
private:
	unsigned int tid;
	IntervalTimer 	m_timer;
	
	Trader* Alice;
	Trader* Bob;
	
	Transaction::State* state;

	bool				blGenResult;	//whether generate transaction result
	unsigned int		_newmoney_alice;//new money value of alice after transaction
	unsigned int 		_newmoney_bob;	//new money value of bob after transaction
	Trader::GoodsList	_newposs_alice;	//new possess of alice after transaction
	Trader::GoodsList	_newposs_bob;	//new possess of bob after transaction

	typedef	std::map<unsigned int/*tid*/,Transaction* > TransactionMap;
	static TransactionMap& GetTransMap() { static TransactionMap trans_map; return trans_map; }
	typedef	std::map<Trader::id_t,Trader*,Trader::id_t> TraderMap;
	static TraderMap& GetTraderMap() { static TraderMap trader_map; return trader_map; }
	static Thread::Mutex locker_map;
	
	Thread::Mutex locker_self;
	
	Transaction() : Alice(NULL),Bob(NULL),state(NULL),locker_self("Transaction::locker_self") { 
		blGenResult=false; 
		OnDestroy=NULL;
	}
	
	void ChangeState(Transaction::State* _state) { state=_state; m_timer.Reset(); }
	Trader* FindTrader(Trader::id_t id) 
	{
		if (Alice != NULL && Alice->id==id) return Alice;
		if (Bob != NULL && Bob->id==id) return Bob;
		return NULL;
	}
	void ReleaseObject()
	{
		{
			Thread::Mutex::Scoped l(locker_map);
			TraderMap::iterator it;
			if (Alice != NULL) 
			{
				it=GetTraderMap().find(Alice->id);
				if ( it!=GetTraderMap().end() && (*it).second->tid==tid) 
					GetTraderMap().erase(it);
			}
			if (Bob != NULL) 
			{
				it=GetTraderMap().find(Bob->id);
				if ( it!=GetTraderMap().end() && (*it).second->tid==tid) 
					GetTraderMap().erase(it);
			}
			GetTransMap().erase(tid);
		}
		if (Alice != NULL) delete Alice;
		if (Bob != NULL) delete Bob;
		delete this;
	}
	bool GenerateResult(Trader::GoodsList& possesion,unsigned int* money,Trader* fromTrader,Trader* toTrader);
public:
	static Transaction* Create(const Trader::id_t alice, const Trader::id_t bob);
	static Transaction* GetTransaction(unsigned int tid)
	{
		Thread::Mutex::Scoped l(locker_map);
		TransactionMap::iterator it=GetTransMap().find(tid);
		if (it==GetTransMap().end()) 
			return NULL;
		else
			return (*it).second;
	}
	static bool VerityTraders(const Trader::id_t& Alice, const Trader::id_t& Bob)
	{
		Thread::Mutex::Scoped l(locker_map);
		return GetTraderMap().find(Alice) == GetTraderMap().end() && GetTraderMap().find(Bob) == GetTraderMap().end() && !(Alice==Bob);
	}	
	static Transaction* FindTransactionbyTrader(const Trader::id_t& id)
	{
		Thread::Mutex::Scoped l(locker_map);
		TraderMap::const_iterator it=GetTraderMap().find(id);
		if (it == GetTraderMap().end()) return NULL;
		
		TransactionMap::iterator it2=GetTransMap().find((*it).second->tid);
		if (it2==GetTransMap().end()) 
			return NULL;
		else
			return (*it2).second;

	}
	bool Update();
	
	unsigned int GetTid() { return tid; }
	//int AttachTrader(const Trader::id_t& id,Trader::GoodsList& pssn=Trader::GoodsList(),unsigned int money=0);
	int AttachTrader(const Trader::id_t& id);
	Trader::id_t* GetAlice() { Thread::Mutex::Scoped l(locker_self);  return Alice!=NULL ? &Alice->id : NULL; }
	Trader::id_t* GetBob() { Thread::Mutex::Scoped l(locker_self); return Bob!=NULL ? &Bob->id : NULL; }
	Trader::id_t* GetPartner(const Trader::id_t& id)
	{
		Thread::Mutex::Scoped l(locker_self);
		if (Alice->id == id) return &Bob->id;
		if (Bob->id == id) return &Alice->id;
		return NULL;
	}
	bool IsParticipant(int roleid)
	{
		Thread::Mutex::Scoped l(locker_self);
		return (Alice && Bob) && (Alice->id.roleid==roleid || Bob->id.roleid==roleid);
	}
	
	int SetPossession(Trader::id_t id1,Trader::GoodsList& pssn1,unsigned int money1,unsigned int inv_size1,
			Trader::id_t id2,Trader::GoodsList& pssn2,unsigned int money2,unsigned int inv_size2);
	int AddExchgObject(Trader::id_t id, Goods* goods, unsigned int money);
	int AddExchgObject(Trader::id_t id, Goods& goods, unsigned int money) 
		{ return AddExchgObject(id,&goods,money); }
	int RemoveExchgObject(Trader::id_t id, const Goods* goods, unsigned int money);
	int RemoveExchgObject(Trader::id_t id, const Goods& goods, unsigned int money)
		{ return RemoveExchgObject(id,&goods,money); }
	int MoveObject(Trader::id_t id, Goods* goods, int toPos);
	int MoveObject(Trader::id_t id, Goods& goods, int toPos)
		{ return RemoveExchgObject(id,&goods,toPos); }
	int Submit(Trader::id_t id,Trader::GoodsList& exchg,unsigned int* money,int* problem_roleid=NULL);
	int Confirm(Trader::id_t id,int* problem_roleid=NULL);
	int Discard();
	
	bool GetExchgResult(Trader::GoodsList& exchg1,unsigned int* money1,Trader::GoodsList& exchg2,unsigned int* money2,bool& blNeedSave);
	void ShowTrader();
	void LogTrade();
	
	~Transaction() { }
	void Destroy(bool blRollback=false);
	static void DiscardTransaction(int roleid);
};

}; //end of namespace
#endif
