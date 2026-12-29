#ifndef __XMLDECODER_H
#define __XMLDECODER_H
// 角色模板 XML 解码器（138 版结构），与 xmlcoder.h 的输出严格配套。
// 轻量递归下降解析：只认 <role>/<base>/<status>/<pocket>/<equipment>/
// <storehouse>/<task>/<taskinventory>/<inv> 与
// <variable name="..." type="...">value</variable>。
#include <string>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "octets.h"
#include "groleforbid"
#include "grolebase"
#include "grolestatus"
#include "groleinventory"
#include "grolestorehouse"
#include "groletask"
#include "groledata"

typedef bool (*XmlVarFn)(const std::string &name, const std::string &type, const std::string &value, void *ctx);

class XmlDecoder
{
public:
	static bool Decode(const std::string &xml, GRoleData &out, int &roleid)
	{
		size_t p = xml.find_first_not_of(" \t\r\n");
		if (p == std::string::npos) return false;
		if (xml.compare(p, 5, "<?xml") == 0)
		{
			size_t e = xml.find("?>", p + 5);
			if (e == std::string::npos) return false;
			p = xml.find_first_not_of(" \t\r\n", e + 2);
			if (p == std::string::npos) return false;
		}
		std::string tag, opening, body;
		if (!parse_element(xml, p, tag, opening, body) || tag != "role" || opening != "role") return false;
		// 根节点必须唯一，闭合后只允许空白。
		if (xml.find_first_not_of(" \t\r\n", p) != std::string::npos) return false;

		GRoleBase base;
		GRoleStatus status;
		GRoleItem pocket, equipment;
		GRoleStorehouse storehouse;
		GRoleTask task;
		bool have[6] = {false, false, false, false, false, false};
		const char *tags[6] = {"base", "status", "pocket", "equipment", "storehouse", "task"};

		size_t i = 0;
		while (i < body.size())
		{
			if (body.find_first_not_of(" \t\r\n", i) == std::string::npos) break;
			std::string tag, opening, content;
			if (!parse_element(body, i, tag, opening, content)) return false;
			int which = -1;
			for (int t = 0; t < 6; ++t) if (tag == tags[t]) which = t;
			if (which < 0) continue;
			if (have[which] || opening != tag) return false;

			switch (which)
			{
			case 0: if (!parse_base(content, base, roleid)) return false; have[0] = true; break;
			case 1: if (!parse_status(content, status)) return false; have[1] = true; break;
			case 2: if (!parse_items(content, pocket.inv)) return false; have[2] = true; break;
			case 3: if (!parse_items(content, equipment.inv)) return false; have[3] = true; break;
			case 4: if (!parse_storehouse(content, storehouse)) return false; have[4] = true; break;
			case 5: if (!parse_task(content, task)) return false; have[5] = true; break;
			}
		}
		for (int t = 0; t < 6; ++t) if (!have[t]) return false;   // 六个数据块均必填

		out.base = base;
		out.status = status;
		out.inventory = pocket;
		out.equipment = equipment;
		out.storehouse = storehouse;
		out.task = task;
		return roleid >= 16 && roleid <= 31;
	}

private:
	// 读取当前层级的完整元素，校验嵌套闭合后再跳过整个子树。
	static bool parse_element(const std::string &xml, size_t &pos, std::string &tag,
		std::string &opening, std::string &content)
	{
		size_t lt = xml.find_first_not_of(" \t\r\n", pos);
		if (lt == std::string::npos || xml[lt] != '<') return false;
		std::vector<std::string> stack;
		size_t begin = 0;
		for (;;)
		{
			size_t gt = lt + 1;
			char quote = 0;
			for (; gt < xml.size(); ++gt)
			{
				char ch = xml[gt];
				if (ch == '<') return false;
				if (quote) { if (ch == quote) quote = 0; }
				else if (ch == '"' || ch == '\'') quote = ch;
				else if (ch == '>') break;
			}
			if (gt == xml.size()) return false;
			std::string token = xml.substr(lt + 1, gt - lt - 1);
			if (token.empty()) return false;
			bool closing = token[0] == '/';
			bool empty = !closing && token[token.size() - 1] == '/';
			size_t first = closing ? 1 : 0;
			size_t end = token.find_first_of(" \t\r\n/", first);
			std::string name = token.substr(first, end == std::string::npos ? end : end - first);
			if (name.empty() || name.find_first_of("!?=\"'") != std::string::npos) return false;
			if (closing)
			{
				if (token != "/" + name || stack.empty() || stack.back() != name) return false;
				stack.pop_back();
			}
			else
			{
				if (stack.empty()) { tag = name; opening = token; begin = gt + 1; }
				if (!empty) stack.push_back(name);
			}
			if (stack.empty())
			{
				content = empty ? std::string() : xml.substr(begin, lt - begin);
				pos = gt + 1;
				return true;
			}
			lt = xml.find('<', gt + 1);
			if (lt == std::string::npos) return false;
		}
	}

	static bool parse_hex(const std::string &v, Octets &out)
	{
		if (v.size() % 2 != 0) return false;
		out.clear();
		out.resize(v.size() / 2);
		unsigned char *dst = (unsigned char *)out.begin();
		for (size_t i = 0; i < v.size(); i += 2)
		{
			int hi = hex_digit(v[i]);
			int lo = hex_digit(v[i + 1]);
			if (hi < 0 || lo < 0) return false;
			dst[i / 2] = (unsigned char)((hi << 4) | lo);
		}
		return true;
	}

	static int hex_digit(char c)
	{
		if (c >= '0' && c <= '9') return c - '0';
		if (c >= 'a' && c <= 'f') return c - 'a' + 10;
		if (c >= 'A' && c <= 'F') return c - 'A' + 10;
		return -1;
	}

	static bool get_attribute(const std::string &opening, const std::string &attribute, std::string &value)
	{
		size_t p = 8;   // 跳过 variable 标签名，仅在本 opening tag 内读取属性
		bool found = false;
		while (p < opening.size())
		{
			if (opening[p] != ' ' && opening[p] != '\t' && opening[p] != '\r' && opening[p] != '\n') return false;
			p = opening.find_first_not_of(" \t\r\n", p);
			if (p == std::string::npos) break;
			size_t key = p;
			p = opening.find_first_of("= \t\r\n", p);
			if (p == std::string::npos || p == key) return false;
			std::string name = opening.substr(key, p - key);
			p = opening.find_first_not_of(" \t\r\n", p);
			if (p == std::string::npos || opening[p] != '=') return false;
			p = opening.find_first_not_of(" \t\r\n", p + 1);
			if (p == std::string::npos || (opening[p] != '"' && opening[p] != '\'')) return false;
			char quote = opening[p++];
			size_t end = opening.find(quote, p);
			if (end == std::string::npos) return false;
			if (name == attribute)
			{
				if (found) return false;
				value = opening.substr(p, end - p);
				found = true;
			}
			p = end + 1;
		}
		return found;
	}

	// 解析一段 variable 序列，逐项交给回调
	static bool parse_variables(const std::string &content, XmlVarFn fn, void *ctx)
	{
		size_t i = 0;
		while (i < content.size())
		{
			if (content.find_first_not_of(" \t\r\n", i) == std::string::npos) break;
			std::string tag, opening, value;
			if (!parse_element(content, i, tag, opening, value)) return false;
			if (tag != "variable") continue;
			std::string name, type;
			if (!get_attribute(opening, "name", name) || !get_attribute(opening, "type", type)) return false;
			if (!fn(name, type, value, ctx)) return false;
		}
		return true;
	}

	struct BaseCtx { GRoleBase *b; int *rid; };
	static bool var_base(const std::string &name, const std::string &type, const std::string &v, void *c)
	{
		BaseCtx *x = (BaseCtx *)c;
		if (name == "id" && type == "int") { *x->rid = atoi(v.c_str()); return true; }
		if (name == "version") { x->b->version = (char)atoi(v.c_str()); return true; }
		if (name == "userid") { x->b->userid = (unsigned int)atoi(v.c_str()); return true; }
		if (name == "race") { x->b->race = atoi(v.c_str()); return true; }
		if (name == "cls") { x->b->cls = atoi(v.c_str()); return true; }
		if (name == "gender") { x->b->gender = (unsigned char)atoi(v.c_str()); return true; }
		if (name == "custom_stamp") { x->b->custom_stamp = (unsigned int)atoi(v.c_str()); return true; }
		if (name == "status") { x->b->status = (unsigned char)atoi(v.c_str()); return true; }
		if (name == "delete_time") { x->b->delete_time = atoi(v.c_str()); return true; }
		if (name == "create_time") { x->b->create_time = atoi(v.c_str()); return true; }
		if (name == "lastlogin_time") { x->b->lastlogin_time = atoi(v.c_str()); return true; }
		if (name == "spouse") { x->b->spouse = (unsigned int)atoi(v.c_str()); return true; }
		if (type == "Octets")
		{
			Octets o;
			if (!parse_hex(v, o)) return false;
			if (name == "name") x->b->name = o;
			else if (name == "custom_data") x->b->custom_data = o;
			else if (name == "config_data") x->b->config_data = o;
			else if (name == "help_states") x->b->help_states = o;
			else if (name == "reserved1") x->b->reserved1 = o;
			else if (name == "reserved2") x->b->reserved2 = o;
			return true;
		}
		return true;   // 未知字段忽略（向前兼容）
	}

	static bool var_forbid(const std::string &name, const std::string &type, const std::string &v, void *c)
	{
		GRoleForbid *i = (GRoleForbid *)c;
		if (name == "type") { i->type = (unsigned char)atoi(v.c_str()); return true; }
		if (name == "time") { i->time = atoi(v.c_str()); return true; }
		if (name == "createtime") { i->createtime = atoi(v.c_str()); return true; }
		if (name == "reason")
		{
			if (type != "Octets") return false;
			return parse_hex(v, i->reason);
		}
		return true;
	}

	static bool parse_forbid(const std::string &content, GRoleForbid &fb)
	{
		return parse_variables(content, var_forbid, &fb);
	}

	static bool parse_base(const std::string &content, GRoleBase &base, int &roleid)
	{
		// <forbid>...</forbid> 块（编码端逐条展开）
		size_t i = 0;
		while (i < content.size())
		{
			size_t lt = content.find("<forbid>", i);
			if (lt == std::string::npos) break;
			size_t close = content.find("</forbid>", lt);
			if (close == std::string::npos) return false;
			GRoleForbid fb;
			if (!parse_forbid(content.substr(lt + 8, close - lt - 8), fb)) return false;
			base.forbid.push_back(fb);
			i = close + 9;
		}
		BaseCtx ctx = { &base, &roleid };
		return parse_variables(content, var_base, &ctx);
	}

	struct StatusCtx { GRoleStatus *s; };
	static bool var_status(const std::string &name, const std::string &type, const std::string &v, void *c)
	{
		GRoleStatus *s = ((StatusCtx *)c)->s;
		if (name == "version") { s->version = (char)atoi(v.c_str()); return true; }
		if (name == "level") { s->level = atoi(v.c_str()); return true; }
		if (name == "level2") { s->level2 = atoi(v.c_str()); return true; }
		if (name == "exp") { s->exp = atoi(v.c_str()); return true; }
		if (name == "sp") { s->sp = atoi(v.c_str()); return true; }
		if (name == "pp") { s->pp = atoi(v.c_str()); return true; }
		if (name == "hp") { s->hp = atoi(v.c_str()); return true; }
		if (name == "mp") { s->mp = atoi(v.c_str()); return true; }
		if (name == "posx") { s->posx = (float)atof(v.c_str()); return true; }
		if (name == "posy") { s->posy = (float)atof(v.c_str()); return true; }
		if (name == "posz") { s->posz = (float)atof(v.c_str()); return true; }
		if (name == "worldtag") { s->worldtag = atoi(v.c_str()); return true; }
		if (name == "money") { s->money = (unsigned int)atoi(v.c_str()); return true; }
		if (name == "invader_state") { s->invader_state = atoi(v.c_str()); return true; }
		if (name == "invader_time") { s->invader_time = atoi(v.c_str()); return true; }
		if (name == "pariah_time") { s->pariah_time = atoi(v.c_str()); return true; }
		if (name == "factionid") { s->factionid = (unsigned int)atoi(v.c_str()); return true; }
		if (name == "factionrole") { s->factionrole = atoi(v.c_str()); return true; }
		if (name == "reputation") { s->reputation = atoi(v.c_str()); return true; }
		if (name == "dbltime_expire") { s->dbltime_expire = atoi(v.c_str()); return true; }
		if (name == "dbltime_mode") { s->dbltime_mode = atoi(v.c_str()); return true; }
		if (name == "dbltime_begin") { s->dbltime_begin = atoi(v.c_str()); return true; }
		if (name == "dbltime_used") { s->dbltime_used = atoi(v.c_str()); return true; }
		if (name == "dbltime_max") { s->dbltime_max = atoi(v.c_str()); return true; }
		if (name == "time_used") { s->time_used = atoi(v.c_str()); return true; }
		if (name == "timestamp") { s->timestamp = atoi(v.c_str()); return true; }
		if (name == "inventory_size") { s->inventory_size = (unsigned int)atoi(v.c_str()); return true; }
		if (name == "reserved3") { s->reserved3 = (char)atoi(v.c_str()); return true; }
		if (name == "storesize") { s->storesize = (unsigned short)atoi(v.c_str()); return true; }
		if (type == "Octets")
		{
			Octets o;
			if (!parse_hex(v, o)) return false;
			if (name == "custom_status") s->custom_status = o;
			else if (name == "filter_data") s->filter_data = o;
			else if (name == "charactermode") s->charactermode = o;
			else if (name == "instancekeylist") s->instancekeylist = o;
			else if (name == "diplomacy_point") s->diplomacy_point = o;
			else if (name == "extraprop") s->extraprop = o;
			else if (name == "title_data") s->title_data = o;
			else if (name == "dbltime_data") s->dbltime_data = o;
			else if (name == "petcorral") s->petcorral = o;
			else if (name == "property") s->property = o;
			else if (name == "var_data") s->var_data = o;
			else if (name == "skills") s->skills = o;
			else if (name == "storehousepasswd") s->storehousepasswd = o;
			else if (name == "waypointlist") s->waypointlist = o;
			else if (name == "coolingtime") s->coolingtime = o;
			return true;
		}
		return true;   // 未知字段忽略
	}

	static bool parse_status(const std::string &content, GRoleStatus &status)
	{
		StatusCtx ctx = { &status };
		return parse_variables(content, var_status, &ctx);
	}

	struct InvCtx { GRoleInventory *i; };
	static bool var_inv(const std::string &name, const std::string &type, const std::string &v, void *c)
	{
		GRoleInventory *i = ((InvCtx *)c)->i;
		if (type != "int" && type != "byte" && type != "Octets") return false;
		if (name == "data")
		{
			if (type != "Octets") return false;
			return parse_hex(v, i->data);
		}
		int n = atoi(v.c_str());
		if (name == "id") i->id = (unsigned int)n;
		else if (name == "pos") i->pos = n;
		else if (name == "count") i->count = n;
		else if (name == "max_count") i->max_count = n;
		else if (name == "container_id") i->container_id = (unsigned char)n;
		else if (name == "guid1") i->guid1 = n;
		else if (name == "guid2") i->guid2 = n;
		else if (name == "mask") i->mask = n;
		else if (name == "proctype") i->proctype = n;
		return true;
	}

	static bool parse_inv(const std::string &content, GRoleInventory &inv)
	{
		InvCtx ctx = { &inv };
		return parse_variables(content, var_inv, &ctx);
	}

	static bool parse_items(const std::string &content, GRoleInventoryVector &inv)
	{
		size_t i = 0;
		while (i < content.size())
		{
			if (content.find_first_not_of(" \t\r\n", i) == std::string::npos) break;
			std::string tag, opening, value;
			if (!parse_element(content, i, tag, opening, value)) return false;
			if (tag != "inv") continue;
			if (opening != "inv") return false;
			GRoleInventory item;
			if (!parse_inv(value, item)) return false;
			inv.push_back(item);
		}
		return true;
	}

	struct StoreCtx { GRoleStorehouse *s; };
	static bool var_store(const std::string &name, const std::string &type, const std::string &v, void *c)
	{
		if (name == "money" && type == "int")
		{ ((StoreCtx *)c)->s->money = (unsigned int)atoi(v.c_str()); return true; }
		return true;
	}

	static bool parse_storehouse(const std::string &content, GRoleStorehouse &storehouse)
	{
		StoreCtx ctx = { &storehouse };
		if (!parse_variables(content, var_store, &ctx)) return false;
		return parse_items(content, storehouse.inv);
	}

	struct TaskCtx { GRoleTask *t; };
	static bool var_task(const std::string &name, const std::string &type, const std::string &v, void *c)
	{
		if (type != "Octets") return true;
		Octets o;
		if (!parse_hex(v, o)) return false;
		if (name == "task") ((TaskCtx *)c)->t->task = o;
		else if (name == "taskcomplete") ((TaskCtx *)c)->t->taskcomplete = o;
		else if (name == "taskfinishtime") ((TaskCtx *)c)->t->taskfinishtime = o;
		return true;
	}

	static bool parse_task(const std::string &content, GRoleTask &task)
	{
		TaskCtx ctx = { &task };
		if (!parse_variables(content, var_task, &ctx)) return false;
		size_t i = 0;
		while (i < content.size())
		{
			if (content.find_first_not_of(" \t\r\n", i) == std::string::npos) break;
			std::string tag, opening, value;
			if (!parse_element(content, i, tag, opening, value)) return false;
			if (tag != "taskinventory") continue;
			if (opening != "taskinventory") return false;
			if (!parse_items(value, task.taskinventory.inv)) return false;
		}
		return true;
	}
};

#endif
