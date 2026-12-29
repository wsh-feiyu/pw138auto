// 全服倍率事件（exp、drop）及其使用的时间辅助函数
#pragma once
#include "common.h"

// 全服倍率事件（exp、drop）：一个倍率，可选地设定截止时间，
// 存储在 server.properties 中并推送到 gdeliveryd，由其通知每个 gs。
struct RateEvent
{
	const char *cmd;            // 控制台命令
	const char *what;           // 显示给管理员
	const char *prop_rate, *prop_until;
	uint8_t attr;               // Privilege::PRV_*
	bool switch_only;           // the server only knows on (2x) / off for it
	std::mutex m;
	int gen = 0;                // gdeliveryd connection the rate was applied to
	int applied = 10;           // factor x10 in effect there (10 = normal)
};

extern RateEvent g_exp_event, g_drop_event;
std::string format_when(time_t when);
void events_loop();
void event_command(RateEvent &e, const std::vector<std::string> &a);
