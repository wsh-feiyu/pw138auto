// 守护进程：工作目录、配置、启停顺序、看门狗、地图
#pragma once
#include "auth.h"
#include "homeconfig.h"

inline bool port_open(int port)
{
	SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	sockaddr_in a = {};
	a.sin_family = AF_INET;
	a.sin_port = htons((u_short)port);
	a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	bool ok = connect(s, (sockaddr *)&a, sizeof(a)) == 0;
	if (ok && port == 29100) {
		// gdeliveryd 将其 link 端口上的任何连接视为 glinkd，关闭时
		// 记录 "Disconnect from linkserver"；以 Web 工具宣告（AnnounceLinkType 372, LINK_TYPE_IWEB）
		// 使探测不被记录
		std::string lt(1, '\0');
		std::string f = frame(372, lt);
		send(s, f.data(), (int)f.size(), 0);
		Sleep(200);   // 让 gdeliveryd 在关闭前读取
	}
	closesocket(s);
	return ok;
}

inline bool port_free(int port, const char *bind_addr = "0.0.0.0")
{
	SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	BOOL excl = TRUE;
	setsockopt(s, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, (const char *)&excl, sizeof(excl));
	sockaddr_in a = {};
	a.sin_family = AF_INET;
	a.sin_port = htons((u_short)port);
	a.sin_addr.s_addr = inet_addr(bind_addr);
	bool ok = bind(s, (sockaddr *)&a, sizeof(a)) == 0;
	closesocket(s);
	return ok;
}

struct Service
{
	std::string name;
	std::string exe;                        // file in bin/
	std::vector<std::string> args;
	std::string workdir;                    // absolute
	int ready_port = 0;                     // 127.0.0.1 port that means "up"
	int ready_timeout = 60;                 // seconds
	std::string quit_file;                  // graceful stop: create it, wait for exit
	int quit_timeout = 0;
	int color = C_CYAN;
	bool optional = false;

	HANDLE proc = NULL;
	DWORD pid = 0;
	std::thread reader;
	bool wanted = false;                    // should be running
	std::atomic<bool> starting{false};      // start_one() is waiting for it
	std::vector<time_t> crashes;
};

class Manager
{
public:
	std::string base, bin, templates, run, gamed;
	HANDLE job = NULL;
	std::vector<std::unique_ptr<Service>> services;   // start order
	std::recursive_mutex m;
	std::atomic<bool> stopping{false};
	// Delivery emits ASCII readiness events; older Chinese logs are also accepted.
	std::atomic<bool> main_world_ready{false};
	std::atomic<bool> quit{false};
	std::thread watchdog;
	std::thread follower;        // world2.formatlog

	std::string gsconf;          // gamed\gs.conf (instance list)
	bool gs_enabled = false;

	Service *find(const std::string &name)
	{
		std::lock_guard<std::recursive_mutex> l(m);
		for (size_t i = 0; i < services.size(); ++i)
			if (lower(services[i]->name) == lower(name)) return services[i].get();
		return nullptr;
	}

	// ---------------------------------------------------------------- maps (gs instances)

	struct MapInfo { std::string inst; int tag, index; std::string path; bool data; std::string name; };

	// gamed\maps.txt: "instance=name", editable by the admin
	std::map<std::string, std::string> map_names()
	{
		std::map<std::string, std::string> names;
		std::string text;
		if (!read_file(gamed + "\\maps.txt", text)) return names;
		if (text.compare(0, 3, "\xEF\xBB\xBF") == 0) text.erase(0, 3);   // UTF-8 BOM
		for (const std::string &raw : split(text, '\n')) {
			std::string l = trim(raw);
			if (l.empty() || l[0] == '#' || l[0] == ';') continue;
			size_t eq = l.find('=');
			if (eq == std::string::npos) continue;
			std::string v = trim(l.substr(eq + 1));
			names[lower(trim(l.substr(0, eq)))] = valid_utf8(v) ? v : to_utf8_display(v);
		}
		return names;
	}

	std::string map_label(const std::string &inst)
	{
		for (const MapInfo &mi : maps())
			if (mi.inst == inst) return mi.name.empty() ? inst : inst + " (" + mi.name + ")";
		return inst;
	}

	bool instance_exists(const std::string &inst)
	{
		return !conf_get(gsconf, "World_" + inst, "tag").empty() || !conf_get(gsconf, "Instance_" + inst, "tag").empty();
	}

	std::vector<MapInfo> maps()
	{
		std::vector<MapInfo> v;
		std::map<std::string, std::string> names = map_names();
		for (const std::string &sec : conf_sections(gsconf)) {
			std::string inst;
			if (sec.compare(0, 6, "World_") == 0) inst = sec.substr(6);
			else if (sec.compare(0, 9, "Instance_") == 0) inst = sec.substr(9);
			else continue;
			std::string tag = conf_get(gsconf, sec, "tag");
			if (tag.empty()) continue;
			MapInfo mi;
			mi.inst = inst;
			mi.tag = atoi(tag.c_str());
			mi.index = atoi(conf_get(gsconf, sec, "index").c_str());
			mi.path = conf_get(gsconf, sec, "base_path");
			std::string p = mi.path;
			while (!p.empty() && (p.back() == '/' || p.back() == '\\')) p.pop_back();
			mi.data = !p.empty() && dir_exists(gamed + "\\config\\" + p);
			auto nm = names.find(lower(inst));
			if (nm != names.end()) mi.name = nm->second;
			v.push_back(mi);
		}
		return v;
	}

	static std::string gs_service_name(const std::string &inst) { return inst == "gs01" ? "gs" : "gs-" + inst; }

	// gs maps: logs\mapas\<instance>; the other services keep using latest.log
	static std::string log_folder(const Service *s)
	{
		if (s->exe == "gs.exe" && !s->args.empty()) return "maps\\" + s->args[0];
		return std::string();
	}

	// "gs", "gs01", "is61", "gs-is61", or a world tag ("161") -> instance name
	std::string resolve_instance(const std::string &arg)
	{
		std::string a = lower(arg);
		if (a == "gs") return "gs01";
		if (a.compare(0, 3, "gs-") == 0) a = a.substr(3);
		for (const MapInfo &mi : maps()) {
			if (lower(mi.inst) == a) return mi.inst;
			if (is_number(a) && mi.tag == atoi(a.c_str())) return mi.inst;
		}
		return std::string();
	}

	Service *add_gs(const std::string &inst)
	{
		std::lock_guard<std::recursive_mutex> l(m);
		if (Service *s = find(gs_service_name(inst))) return s;
		std::unique_ptr<Service> s(new Service);
		s->name = gs_service_name(inst);
		s->exe = "gs.exe";
		s->args = { inst, "gs.conf", "gmserver.conf", "gsalias.conf" };
		s->workdir = gamed;
		s->ready_port = 0;
		s->color = C_WHITE;
		services.push_back(std::move(s));
		return services.back().get();
	}

	// map name for a gs id (glinkd lineid = gs.conf index)
	std::string map_of_line(int line)
	{
		for (const MapInfo &mi : maps()) if (mi.index == line) return mi.inst;
		return std::string();
	}

	// ---------------------------------------------------------------- world2.formatlog

	// glinkd logs rolelogin/rolelogout/logout through the logservice; follow
	// the file to know which character each account is playing
	void follow_formatlog()
	{
		std::string conf, path = "./logs/world2.formatlog";
		if (read_file(run + "\\logservice\\logservice.conf", conf)) {
			std::string p = conf_get(conf, "logservice", "fd_formatlog");
			if (!p.empty()) path = p;
		}
		for (char &c : path) if (c == '/') c = '\\';
		if (!(path.size() > 1 && path[1] == ':')) path = run + "\\logservice\\" + path;
		long long pos = -1;   // -1: start at the current end (old sessions are history)
		std::string partial;
		while (!quit) {
			Sleep(500);
			HANDLE h = CreateFileW(widen(path).c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
			                       NULL, OPEN_EXISTING, 0, NULL);
			if (h == INVALID_HANDLE_VALUE) { if (pos < 0) pos = 0; continue; }
			LARGE_INTEGER size;
			GetFileSizeEx(h, &size);
			if (pos < 0 || size.QuadPart < pos) pos = pos < 0 ? size.QuadPart : 0;
			if (size.QuadPart > pos) {
				LARGE_INTEGER off;
				off.QuadPart = pos;
				SetFilePointerEx(h, off, NULL, FILE_BEGIN);
				std::string data((size_t)std::min<long long>(size.QuadPart - pos, 4 << 20), '\0');
				DWORD n = 0;
				ReadFile(h, &data[0], (DWORD)data.size(), &n, NULL);
				data.resize(n);
				pos += n;
				partial += data;
				size_t nl;
				while ((nl = partial.find('\n')) != std::string::npos) {
					formatlog_line(partial.substr(0, nl));
					partial.erase(0, nl + 1);
				}
			}
			CloseHandle(h);
		}
	}

	static int field(const std::string &line, const char *key)
	{
		std::string k = std::string(":") + key + "=";
		size_t p = line.find(k);
		return p == std::string::npos ? 0 : atoi(line.c_str() + p + k.size());
	}

	void formatlog_line(const std::string &line)
	{
		size_t p = line.find("formatlog:");
		if (p == std::string::npos) return;
		std::string rest = line.substr(p + 10);
		std::string kind = rest.substr(0, rest.find(':'));
		std::string args = rest.substr(kind.size());   // ":k=v:k=v..."
		if (kind == "rolelogin") g_auth.role_login(field(args, "userid"), field(args, "roleid"), field(args, "lineid"));
		else if (kind == "rolelogout") g_auth.role_logout(field(args, "userid"), field(args, "roleid"));
		else if (kind == "logout") g_auth.account_logout(field(args, "userid"));
	}

	// ---------------------------------------------------------------- setup

	bool setup()
	{
		services.reserve(512);   // maps are added at runtime: keep pointers/iterators stable
		bin = base + "\\bin";
		templates = base + "\\templates";
		run = base + "\\run";
		gamed = g_props.get("gamed-dir");
		if (gamed.empty()) gamed = "gamed";
		if (!(gamed.size() > 1 && (gamed[1] == ':' || gamed[0] == '\\' || gamed[0] == '/'))) gamed = base + "\\" + gamed;

		if (!dir_exists(bin) || !dir_exists(templates)) {
			ERR("pwserver.exe 旁边找不到 bin\\ 和 templates\\ 文件夹");
			ERR("请使用 build 生成的文件夹（build-win32\\dist）");
			return false;
		}

		job = CreateJobObjectW(NULL, NULL);
		JOBOBJECT_EXTENDED_LIMIT_INFORMATION li = {};
		li.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
		SetInformationJobObject(job, JobObjectExtendedLimitInformation, &li, sizeof(li));

		auto add = [&](const std::string &name, std::vector<std::string> args, int port, int color) -> Service * {
			std::unique_ptr<Service> s(new Service);
			s->name = name;
			s->exe = name + ".exe";
			s->args = args;
			s->workdir = run + "\\" + name;
			s->ready_port = port;
			s->color = color;
			services.push_back(std::move(s));
			return services.back().get();
		};

		// lay out the working directories (templates are copied only once,
		// so databases and edited files survive; gamesys.conf is regenerated
		// from templates + server.properties on every start)
		if (!ensure_homeconfig(templates + "\\gdeliveryd", run + "\\gdeliveryd")) return false;
		for (const char *d : { "logservice", "uniquenamed", "gamedbd", "gdeliveryd", "gfactiond", "glinkd" }) {
			std::string dst = run + "\\" + d;
			bool fresh = !dir_exists(dst);
			copy_tree(templates + "\\" + d, dst, false,
			          std::string(d) == "gdeliveryd" ? std::set<std::string>{ "homeconfig.zip", "homeconfig" } : std::set<std::string>{});
			if (fresh) INFO("已创建 run\\%s", d);
		}

		int zone = g_props.geti("zone-id"), aid = g_props.geti("aid");
		int link_port = g_props.geti("link-port"), auth_port = g_props.geti("auth-port");

		// ---- logservice
		{
			Service *s = add("logservice", { "logservice.conf" }, 11101, C_GRAY);
			patch(s, "logservice.conf", [&](std::string &c) { (void)c; });
			make_dirs(s->workdir + "\\logs");   // fd_log & co point into ./logs/
		}
		// ---- uniquenamed
		{
			Service *s = add("uniquenamed", { "gamesys.conf" }, 29401, C_CYAN);
			s->quit_file = s->workdir + "\\.quit";
			s->quit_timeout = 30;
			patch(s, "gamesys.conf", [&](std::string &c) {
				std::string t = conf_get(c, "storagewdb", "tables");
				for (const char *need : { "logicuid", "unamefamily" })
					if (("," + t + ",").find(std::string(",") + need + ",") == std::string::npos) t += std::string(",") + need;
				conf_set(c, "storagewdb", "tables", t);
				db_paths(c, "uniquenamed");
			});
		}
		// ---- gamedbd
		{
			Service *s = add("gamedbd", { "gamesys.conf" }, 29400, C_GREEN);
			s->quit_file = s->workdir + "\\.quit";
			s->quit_timeout = 30;
			patch(s, "gamesys.conf", [&](std::string &c) {
				conf_set(c, "GameDBServer", "zoneid", std::to_string(zone));
				conf_set(c, "GameDBServer", "aid", std::to_string(aid));
				conf_set(c, "GameDBServer", "accepted_zone_list", std::to_string(zone));
				db_paths(c, "gamedbd");
			});
		}
		// ---- gdeliveryd
		{
			Service *s = add("gdeliveryd", { "gamesys.conf" }, 29100, C_YELLOW);
			patch(s, "gamesys.conf", [&](std::string &c) {
				conf_set(c, "GDeliveryServer", "zoneid", std::to_string(zone));
				conf_set(c, "GDeliveryServer", "aid", std::to_string(aid));
				if (!is_number(conf_get(c, "GDeliveryServer", "district_id")))   // "districtzone" placeholder
					conf_set(c, "GDeliveryServer", "district_id", std::to_string(aid));
				conf_set(c, "GAuthClient", "address", "127.0.0.1");
				conf_set(c, "GAuthClient", "port", std::to_string(auth_port));
				if (conf_get(c, "SNSClient", "address") == "SNSCLIENTADDRESS") {
					conf_set(c, "SNSClient", "address", "127.0.0.1");
					conf_set(c, "SNSClient", "port", "29900");
				}
			});
		}
		// ---- gfactiond
		{
			Service *s = add("gfactiond", { "gamesys.conf" }, 29500, C_CYAN);
			patch(s, "gamesys.conf", [&](std::string &c) { (void)c; });
		}
		// ---- glinkd
		{
			Service *s = add("glinkd", { "gamesys.conf", "1" }, link_port, C_GREEN);
			patch(s, "gamesys.conf", [&](std::string &c) {
				conf_set(c, "GLinkServer1", "port", std::to_string(link_port));
				conf_set(c, "GLinkServer1", "address", g_props.get("link-bind-address"));
				conf_set(c, "GLinkServer1", "max_users", g_props.get("max-players"));
				conf_set(c, "GLinkServer1", "max_conn_per_ip", std::to_string(std::max(0, g_props.geti("max-conn-per-ip"))));
			});
		}
		// ---- gs
		std::string start_gs = lower(g_props.get("start-gs"));
		bool have_world = file_exists(gamed + "\\config\\elements.data") || file_exists(gamed + "\\config\\npcgen.data");
		if (start_gs == "true" || (start_gs != "false" && have_world)) {
			if (!dir_exists(gamed)) make_dirs(gamed);
			copy_tree(templates + "\\gamed", gamed, false);   // gs.conf & co only when missing
			patch_gamed(zone);
			read_file(gamed + "\\gs.conf", gsconf);
			gs_enabled = true;
			for (const std::string &inst : split(g_props.get("gs-instances"), ',')) {
				std::string i = trim(inst);
				if (i.empty()) continue;
				if (!gsconf.empty() && !instance_exists(i)) {
					WARN("实例 %s 不存在于 gs.conf - 已忽略", i.c_str());
					continue;
				}
				add_gs(i);
			}
			if (!have_world) WARN("start-gs=true 但 %s\\config\\ 中没有世界数据；gs 启动将失败", gamed.c_str());
		} else if (start_gs != "false") {
			WARN("在 %s\\config\\ 中未找到世界数据 - gs（地图服务器）不会启动", gamed.c_str());
			WARN("请将服务器的 gamed 文件夹（config\\、world\\、地图、gs.conf...）放到 %s", gamed.c_str());
		}
		return true;
	}

	// gs.conf / gsalias.conf from a Linux server point at /PWServer/gamed/config
	// and carry the DS_ZONE_LIST placeholder: fix them in place (the original
	// is kept once as *.linux)
	void patch_gamed(int zone)
	{
		std::string root = gamed + "\\config";
		for (char &c : root) if (c == '\\') c = '/';
		auto fix = [&](const std::string &file, std::function<void(std::string &)> edit) {
			std::string path = gamed + "\\" + file, c;
			if (!read_file(path, c)) return;
			std::string before = c;
			edit(c);
			if (c == before) return;
			if (!file_exists(path + ".linux")) write_file(path + ".linux", before);
			write_file(path, c);
			INFO("已将 gamed\\%s 调整为 Windows 格式", file.c_str());
		};
		fix("gs.conf", [&](std::string &c) {
			conf_set(c, "Template", "Root", root);
			std::string z = conf_get(c, "General", "accepted_zone_list");
			if (z.empty() || z == "DS_ZONE_LIST") conf_set(c, "General", "accepted_zone_list", std::to_string(zone));
		});
		fix("gsalias.conf", [&](std::string &c) {
			if (!conf_get(c, "Template", "Root").empty()) conf_set(c, "Template", "Root", root + "/");
		});
	}

	// Absolute Linux storage paths (/PWStorage/gamedbd ...) -> relative to the
	// working dir, keeping their layout: datadir/logdir are resolved by the
	// storage code against homedir when relative (share/storage/storagewdb.h).
	// /tmp lock files -> inside the working dir; quicker checkpoints so a
	// graceful stop does not take a minute
	void db_paths(std::string &c, const std::string &name)
	{
		(void)name;
		std::string first_home_abs;
		for (const char *sec : { "storage", "storagewdb" }) {
			std::string home = conf_get(c, sec, "homedir");
			if (home.empty()) continue;
			if (home[0] == '/') {
				while (home.size() > 1 && home.back() == '/') home.pop_back();
				bool shared = first_home_abs.empty() || first_home_abs == home;
				if (first_home_abs.empty()) first_home_abs = home;
				conf_set(c, sec, "homedir", shared ? "./dbhome" : "./dbhome" + std::string(sec + 7));
				std::string parent = home.substr(0, home.rfind('/'));
				for (const char *k : { "datadir", "logdir" }) {
					std::string v = conf_get(c, sec, k);
					if (v.empty() || v[0] != '/') continue;
					if (v.compare(0, home.size() + 1, home + "/") == 0) v = v.substr(home.size() + 1);
					else if (!parent.empty() && v.compare(0, parent.size() + 1, parent + "/") == 0) v = "../" + v.substr(parent.size() + 1);
					else v = v.substr(v.rfind('/') + 1);
					conf_set(c, sec, k, v);
				}
			}
			std::string b = conf_get(c, sec, "backupdir");
			if (!b.empty() && b[0] == '/') conf_set(c, sec, "backupdir", "./backup");
			conf_set(c, sec, "backup_lockfile", "./.backup");
			conf_set(c, sec, "quit_lockfile", "./.quit");
			conf_set(c, sec, "checkpoint_interval", "10");
		}
	}

	// template conf + edits -> working dir (regenerated each start); generic
	// Linux->Windows fixes first, then the service's own edits
	void patch(Service *s, const std::string &file, std::function<void(std::string &)> edit)
	{
		std::string c;
		if (!read_file(templates + "\\" + s->name + "\\" + file, c)) {
			ERR("找不到模板 %s\\%s", s->name.c_str(), file.c_str());
			return;
		}
		conf_fix_client_addresses(c);
		for (const std::string &sec : conf_sections(c))
			if (conf_get(c, sec, "accepted_zone_list") == "DS_ZONE_LIST")
				conf_set(c, sec, "accepted_zone_list", std::to_string(g_props.geti("zone-id")));
		edit(c);
		write_file(s->workdir + "\\" + file, c);
	}

	// ---------------------------------------------------------------- processes

	static std::string quote(const std::string &a)
	{
		if (!a.empty() && a.find_first_of(" \t\"") == std::string::npos) return a;
		std::string r = "\"";
		for (char c : a) { if (c == '"') r += '\\'; r += c; }
		return r + "\"";
	}

	// lines the gs prints by the thousand while loading; kept in latest.log only
	static bool noisy(const std::string &line)
	{
		static const char *const pat[] = {
			"substance name ", "Loading Good ID:", " register a operater",
			"OnAbortSession",
			"GameDBServer::OnAddSession", "GameDBServer::OnDelSession",   // pwserver's own queries (list, account delete)
			"\xce\xaa\xca\xb1\xd0\xa7\xce\xef\xc6\xb7",   // GBK "timed item" list
			"\xc1\xac\xbd\xd3\xd4\xb6\xb3\xcc\xd3\xce\xcf\xb7",   // GBK "connect remote game server" list
		};
		for (const char *p : pat) if (line.find(p) != std::string::npos) return true;
		return false;
	}

	void service_line(Service *s, const std::string &raw)
	{
		std::string line = to_utf8_display(raw);
		while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
		if (line.empty()) return;
		std::string l = lower(line);
		int col = s->color;
		if (l.compare(0, 3, "err") == 0 || l.find("error") != std::string::npos || l.find("fail") != std::string::npos) col = C_RED;
		else if (l.compare(0, 4, "warn") == 0) col = C_YELLOW;
		std::string folder = log_folder(s);
		// a gs map's routine output stays in logs\mapas\<inst>; only its
		// errors/warnings (and everything in debug mode) reach latest.log
		bool to_main = folder.empty() ? (g_log.debug || !noisy(raw)) : (col != s->color || g_log.debug);
		g_log.service_line(s->name, folder, line, col, to_main);
		if (s->name == "gdeliveryd") {
			if (line.find("MAIN_WORLD_DISCONNECTED") != std::string::npos || line.find("主世界已断开") != std::string::npos) {
				if (main_world_ready.exchange(false) && !stopping && !quit)
					WARN("主世界已断开；登录关闭直到其恢复");
			} else if (!stopping && !quit && (line.find("MAIN_WORLD_READY") != std::string::npos || line.find("主世界已就绪") != std::string::npos)) {
				if (!main_world_ready.exchange(true)) {
					if (line.find("login_allowed=0") != std::string::npos)
						WARN("主世界已就绪；GM 维护仍保持登录关闭");
					else
						INFO("主世界已就绪 - 玩家可通过端口 %d 登录", g_props.geti("link-port"));
				}
			}
		}
	}

	void reader_loop(Service *s, HANDLE rd)
	{
		const std::string folder = log_folder(s);
		const bool is_gs = !folder.empty();
		size_t load_lines = 0;          // gs: lines printed while the map loads
		bool loaded = !is_gs;
		std::string buf;
		char tmp[4096];
		DWORD n;
		while (ReadFile(rd, tmp, sizeof(tmp), &n, NULL) && n > 0) {
			buf.append(tmp, n);
			size_t nl;
			while ((nl = buf.find('\n')) != std::string::npos) {
				std::string line = buf.substr(0, nl);
				buf.erase(0, nl + 1);
				service_line(s, line);
				if (!loaded) {
					++load_lines;
					// the gs has loaded the map once it reaches gdeliveryd
					if (line.find("announceproviderid") != std::string::npos || line.find("Add dispatcher") != std::string::npos) {
						loaded = true;
						logf(s->name.c_str(), s->color, "地图已加载（%zu 行日志见 logs\\%s）", load_lines, folder.c_str());
					}
				}
			}
		}
		if (!buf.empty()) service_line(s, buf);
		if (s->name == "gdeliveryd") main_world_ready = false;
		CloseHandle(rd);
	}

	// fallback-pos "X Y [altura]" (in-game map coordinates) -> PW_FALLBACK_POS
	// "x y z" in world units for gdeliveryd and the gs (0 height = ground)
	static void set_fallback_env()
	{
		double X, Y, H = 0;
		std::string v = g_props.get("fallback-pos");
		for (char &ch : v) if (ch == ',' || ch == ';') ch = ' ';
		int n = sscanf(v.c_str(), "%lf %lf %lf", &X, &Y, &H);
		if (n < 2) { SetEnvironmentVariableW(L"PW_FALLBACK_POS", NULL); return; }
		char buf[96];
		snprintf(buf, sizeof(buf), "%.1f %.1f %.1f", (X - 400) * 10, n >= 3 ? H * 10 : 0.0, (Y - 550) * 10);   // the client shows height = y / 10
		SetEnvironmentVariableW(L"PW_FALLBACK_POS", widen(buf).c_str());
	}

	bool spawn(Service *s)
	{
		set_fallback_env();
		std::string exe = bin + "\\" + s->exe;
		if (!file_exists(exe)) { ERR("找不到 %s", exe.c_str()); return false; }
		std::string cmd = quote(exe);
		for (auto &a : s->args) cmd += " " + quote(a);

		SECURITY_ATTRIBUTES sa = { sizeof(sa), NULL, TRUE };
		HANDLE rd, wr;
		if (!CreatePipe(&rd, &wr, &sa, 0)) return false;
		SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
		HANDLE nul = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, OPEN_EXISTING, 0, NULL);

		STARTUPINFOW si = {};
		si.cb = sizeof(si);
		si.dwFlags = STARTF_USESTDHANDLES;
		si.hStdInput = nul;
		si.hStdOutput = wr;
		si.hStdError = wr;
		PROCESS_INFORMATION pi = {};
		std::wstring wcmd = widen(cmd);
		std::wstring wdir = widen(s->workdir);
		BOOL ok = CreateProcessW(NULL, &wcmd[0], NULL, NULL, TRUE, CREATE_SUSPENDED | CREATE_NO_WINDOW,
		                         NULL, wdir.c_str(), &si, &pi);
		CloseHandle(wr);
		CloseHandle(nul);
		if (!ok) {
			CloseHandle(rd);
			ERR("启动 %s 失败（错误 %lu）", s->name.c_str(), GetLastError());
			return false;
		}
		AssignProcessToJobObject(job, pi.hProcess);
		ResumeThread(pi.hThread);
		CloseHandle(pi.hThread);
		if (s->reader.joinable()) s->reader.join();
		s->proc = pi.hProcess;
		s->pid = pi.dwProcessId;
		s->reader = std::thread(&Manager::reader_loop, this, s, rd);
		return true;
	}

	bool alive(Service *s)
	{
		return s->proc && WaitForSingleObject(s->proc, 0) == WAIT_TIMEOUT;
	}

	bool start_one(Service *s)
	{
		struct Flag { std::atomic<bool> &f; Flag(std::atomic<bool> &x) : f(x) { f = true; } ~Flag() { f = false; } } flag(s->starting);
		{
			std::lock_guard<std::recursive_mutex> l(m);
			if (quit) return false;
			if (alive(s)) return true;
			if (s->name == "gdeliveryd") main_world_ready = false;
			if (!s->quit_file.empty()) DeleteFileW(widen(s->quit_file).c_str());
			if (s->ready_port && port_open(s->ready_port)) {
				ERR("端口 %d 已被占用 - 是否有其他服务器在运行？（%s 未启动）", s->ready_port, s->name.c_str());
				return false;
			}
			INFO("正在启动 %s...", s->name.c_str());
			if (!spawn(s)) return false;
			s->wanted = true;
		}
		if (!s->ready_port) {
			Sleep(1500);
			if (!alive(s)) { ERR("%s 启动后立即退出", s->name.c_str()); return false; }
			return true;
		}
		for (int i = 0; i < s->ready_timeout * 10; ++i) {
			if (port_open(s->ready_port)) {
				INFO("%s 已就绪（端口 %d）", s->name.c_str(), s->ready_port);
				return true;
			}
			if (!alive(s)) {
				DWORD code = 0;
				GetExitCodeProcess(s->proc, &code);
					ERR("%s 启动时退出（代码 %lu）- 请查看上方日志", s->name.c_str(), code);
				s->wanted = false;
				return false;
			}
			if (quit) return false;
			Sleep(100);
		}
		ERR("%s 在 %d 秒内未打开端口 %d", s->name.c_str(), s->ready_port, s->ready_timeout);
		return false;
	}

	void stop_one(Service *s)
	{
		std::lock_guard<std::recursive_mutex> l(m);
		s->wanted = false;
		if (!alive(s)) { cleanup(s); return; }
		INFO("正在停止 %s...", s->name.c_str());
		bool done = false;
		if (!s->quit_file.empty()) {
			// the storage thread quits right after its next checkpoint
			HANDLE h = CreateFileW(widen(s->quit_file).c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
			if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
			done = WaitForSingleObject(s->proc, s->quit_timeout * 1000) == WAIT_OBJECT_0;
			if (!done) WARN("%s 未及时保存，强制结束", s->name.c_str());
		}
		if (!done) {
			TerminateProcess(s->proc, 0);
			WaitForSingleObject(s->proc, 5000);
		}
		cleanup(s);
	}

	void cleanup(Service *s)
	{
		if (s->proc) { CloseHandle(s->proc); s->proc = NULL; }
		s->pid = 0;
		if (s->reader.joinable()) s->reader.join();
		if (s->name == "gdeliveryd") main_world_ready = false;
		if (!s->quit_file.empty()) DeleteFileW(widen(s->quit_file).c_str());
	}

	bool start_all()
	{
		stopping = false;
		for (auto &s : services) {
			if (quit) return false;
			if (!start_one(s.get())) {
				if (s->optional) continue;
				ERR("初始化在 %s 处中断", s->name.c_str());
				return false;
			}
		}
		// the gs opens no port: wait for its main world to register in gdeliveryd,
		// which keeps logins closed until then
		const int wait_s = 600;
		Service *gs = find("gs");
		Service *delivery = find("gdeliveryd");
		if (gs && !main_world_ready) {
			INFO("等待主世界加载（登录将保持关闭直到加载完成）...");
			for (int i = 0; i < wait_s * 10 && !main_world_ready; ++i) {
				if (quit || stopping) return false;
				if (!alive(gs)) { ERR("gs 在主世界加载完成前退出 - 请查看上方日志"); return false; }
				if (!delivery || !alive(delivery)) { main_world_ready = false; ERR("gdeliveryd 在主世界加载完成前退出"); return false; }
				Sleep(100);
			}
			if (!main_world_ready) {
				WARN("主世界在 %d 秒内未就绪；登录继续关闭直到它连接", wait_s);
				return true;
			}
		}
		INFO("服务进程已启动；登录状态以主世界就绪日志为准");
		return true;
	}

	void stop_all()
	{
		stopping = true;
		for (auto it = services.rbegin(); it != services.rend(); ++it) stop_one(it->get());
		main_world_ready = false;
	}

	void watch()
	{
		while (!quit) {
			Sleep(1000);
			if (stopping) continue;
			std::lock_guard<std::recursive_mutex> l(m);
			for (auto &sp : services) {
				Service *s = sp.get();
				if (!s->wanted || s->starting || alive(s) || !s->proc) continue;
				DWORD code = 0;
				GetExitCodeProcess(s->proc, &code);
				cleanup(s);
				ERR("%s 意外停止（代码 0x%lx）", s->name.c_str(), code);
				time_t now = time(NULL);
				s->crashes.push_back(now);
				while (!s->crashes.empty() && now - s->crashes.front() > 300) s->crashes.erase(s->crashes.begin());
				if (!g_props.getb("auto-restart")) { s->wanted = false; continue; }
				if (s->crashes.size() > 3) {
					ERR("%s 在 5 分钟内崩溃了 %d 次 - 已禁用自动重启（使用: restart %s）",
					    s->name.c_str(), (int)s->crashes.size(), s->name.c_str());
					s->wanted = false;
					continue;
				}
				WARN("正在重启 %s...", s->name.c_str());
				start_one(s);
			}
		}
	}

	void status()
	{
		std::lock_guard<std::recursive_mutex> l(m);
		for (auto &s : services) {
			bool a = alive(s.get());
			logf("status", a ? C_GREEN : C_RED, "%-12s %-8s pid %-6lu %s", s->name.c_str(), a ? "运行中" : "已停止",
			     a ? s->pid : 0, s->ready_port ? ("端口 " + std::to_string(s->ready_port)).c_str() : "");
		}
		logf("status", g_auth.delivery_connected() ? C_GREEN : C_RED, "%-12s %-8s", "auth", g_auth.delivery_connected() ? "已连接" : "等待中");
		Service *delivery = find("gdeliveryd");
		if (!delivery || !alive(delivery)) main_world_ready = false;
		logf("status", main_world_ready ? C_GREEN : C_YELLOW, "%-12s %s", "main-world", main_world_ready ? "已就绪（登录仍受 GM 维护控制）" : "未就绪（登录关闭）");
	}
};

inline Manager g_mgr;

// one shutdown, whoever asks first (Ctrl+C thread or main); others wait for it
inline std::once_flag g_shutdown_once;
void backup_wait_idle();   // backup.cpp

inline void shutdown_all()
{
	std::call_once(g_shutdown_once, [] {
		g_mgr.quit = true;
		backup_wait_idle();
		WARN("正在关闭（等待数据库保存）...");
		g_mgr.stop_all();
		g_auth.stop();
		g_accounts.close();
		INFO("服务器已关闭");
	});
}
