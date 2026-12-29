/*
 * FILE: AutoRoad.h
 *
 * DESCRIPTION: Class for generating road
 *
 * CREATED BY: Jiang Dalong, 2005/05/06
 *
 * HISTORY: 
 *
 * Copyright (c) 2001-2008 Archosaur Studio, All Rights Reserved.
 */

#ifndef _AUTOROAD_H_
#define _AUTOROAD_H_

#include "AutoPartTerrainBaseSvr.h"
#include "AutoSceneFuncSvr.h"
#include <vector.h>

class CAutoHome;
class CPerlinNoise2D;
class CRandomNumber;

class CAutoRoad : public CAutoPartTerrainBase  
{
public:
	CAutoRoad(CAutoHome* pAutoHome);
	virtual ~CAutoRoad();

public:
	void Release();
	// Points valid to generate road
	bool IsPointsValid();
	// Create road
	bool CreateRoad(float fRoadWidth, float fMaxHeight, float fMainSmooth, float fPartSmooth, DWORD dwSeed, bool bFlat, int nOperator);
	// Set points
	bool SetPoints(int nNumPoints, const POINT_FLOAT* pPoints);

	// Get points
	inline POINT_FLOAT* GetPoints() { return m_pPoints; };
	inline int GetNumPoints() { return m_nNumPoints; }

protected:
	abase::vector<POINT_FLOAT>	m_aResults;
	BYTE*				m_pPathDataDown;
	BYTE*				m_pPathDataUp;
	POINT_FLOAT*		m_pPoints;
	int					m_nNumPoints;
	float*				m_pDistance;
	POINT_FLOAT*		m_pCrossPointPos;
	float*				m_pFlatHeight;
	float*				m_pRoadHeight;

protected:
	bool SmoothPath();
	bool NoisePath(CRandomNumber* pRand);
	void ReleasePathData();
	bool SmoothCorner(int nIndex, int nDivision);
	bool ExpandPath(float fPathWidth, CPerlinNoise2D& noise);
	bool ExpandLine(BYTE* pDataDown, BYTE* pDataUp, float* pDistance, POINT_FLOAT* pCrossPoint, 
		POINT_FLOAT pt1, POINT_FLOAT pt2, float fWidth, CPerlinNoise2D* pNoise);
	// Down road height
	bool DownRoadHeight(float fWidth, float fMaxHeight, float fMainSmooth, float fPartSmooth);
	bool ApplyHeightToTerrain(CPerlinNoise2D* pNoise, bool bFlat);
	// Flat road
	bool FlatRoad(float fFlatWidth);
	// Flat a part line of road
	bool FlatLine(POINT_FLOAT& pt1, POINT_FLOAT& pt2, float* pTerrainHeight, float fFlatWidth, float* pFlatWeights);
};

#endif // #ifndef _AUTOROAD_H_
