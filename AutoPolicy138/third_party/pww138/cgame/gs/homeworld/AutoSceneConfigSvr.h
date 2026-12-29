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

#include "AutoHomeCommonSvr.h"
#include <stdio.h>

class CAutoSceneConfig  
{
public:
	CAutoSceneConfig();
	virtual ~CAutoSceneConfig();

	bool Init(const char* szFile);
	void Release();
	// Load scene config
	bool LoadSceneConfigTxt(const char* szFile);
	// Load scene config
	bool LoadSceneConfig(const char* szFile);
	// Save scene config
	bool SaveSceneConfig(const char* szFile);

	inline int		GetNumBlockrow()			{ return m_nNumBlockRow; }
	inline int		GetNumBlockCol()			{ return m_nNumBlockCol; }
	inline float	GetWorldWid()				{ return m_fWorldWid; }
	inline float	GetWorldLen()				{ return m_fWorldLen; }
	inline float	GetBlockSize()				{ return m_fBlockSize; }
	inline int		GetWorldID()				{ return m_nWorldID; }

	inline int		GetTerrainUpDown()			{ return m_nTerrainUpDown; }
	inline int		GetBorderSmoothType()		{ return m_nBorderSmoothType; }
	inline float	GetBorderSmoothWidth()		{ return m_fBorderSmoothWidth; }
	inline float	GetBaseTerrainHeightMin()	{ return m_fBaseTerrainHeightMin; }
	inline float	GetBaseTerrainHeightMax()	{ return m_fBaseTerrainHeightMax; }
	inline float	GetHillPolyHeightMin()		{ return m_fHillPolyHeightMin; }
	inline float	GetHillPolyHeightMax()		{ return m_fHillPolyHeightMax; }
	inline float	GetRoadHeightMin()			{ return m_fRoadHeightMin; }
	inline float	GetRoadHeightMax()			{ return m_fRoadHeightMax; }
	inline float	GetWaterHeight()			{ return m_fWaterHeight; }
	inline float	GetMainSmoothMin()			{ return m_fMainSmoothMin; }
	inline float	GetMainSmoothMax()			{ return m_fMainSmoothMax; }
	inline float	GetPartSmoothMin()			{ return m_fPartSmoothMin; }
	inline float	GetPartSmoothMax()			{ return m_fPartSmoothMax; }
	inline int		GetNumPointMax()			{ return m_nNumPointMax; }
	inline int		GetNumCurvePoint()			{ return m_nNumCurvePoint; }
	inline float	GetCurvePointMin()			{ return m_fCurvePointMin; }
	inline float	GetCurvePointMax()			{ return m_fCurvePointMax; }
	inline float	GetBorderErodeMin()			{ return m_fBorderErodeMin; }
	inline float	GetBorderErodeMax()			{ return m_fBorderErodeMax; }
	inline float	GetRoadWidthMin()			{ return m_fRoadWidthMin; }
	inline float	GetRoadWidthMax()			{ return m_fRoadWidthMax; }
	inline int		GetNumMaxAction()			{ return m_nNumMaxAction; }
	
protected:
	// World information
	int								m_nNumBlockRow;
	int								m_nNumBlockCol;
	float							m_fWorldWid;
	float							m_fWorldLen;
	float							m_fBlockSize;
	int								m_nWorldID;

	// Action parameters
	int								m_nTerrainUpDown;
	int								m_nBorderSmoothType;
	float							m_fBorderSmoothWidth;
	float							m_fBaseTerrainHeightMin;
	float							m_fBaseTerrainHeightMax;
	float							m_fHillPolyHeightMin;
	float							m_fHillPolyHeightMax;
	float							m_fRoadHeightMin;
	float							m_fRoadHeightMax;
	float							m_fWaterHeight;
	float							m_fMainSmoothMin;
	float							m_fMainSmoothMax;
	float							m_fPartSmoothMin;
	float							m_fPartSmoothMax;
	int								m_nNumPointMax;
	int								m_nNumCurvePoint;
	float							m_fCurvePointMin;
	float							m_fCurvePointMax;
	float							m_fBorderErodeMin;
	float							m_fBorderErodeMax;
	float							m_fRoadWidthMin;
	float							m_fRoadWidthMax;
	
	int								m_nNumMaxAction;

protected:
	// Go to next line
	bool NextLine(FILE* pFile);
	// Load a token
	bool LoadToken(FILE* pFile, const char* szToken, float* pData, bool bNewLine);
	// Load a token
	bool LoadToken(FILE* pFile, const char* szToken, int* pData, bool bNewLine);
};

#endif // #ifndef _AUTOSCENECONFIG_H_

