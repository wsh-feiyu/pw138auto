#ifndef __XMLCODER_H
#define __XMLCODER_H
// 角色模板 XML 编码器（138 版结构）。
// 服务于控制台命令 "modelos"：
//   exportrole -> XmlCoder 输出；importrole -> XmlDecoder 解析（xmldecoder.h）。
// 格式约定（见 modelos\README.txt）：
//   标量   <variable name="字段" type="int|byte|short|float|long">值</variable>
//   Octets <variable name="字段" type="Octets">HEX十六进制</variable>
//   物品   <inv> 块，一件物品一块（pocket/equipment/storehouse/taskinventory）
#include <string>
#include <cstdio>
#include <cstring>
#include "octets.h"
#include "groleforbid"
#include "grolebase"
#include "grolestatus"
#include "groleinventory"
#include "grolestorehouse"
#include "groletask"
#include "groledata"

class XmlCoder
{
public:
	XmlCoder() : roleid_(0) {}

	// roleid 是 base 表的 key（GRoleBase 结构本身不含 id），
	// 由编码端额外输出 <variable name="id">，供解码端定位。
	void set_roleid(int id) { roleid_ = id; }

	void append_header()
	{
		data_ = "<?xml version=\"1.0\"?>\n";
	}

	const char * c_str() const
	{
		return data_.c_str();
	}

	void append_variable(const char *name, const char *type, const std::string &value)
	{
		data_ += "<variable name=\"";
		data_ += name;
		data_ += "\" type=\"";
		data_ += type;
		data_ += "\">";
		data_ += value;
		data_ += "</variable>\n";
	}

	static std::string num(int v) { char b[32]; sprintf(b, "%d", v); return b; }
	static std::string num(unsigned int v) { char b[32]; sprintf(b, "%u", v); return b; }
	static std::string num(char v) { char b[16]; sprintf(b, "%d", (int)(unsigned char)v); return b; }
	static std::string num(unsigned char v) { char b[16]; sprintf(b, "%u", (unsigned int)v); return b; }
	static std::string num(short v) { char b[16]; sprintf(b, "%d", v); return b; }
	static std::string num(unsigned short v) { char b[16]; sprintf(b, "%u", v); return b; }
	static std::string num(float v) { char b[64]; sprintf(b, "%.9g", v); return b; }
	static std::string num(int64_t v) { char b[32]; sprintf(b, "%lld", (long long)v); return b; }

	const std::string toString(char v) { return num(v); }
	const std::string toString(short v) { return num(v); }
	const std::string toString(int v) { return num(v); }
	const std::string toString(float v) { return num(v); }
	const std::string toString(int64_t v) { return num(v); }
	const std::string toString(const Octets &x) { return hex(x); }

	static std::string hex(const Octets &x)
	{
		std::string out;
		out.reserve(x.size() * 2);
		char b[4];
		const unsigned char *p = (const unsigned char *)x.begin();
		for (size_t i = 0; i < x.size(); ++i)
		{
			sprintf(b, "%02x", p[i]);
			out += b;
		}
		return out;
	}

	void append(const char *name, char v) { append_variable(name, "byte", num(v)); }
	void append(const char *name, unsigned char v) { append_variable(name, "byte", num(v)); }
	void append(const char *name, short v) { append_variable(name, "short", num(v)); }
	void append(const char *name, unsigned short v) { append_variable(name, "short", num(v)); }
	void append(const char *name, int v) { append_variable(name, "int", num(v)); }
	void append(const char *name, unsigned int v) { append_variable(name, "int", num(v)); }
	void append(const char *name, float v) { append_variable(name, "float", num(v)); }
	void append(const char *name, int64_t v) { append_variable(name, "long", num(v)); }
	void append(const char *name, const Octets &x) { append_variable(name, "Octets", hex(x)); }

	// 禁言列表（GRoleForbidVector）：逐条展开
	void append(const char *name, const GNET::GRoleForbidVector &x)
	{
		for (GNET::GRoleForbidVector::const_iterator it = x.begin(); it != x.end(); ++it)
			append(name, *it);
	}

	// 禁言等向量容器：逐条展开
	template <typename T>
	void append(const char *name, const std::vector<T> &x)
	{
		for (typename std::vector<T>::const_iterator i = x.begin(); i != x.end(); ++i)
			append(name, *i);
	}

	void append(const char *name, const GRoleForbid &x)
	{
		data_ += "<";
		data_ += name;
		data_ += ">\n";
		append("type", x.type);
		append("time", x.time);
		append("createtime", x.createtime);
		append("reason", x.reason);
		data_ += "</";
		data_ += name;
		data_ += ">\n";
	}

	// 一件物品一个 <inv> 块（可编辑）
	void append(const char *name, const GRoleInventory &x)
	{
		(void)name;
		data_ += "<inv>\n";
		append("id", x.id);
		append("pos", x.pos);
		append("count", x.count);
		append("max_count", x.max_count);
		append("container_id", x.container_id);
		append("data", x.data);
		append("guid1", x.guid1);
		append("guid2", x.guid2);
		append("mask", x.mask);
		append("proctype", x.proctype);
		data_ += "</inv>\n";
	}

	// 容器类：逐件输出物品
	void append_items(const GRoleInventoryVector &inv)
	{
		for (GRoleInventoryVector::const_iterator it = inv.begin(), end = inv.end(); it != end; ++it)
			append("inv", *it);
	}

	void append(const char *name, const GRoleItem &x)
	{
		data_ += "<";
		data_ += name;
		data_ += ">\n";
		append_items(x.inv);
		data_ += "</";
		data_ += name;
		data_ += ">\n";
	}

	void append(const char *name, const GRoleStorehouse &x)
	{
		data_ += "<";
		data_ += name;
		data_ += ">\n";
		append("money", x.money);
		append_items(x.inv);
		data_ += "</";
		data_ += name;
		data_ += ">\n";
	}

	void append(const char *name, const GRoleTask &x)
	{
		data_ += "<";
		data_ += name;
		data_ += ">\n";
		append("task", x.task);
		append("taskcomplete", x.taskcomplete);
		append("taskfinishtime", x.taskfinishtime);
		append("taskinventory", x.taskinventory);
		data_ += "</";
		data_ += name;
		data_ += ">\n";
	}

	void append(const char *name, const GRoleBase &x)
	{
		data_ += "<";
		data_ += name;
		data_ += ">\n";
		append("id", roleid_);
		append("version", x.version);
		append("userid", x.userid);
		append("name", x.name);
		append("race", x.race);
		append("cls", x.cls);
		append("gender", x.gender);
		append("custom_data", x.custom_data);
		append("config_data", x.config_data);
		append("custom_stamp", x.custom_stamp);
		append("status", x.status);
		append("delete_time", x.delete_time);
		append("create_time", x.create_time);
		append("lastlogin_time", x.lastlogin_time);
		append("forbid", x.forbid);
		append("spouse", x.spouse);
		append("help_states", x.help_states);
		append("reserved1", x.reserved1);
		append("reserved2", x.reserved2);
		data_ += "</";
		data_ += name;
		data_ += ">\n";
	}

	void append(const char *name, const GRoleStatus &x)
	{
		data_ += "<";
		data_ += name;
		data_ += ">\n";
		append("version", x.version);
		append("level", x.level);
		append("level2", x.level2);
		append("exp", x.exp);
		append("sp", x.sp);
		append("pp", x.pp);
		append("hp", x.hp);
		append("mp", x.mp);
		append("posx", x.posx);
		append("posy", x.posy);
		append("posz", x.posz);
		append("worldtag", x.worldtag);
		append("money", x.money);
		append("invader_state", x.invader_state);
		append("invader_time", x.invader_time);
		append("pariah_time", x.pariah_time);
		append("factionid", x.factionid);
		append("factionrole", x.factionrole);
		append("reputation", x.reputation);
		append("custom_status", x.custom_status);
		append("filter_data", x.filter_data);
		append("charactermode", x.charactermode);
		append("instancekeylist", x.instancekeylist);
		append("dbltime_expire", x.dbltime_expire);
		append("dbltime_mode", x.dbltime_mode);
		append("dbltime_begin", x.dbltime_begin);
		append("dbltime_used", x.dbltime_used);
		append("dbltime_max", x.dbltime_max);
		append("time_used", x.time_used);
		append("timestamp", x.timestamp);
		append("inventory_size", x.inventory_size);
		append("diplomacy_point", x.diplomacy_point);
		append("extraprop", x.extraprop);
		append("title_data", x.title_data);
		append("reserved3", x.reserved3);
		append("dbltime_data", x.dbltime_data);
		append("storesize", x.storesize);
		append("petcorral", x.petcorral);
		append("property", x.property);
		append("var_data", x.var_data);
		append("skills", x.skills);
		append("storehousepasswd", x.storehousepasswd);
		append("waypointlist", x.waypointlist);
		append("coolingtime", x.coolingtime);
		data_ += "</";
		data_ += name;
		data_ += ">\n";
	}

	void append(const char *name, const GRoleData &x)
	{
		data_ += "<";
		data_ += name;
		data_ += ">\n";
		append("base", x.base);
		append("status", x.status);
		append("pocket", x.inventory);
		append("equipment", x.equipment);
		append("storehouse", x.storehouse);
		append("task", x.task);
		data_ += "</";
		data_ += name;
		data_ += ">\n";
	}

private:
	std::string data_;
	int roleid_;
};

#endif
