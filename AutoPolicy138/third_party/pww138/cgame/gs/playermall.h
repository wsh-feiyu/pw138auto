#ifndef __ONLINE_QGAME_SHOPPING_MALL_H__
#define __ONLINE_QGAME_SHOPPING_MALL_H__

#include <hashmap.h>
#include <amemory.h>
#include <amemobj.h>

class itemdataman;
namespace netgame{

class mall
{
public:
	enum
	{
		MAX_ENTRY = 4
	};

	struct node_t
	{
		int goods_id;
		int goods_count;

		struct
		{
			int expire_time;
			int cash_need;
		} entry[MAX_ENTRY];
	};

private:
	//typedef abase::hash_map<int, node_t>  MAP;
	typedef abase::vector<node_t>  MAP;
	MAP _map;
	int _lock;

public:
	enum
	{
		COIN_RESERVED_MONEY 		= -1123,
		COIN_RESERVED_RANK_POINT 	= -1124,
	};

	bool CheckReservedCoin(int coin)
	{
		return coin != COIN_RESERVED_MONEY && coin != COIN_RESERVED_RANK_POINT;
	}
	
public:
	mall()
	{
		_lock = 0;
	}
	
	bool AddGoods(const node_t & node);
	bool QueryGoods(size_t index, node_t & n);
	//size_t QueryGoods(const size_t * index, node_t * n, size_t count);
	
};

class mall_order : public abase::ASmallObject
{
	struct entry_t
	{
		int  item_id;
		int  item_count;
		int  cash_need;
		int  expire_time;
		entry_t(int id, int count, int cash, int expire_time)
			:item_id(id),item_count(count),cash_need(cash),expire_time(expire_time)
		{}
	};

	typedef abase::vector<entry_t,abase::fast_alloc<> > LIST;

	LIST _list;
	int _total_point;
	int _order_id;
public:

	mall_order():_total_point(0),_order_id(-1) {}
	mall_order(int order_id):_total_point(0),_order_id(order_id) {}

	void AddGoods(int id, int count,int point, int expire_time)
	{
		_list.push_back(entry_t(id,count,point,expire_time));
		_total_point += point;
	}

	int GetPointRequire()
	{
		return _total_point;
	}

	bool GetGoods(size_t index, int & id, int & count, int & point, int &expire_time)
	{
		if(index >= _list.size()) return false;
		
		id = _list[index].item_id;
		count = _list[index].item_count;
		point = _list[index].cash_need;
		expire_time = _list[index].expire_time;
		return true;
	}
	
};
bool InitMall(netgame::mall & __mall, itemdataman & dataman);

class touchshop
{
	struct entry_t
	{
		unsigned int id;
		unsigned int num;
		unsigned int price;

		entry_t(unsigned int _id = 0, unsigned int _num = 0, unsigned int _price = 0)
			: id (_id), num(_num), price(_price){}
	};
	typedef abase::vector<entry_t,abase::fast_alloc<> > LIST;
public:
	void AddGoods(unsigned int id,unsigned int num, unsigned int price)
	{
		_list.push_back(entry_t(id,num,price));
	}	
	bool GetGoods(size_t index,unsigned int & id,unsigned int & num, unsigned int & price)
	{
		if(index >= _list.size()) return false;
		
		entry_t& node = _list[index]; 

		id = node.id;
		num = node.num;
		price = node.price;
	
		return true;
	}

	bool CheckGoods(size_t index,unsigned int id ,unsigned int num, unsigned int price)
	{
		if(index >= _list.size()) return false;
	
		entry_t& node = _list[index]; 
		
		return id == node.id && num == node.num && price == node.price;		
	}

private:
	LIST _list;

};
bool InitTouchShop(netgame::touchshop & __shop, itemdataman & dataman);



}
#endif

