// server.properties 和 INI（gamesys.conf）修补辅助函数
#pragma once
#include "common.h"

struct PropDef { const char *key, *def, *comment; };

inline const PropDef PROP_DEFS[] = {
	{ "server-name",       "Perfect World",  "显示在控制台的服务器名称" },
	{ "zone-id",           "1",              "区服 ID（服务器编号）- 建议保持 1" },
	{ "aid",               "1",              "大区 ID（服务器组）- 建议保持 1" },
	{ "link-port",         "29000",          "玩家连接的 TCP 端口（glinkd）。需在防火墙/路由器中放行" },
	{ "link-bind-address", "0.0.0.0",        "glinkd 监听地址（0.0.0.0 = 所有网卡）" },
	{ "max-players",       "3000",           "glinkd 最大连接玩家数" },
	{ "max-conn-per-ip",   "10",             "glinkd 每个 IP 允许的并发连接数；超出则拒绝（0 = 无限制；127.0.0.1 不计入）" },
	{ "auth-port",         "29200",          "内置 auth 的内部端口（gdeliveryd 连接此处）" },
	{ "auto-restart",      "true",           "服务崩溃后自动重启" },
	{ "start-gs",          "auto",           "auto = 若有世界数据则启动 gs；true / false" },
	{ "gs-instances",      "gs01",      "gs 的地图实例（逗号分隔）；gs01 = 主地图" },
	{ "gamed-dir",         "gamed",          "游戏服务器数据文件夹（config/、world/、gs.conf ...）" },
	{ "gm-on-create",      "false",          "新建账号直接成为 GM" },
	{ "backup-interval",   "6h",             "账号和角色的自动备份到 backups\\auto_...：30m, 6h, 1d...（最小 5 分钟）；0 = 关闭" },
	{ "backup-keep",       "10",             "保留的自动备份数量；旧的会被删除（0 = 全部保留）" },
	{ "accounts-db",       "accounts.db",    "账号数据库（SQLite），相对于 pwserver 文件夹或完整路径" },
	{ "debug",             "false",          "显示 auth 的调试消息" },
	{ "exp-rate",          "1",              "服务器 EXP 倍率（1 到 10，步长 0.5）- 使用 exp 命令" },
	{ "exp-rate-until",    "0",              "EXP 活动的结束时间（年-月-日 时:分）；0 = 无结束。之后恢复为 1" },
	{ "drop-rate",         "1",              "物品掉落：1 = 正常，2 = 双倍 - 使用 drop 命令" },
	{ "drop-rate-until",   "0",              "掉落活动的结束时间（年-月-日 时:分）；0 = 无结束。之后恢复为 1" },
	{ "fallback-pos",      "510 650",        "地图关闭时玩家进入主世界 (gs01) 的坐标：地图坐标 X Y，高度可选（无高度 = 地面）。留空 = 关闭。重启 gs 和 gdeliveryd 后生效" },
};

class Properties
{
	std::map<std::string, std::string> v;
	mutable std::recursive_mutex mu;   // 控制台和 exp 事件线程都会使用它
public:
	std::string path;

	bool load(const std::string &p)
	{
		path = p;
		bool existed = file_exists(p);
		std::string data;
		if (existed) read_file(p, data);
		for (const std::string &raw : split(data, '\n')) {
			std::string l = trim(raw);
			if (l.empty() || l[0] == '#' || l[0] == '!') continue;
			size_t eq = l.find('=');
			if (eq == std::string::npos) continue;
			v[trim(l.substr(0, eq))] = trim(l.substr(eq + 1));
		}
		bool missing = false;
		for (const PropDef &d : PROP_DEFS) {
			if (!v.count(d.key)) { v[d.key] = d.def; missing = true; }
			// 新版 pwserver 中描述发生变化：重写（值保留）
			if (data.find(std::string("# ") + d.comment + "\r\n") == std::string::npos) missing = true;
		}
		if (!existed || missing) save();
		return existed;
	}

	void set(const std::string &k, const std::string &value)
	{
		std::lock_guard<std::recursive_mutex> l(mu);
		v[k] = value;
	}

	void save()
	{
		std::lock_guard<std::recursive_mutex> l(mu);
		std::ostringstream o;
		o << "# 服务器配置 - 编辑后重启 pwserver 生效\r\n";
		o << "# Gerado em " << now_str("%Y-%m-%d %H:%M:%S") << "\r\n";
		std::set<std::string> known;
		for (const PropDef &d : PROP_DEFS) {
			o << "\r\n# " << d.comment << "\r\n" << d.key << "=" << v[d.key] << "\r\n";
			known.insert(d.key);
		}
		for (auto &kv : v)
			if (!known.count(kv.first)) o << kv.first << "=" << kv.second << "\r\n";
		write_file(path, o.str());
	}

	std::string get(const std::string &k) const
	{
		std::lock_guard<std::recursive_mutex> l(mu);
		auto it = v.find(k);
		return it == v.end() ? std::string() : it->second;
	}
	int geti(const std::string &k) const { return atoi(get(k).c_str()); }
	bool getb(const std::string &k) const
	{
		std::string s = lower(get(k));
		return s == "true" || s == "1" || s == "yes" || s == "sim";
	}
};

inline Properties g_props;

// ===================================================================== conf（ini）修补

// 在 [section] 内设置 "key = value"，保持文件原有的布局/编码。
// 缺失时添加该键（或该 section）。
inline void conf_set(std::string &text, const std::string &section, const std::string &key, const std::string &value)
{
	std::vector<std::string> lines = split(text, '\n');
	std::string cur;
	int sec_start = -1, sec_end = -1;
	for (size_t i = 0; i < lines.size(); ++i) {
		std::string l = trim(lines[i]);
		if (!l.empty() && l[0] == '[') {
			size_t e = l.find(']');
			std::string name = e == std::string::npos ? l.substr(1) : l.substr(1, e - 1);
			if (sec_start >= 0 && sec_end < 0) sec_end = (int)i;
			cur = name;
			if (name == section && sec_start < 0) sec_start = (int)i;
			continue;
		}
		if (cur != section || l.empty() || l[0] == ';' || l[0] == '#') continue;
		size_t eq = l.find('=');
		if (eq == std::string::npos) continue;
		if (trim(l.substr(0, eq)) != key) continue;
		// 保留到 '=' 为止的内容及其后的空白
		std::string &raw = lines[i];
		size_t req = raw.find('=');
		size_t vs = raw.find_first_not_of(" \t", req + 1);
		std::string cr = (!raw.empty() && raw.back() == '\r') ? "\r" : "";
		raw = raw.substr(0, vs == std::string::npos ? req + 1 : vs) + value + cr;
		text.clear();
		for (size_t j = 0; j < lines.size(); ++j) { text += lines[j]; if (j + 1 < lines.size()) text += '\n'; }
		return;
	}
	if (sec_start < 0) {
		if (!text.empty() && text.back() != '\n') text += "\n";
		text += "\n[" + section + "]\n" + key + "\t\t=\t" + value + "\n";
		return;
	}
	if (sec_end < 0) sec_end = (int)lines.size();
	// 插入到 section 末尾空行之前
	int at = sec_end;
	while (at - 1 > sec_start && trim(lines[at - 1]).empty()) --at;
	lines.insert(lines.begin() + at, key + "\t\t=\t" + value);
	text.clear();
	for (size_t j = 0; j < lines.size(); ++j) { text += lines[j]; if (j + 1 < lines.size()) text += '\n'; }
}

inline std::string conf_get(const std::string &text, const std::string &section, const std::string &key)
{
	std::string cur;
	for (const std::string &raw : split(text, '\n')) {
		std::string l = trim(raw);
		if (!l.empty() && l[0] == '[') {
			size_t e = l.find(']');
			cur = e == std::string::npos ? l.substr(1) : l.substr(1, e - 1);
			continue;
		}
		if (cur != section || l.empty() || l[0] == ';' || l[0] == '#') continue;
		size_t eq = l.find('=');
		if (eq != std::string::npos && trim(l.substr(0, eq)) == key) return trim(l.substr(eq + 1));
	}
	return std::string();
}

inline std::vector<std::string> conf_sections(const std::string &text)
{
	std::vector<std::string> out;
	for (const std::string &raw : split(text, '\n')) {
		std::string l = trim(raw);
		if (l.empty() || l[0] != '[') continue;
		size_t e = l.find(']');
		out.push_back(e == std::string::npos ? l.substr(1) : l.substr(1, e - 1));
	}
	return out;
}

// Linux 配置允许客户端 "连接" 到 0.0.0.0（=本机）；Winsock
// 拒绝该地址，因此所有指向 0.0.0.0 的 *Client section 都改为 127.0.0.1
inline void conf_fix_client_addresses(std::string &c)
{
	for (const std::string &s : conf_sections(c))
		if (s.find("Client") != std::string::npos && conf_get(c, s, "address") == "0.0.0.0")
			conf_set(c, s, "address", "127.0.0.1");
}

inline bool is_number(const std::string &s)
{
	return !s.empty() && s.find_first_not_of("0123456789") == std::string::npos;
}
