// accounts 数据库以及 gamedbd / uniquenamed 数据库的备份
#pragma once
#include <string>

// 写入文件夹 backups\<auto_|manual_><date>，包含 accounts.db、gamedbd、
// uniquenamed 和 恢复说明.txt。服务器运行时也可安全使用。任何错误返回 false。
bool run_backup(bool automatic);

// backup-interval / backup-keep（server.properties）：gamedbd
// 运行期间的自动备份
void backup_loop();
