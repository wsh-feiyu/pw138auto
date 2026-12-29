#ifndef __ONLINEGAME_GS_TRICKBATTLE_CTRL_H__
#define __ONLINEGAME_GS_TRICKBATTLE_CTRL_H__

class trickbattle_ctrl : public world_data_ctrl
{
public:
	struct
	{
		int battle_id;
		int attacker_count; //zombie
		int defender_count; //human
		int player_count_limit; //cause shape can change,this limit should be total player limit
		int end_timestamp;
	}_data;

	enum
	{
		BR_NULL = 0,
		BR_WINNER_OFFENSE,
		BR_WINNER_DEFENCE,
	};

	enum
	{
		STATE_DEAD = 0,
		STATE_ZOMBIE,
		STATE_HUMAN,
		STATE_DESERTER,
	};

	enum
	{
		SURVIVOR_POS_INTERVAL = 5,
	};

	struct personal_score
	{
		int kill_count;
		int death_count;
		int infect_count;
		int beinfected_count;
		int assist_score;
		int state; //zombie,human,dead
	};

	typedef abase::hash_map<int,personal_score,abase::_hash_function,abase::fast_alloc<> > PSCORE_MAP;
	
	struct survivor_pos
	{
		int roleid;
		A3DVECTOR pos;
	};
	typedef abase::vector< survivor_pos, abase::fast_alloc<> > SURVIVOR_POS_LIST;
	struct survivor_pos_info
	{
		SURVIVOR_POS_LIST s_pos;
		int timestamp;
	};
	
	int _lock;
	int _tick_counter;
	int _battle_result;
	int _battle_end_timer;
	bool _notify_ds; 
	bool _notify_client;
	int _lock_pscore_map;
	PSCORE_MAP _pscore_map;

	int _user_list_lock;
	cs_user_map _attacker_list;
	cs_user_map _defender_list;
	cs_user_map _all_list;
	
	int _lock_survivor_info;
	survivor_pos_info _survivor_info;
public:
	trickbattle_ctrl():_lock(0),_tick_counter(0),_battle_result(0),_battle_end_timer(0),_notify_ds(true),
						_notify_client(false),_lock_pscore_map(0),_user_list_lock(0),_lock_survivor_info(0)
	{
		memset(&_data,0,sizeof(_data));
	}
	virtual ~trickbattle_ctrl(){}
	virtual world_data_ctrl *Clone()
	{
		return new trickbattle_ctrl(*this);
	}
	virtual void Reset()
	{
		memset(&_data,0,sizeof(_data));
		_battle_result = 0;
	}
	virtual void Tick(world *pPlane);
	virtual void BattleSay(const void * buf, size_t size) {}
	virtual void BattleFactionSay(int faction ,const void * buf, size_t size);
	virtual void OnPlayerDeath(gplayer *pPlayer,const XID & killer);
	virtual void OnPlayerInfected(gplayer *pPlayer,const XID & infecter);
	virtual bool GetSurvivorPos(int roleid, int cs_index, int cs_sid, world* pPlane);
private:
	void CheckBattleResult(world * pPlane);
	void BattleEnd(world * pPlane);
	void SendDSBattleEnd();
	inline void AddMapNode(cs_user_map & map,gplayer* pPlayer)
	{
		int cs_index = pPlayer->cs_index;
		std::pair<int,int> val(pPlayer->ID.id,pPlayer->cs_sid);
		if(cs_index >= 0 && val.first >= 0)
		{
			map[cs_index].push_back(val);
		}
	}

	inline void DelMapNode(cs_user_map &map,gplayer* pPlayer)
	{
		int cs_index = pPlayer->cs_index;
		std::pair<int,int> val(pPlayer->ID.id,pPlayer->cs_sid);
		if(cs_index >= 0 && val.first >= 0)
		{
			cs_user_list & list = map[cs_index];
			int id = pPlayer->ID.id;
			for(size_t i = 0; i < list.size(); i++)
			{
				if(list[i].first == id)
				{
					list.erase(list.begin() + i);
					i --;
				}
			}
		}
	}
	
	inline void TryInsertPScoreMap(PSCORE_MAP& map,int& lock,int roleid,int state)
	{
		spin_autolock keeper(lock);
		PSCORE_MAP::iterator it = map.find(roleid);
		if(it == map.end())
		{
			personal_score ps;
			memset(&ps,0,sizeof(ps));
			ps.state = state;
			map.insert(PSCORE_MAP::value_type(roleid,ps));
		}
	}

	inline void UpdatePScoreDeath(PSCORE_MAP& map,int& lock,int roleid)
	{
		spin_autolock keeper(lock);
		PSCORE_MAP::iterator it = map.find(roleid);
		if(it != map.end())
		{
			it->second.death_count++;
			it->second.state = STATE_DEAD;
		}
	}

	inline void UpdatePScoreKill(PSCORE_MAP& map,int& lock,int roleid)
	{
		spin_autolock keeper(lock);
		PSCORE_MAP::iterator it = map.find(roleid);
		if(it != map.end())
		{
			it->second.kill_count ++;
		}
		int kill_bonus = 0;
		if(_data.defender_count > 0)
		{
			kill_bonus = KILL_BONUS / _data.defender_count;
		}
		PSCORE_MAP::iterator it_human = map.begin();
		for(;it_human != map.end();++it_human)
		{
			if(it_human->second.state == STATE_HUMAN)
			{
				it_human->second.assist_score += kill_bonus;
			}
		}
	
	}

	inline void UpdatePScoreInfect(PSCORE_MAP& map,int& lock,int roleid)
	{
		spin_autolock keeper(lock);
		PSCORE_MAP::iterator it = map.find(roleid);
		if(it != map.end())
		{
			it->second.infect_count ++;
		}
	}

	inline void UpdatePScoreBeInfected(PSCORE_MAP& map,int& lock,int roleid)
	{
		spin_autolock keeper(lock);
		PSCORE_MAP::iterator it = map.find(roleid);
		if(it != map.end())
		{
			it->second.beinfected_count ++;
			it->second.state = STATE_ZOMBIE;
		}
	}

	inline void UpdatePScoreDeserter(PSCORE_MAP& map,int&lock,int roleid)
	{
		spin_autolock keeper(lock);
		PSCORE_MAP::iterator it = map.find(roleid);
		if(it != map.end())
		{
			it->second.state = STATE_DESERTER;
		}
	}

	inline void UpdateSurvivorPos(world* pPlane,survivor_pos_info& s_p_info)
	{
		spin_autolock keeper(_lock_survivor_info);
		int now = g_timer.get_systime();
		if(now - s_p_info.timestamp <= SURVIVOR_POS_INTERVAL) return;

		SURVIVOR_POS_LIST& s_p_list = s_p_info.s_pos;
		SURVIVOR_POS_LIST::iterator it = s_p_list.begin();
		while(it != s_p_list.end())
		{
			world::object_info info;
			bool ret = pPlane->QueryObject(XID(GM_TYPE_PLAYER,it->roleid),info);
			PSCORE_MAP::iterator p_it = _pscore_map.find(it->roleid);
			if(ret && p_it != _pscore_map.end() && p_it->second.state == STATE_HUMAN)
			{
				it->pos = info.pos;
				++it;
			}
			else
			{
				it = s_p_list.erase(it);
			}
		}
		return;
	}

	inline void TryInsertSurvivorPos(int roleid)
	{
		spin_autolock keeper(_lock_survivor_info);
		survivor_pos sp;
		sp.roleid = roleid;
		sp.pos = A3DVECTOR(0,0,0);
		_survivor_info.s_pos.push_back(sp);
	}

		
public:
	bool AddAttacker()
	{
		if(_data.attacker_count >= _data.player_count_limit) return false;
		int p = interlocked_increment(&_data.attacker_count);
		if(p > _data.player_count_limit)
		{
			interlocked_decrement(&_data.attacker_count);
			return false;
		}
		else
		{
			return true;
		}
	}

	bool AddDefender()
	{
		if(_data.defender_count >= _data.player_count_limit) return false;
		int p = interlocked_increment(&_data.defender_count);
		if(p > _data.player_count_limit)
		{
			interlocked_decrement(&_data.defender_count);
			return false;
		}
		else
		{
			return true;
		}
	}

	void DelAttacker()
	{
		interlocked_decrement(&_data.attacker_count);
	}

	void DelDefender()
	{
		interlocked_decrement(&_data.defender_count);
	}

	void PlayerEnter(gplayer* pPlayer,int mask);	//MASK:1 attacker, 2 defender
	void PlayerLeave(gplayer* pPlayer,int mask,bool deserter = false);	//MASK:1 attacker, 2 defender
	void DestroyTrickBattle(world* pPlane);
	void NotifyClientScore();

};
#endif
