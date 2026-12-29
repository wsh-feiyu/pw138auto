#ifndef __GNET_ACCESSDB_H
#define __GNET_ACCESSDB_H

#include "rpcdefs.h"
#include "callid.hxx"
#include "state.hxx"

#include "log.h"
#include "dbbuffer.h"

#include "user"
#include "roleid"
#include "groleforbid"
#include "grolebase"
#include "grolestatus"
#include "groleinventory"
#include "grolestorehouse"
#include "groledetail"
#include "groledetail2"
#include "gfactioninfo"
#include "guserfaction"

#include "gamedbmanager.h"
#include "timer.h"
#include "xmlcoder.h"
#include "xmldecoder.h"
#include "gglobalcontroldata"

namespace GNET
{
void PrintLogicuid( );
void PrintUnamerole( int zoneid );
void PrintUnamefaction( int zoneid );
void GenNameIdx( );
void ExportUnique( int zoneid );

bool QueryRole( int roleid );
bool ExportRole( int roleid );
bool ImportRole( const char *rolefile );

void ListRole( );
void ListRoleBrief( );
void ListUserBrief( );
void ListFaction( );
void ListFactionUser( );
void ListCity( );
void ListRoleInventory( );

void UpdateRoles( );
void ConvertDB( );
void RepairDB( );

void MergeDB( const char * srcpath, const char * srcdbname, const char * destdbname );
void MergeDBAll( const char * srcpath );

void GetTimeoutRole( IntVector& rolelist );

bool GetUserIdByRoleId(const int *roleidlist, int roleidcount, int *useridlist);

void CheckDuplicateItem(int restrict_days);
void CheckRoleDuplicate(int roleid);
void WalkAllTable();
void RewriteRoleTable();
void BackupOldRoles();

void MergeDBAll2( const char * srcpath );

void ExportRoleList(const char *roleidfile, const char *rolelistfile);
void ImportRoleList(const char *rolelistfiles[], int filecount);

void SearchLostQuest();
bool ExportHome(int roleid);
bool ExportAllHome();
bool ForceDelUser(int userid);
bool ForceDelRole(int roleid);
std::string Getname(const Octets& x);
std::string toString(const Octets& x);
void RepairFactionName();
void ExportRoleNamebyID(int roleid);
void SearchMissNameRecord();
void GetBaseVersion(const char *roleidfile);
void TestFoundKey(int roleid);
void RepairBaseVersion(const char *roleidfile);
void TransferHomeStorehouse();
void QueryGlobalControl();

void DelFatalRole();
}

#endif

