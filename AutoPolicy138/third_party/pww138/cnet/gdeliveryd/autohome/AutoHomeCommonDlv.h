/*
 * FILE: AutoHomeCommon.h
 *
 * DESCRIPTION: Class for common defination
 *
 * CREATED BY: Jiang Dalong, 2007/01/04
 *
 * HISTORY: 
 *
 * Copyright (c) 2001-2008 Archosaur Studio, All Rights Reserved.
 */

#ifndef _AUTOHOMECOMMON_H_
#define _AUTOHOMECOMMON_H_

typedef unsigned long DWORD;
typedef unsigned char BYTE;

#ifndef MAX_PATH
#define MAX_PATH		260
#endif

#ifndef NULL
#define NULL			0
#endif

// Net home data type
enum NETHOMEDATATYPE
{
	NHDT_ACTION			= 0,
	NHDT_ROW_EDGE		= 1,
	NHDT_COL_EDGE		= 2,
	NHDT_CORNER			= 3,
};

enum ACTIONOPERATOR
{
	AO_EDITOR	= 0,	// Created by editor
	AO_PLAYER	= 1,	// Created by player
};

enum TEXTURETYPE
{
	TT_MAIN				= 0,		// Main terrain
	TT_MAIN_PATCH,
	TT_BRIDGE,						// Hill top
	TT_BRIDGE_PATCH,
	TT_PART,						// Special texture
	TT_PART_PATCH,
	TT_ROADBED,						// Road
	TT_ROAD,
	TT_RIVERBED,					// River
	TT_RIVERSAND,
	TT_COUNT,
};

inline int GetHomeWorldID(int tid)
{ 
	return (0xff & (tid >> 24)) + 300;
}

inline int GetTerrainType(int tid)
{ 
	return 0xff & (tid >> 16);
}

inline int GetTerrainSeq(int tid)
{ 
	return 0xffff & tid;
}

inline int MakeTerrainID(int hwid, int ttype, int seq)
{ 
	return (((hwid - 300) & 0xff) << 24) | ((ttype & 0xff) << 16) | (seq & 0xffff);
}

struct HOUSELIMITEINFO
{
	int			nHouseID;
	int			nNumRoofLimite;
	int			nNumWallLimite;
};

#endif
