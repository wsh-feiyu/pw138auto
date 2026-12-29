#ifndef __UNIQUENAME_GNET_ACCESSDB_H
#define __UNIQUENAME_GNET_ACCESSDB_H

#include "timer.h"
#include "uniquenameserver.hpp"

namespace GNET
{

bool ShowInfo( );
bool SetFactionNextid( int nextid );
bool SetLogicuidNextid( int nextid );
bool QueryUser( int userid );
bool QueryRoleByName( const char * name );
bool QueryFactionByName( const char * name );

bool AddRole( const char * name, int zoneid, int userid, int roleid, int status = UNIQUENAME_USED, int time = Timer::GetTime() );
bool AddFaction( const char * name, int zoneid, int fid, int status = UNIQUENAME_USED, int time = Timer::GetTime() );

void ExportCsvLogicuid( );
void ExportCsvRoleId( );
void ExportCsvRoleName( );
void ExportCsvFaction( );

bool ImportCsvRole( const char * filename );
bool ImportCsvFaction( const char * filename );

void MergeDB( const char * srcpath, const char * srcdbname, const char * destdbname );
void MergeDBAll( const char * srcpath );

void Test();
}

#endif

