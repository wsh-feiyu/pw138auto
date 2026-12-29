// 对玩家执行的控制台命令：give、gold、unstuck
#pragma once
#include <string>

void give_item(const std::string &role_arg, const std::string &item_arg, const std::string &qty_arg);
void give_gold(const std::string &who, const std::string &amount_arg);
void unstuck_command(const std::string &arg);
