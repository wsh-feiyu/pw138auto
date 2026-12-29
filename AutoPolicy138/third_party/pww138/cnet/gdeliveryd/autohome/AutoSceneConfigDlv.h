/*
 * FILE: AutoSceneConfig.h
 *
 * DESCRIPTION: Class for scene config
 *
 * CREATED BY: Jiang Dalong, 2006/06/09
 *
 * HISTORY: 
 *
 * Copyright (c) 2001-2008 Archosaur Studio, All Rights Reserved.
 */

#ifndef _AUTOSCENECONFIG_H_
#define _AUTOSCENECONFIG_H_

#include "AutoHomeCommonDlv.h"
#include <stdio.h>

class CAutoSceneConfig  
{
public:
	CAutoSceneConfig();
	virtual ~CAutoSceneConfig();

	bool Init(const char* szConfigFile, const char* szLimitationFile);
	void Release();

	// Load scene config
	bool LoadSceneConfigTxt(const char* szFile);
	// Load house limitation config
	bool LoadHouseLimitation(const char* szFile);
	// Is a texture default one?
	bool IsDefaultTexture(int nType, int nElementID);
	// Is a ID in house
	bool IsHouse(int nElementID, int* pRoof, int* pWall);
	// Is a ID in roof
	bool IsRoof(int nElementID);
	// Is a ID in wall
	bool IsWall(int nElementID);

	inline float	GetBlockSize()				{ return m_fBlockSize; }
	inline int		GetNumBlockRow()			{ return m_nRowBlockNum; }
	inline int		GetNumBlockCol()			{ return m_nColBlockNum; }
	inline int	GetTextureElementID(int nIndex)	{ return m_aTextureElementID[nIndex]; }
	inline int	GetNumHouseLimitation()			{ return m_nNumHouseLimitation; }
	inline HOUSELIMITEINFO* GetHouseLimitation()	{ return m_pHouseLimitation; }
	inline int	GetNumRoofItems()				{ return m_nNumRoofItems; }
	inline int*	GetRoofItemIDs()				{ return m_pRoofItemIDs; }
	inline int	GetNumWallItems()				{ return m_nNumWallItems; }
	inline int* GetWallItemIDs()				{ return m_pWallItemIDs; }
	
protected:
	float		m_fBlockSize;
	int			m_nRowBlockNum;
	int			m_nColBlockNum;
	int			m_aTextureElementID[TT_COUNT];

	int								m_nNumHouseLimitation;
	HOUSELIMITEINFO*				m_pHouseLimitation;
	int								m_nNumRoofItems;
	int*							m_pRoofItemIDs;
	int								m_nNumWallItems;
	int*							m_pWallItemIDs;

protected:
	// Go to next line
	bool NextLine(FILE* pFile);
	// Load a token
	bool LoadToken(FILE* pFile, const char* szToken, float* pData, bool bNewLine);
	// Load a token
	bool LoadToken(FILE* pFile, const char* szToken, int* pData, bool bNewLine);
	// Release house limitation
	void ReleaseLimitation();
};

#endif // #ifndef _AUTOSCENECONFIG_H_

