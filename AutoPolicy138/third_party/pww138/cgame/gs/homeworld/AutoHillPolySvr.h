/*
 * FILE: AutoHillPoly.h
 *
 * DESCRIPTION: Class for generating polygon hill
 *
 * CREATED BY: Jiang Dalong, 2005/05/05
 *
 * HISTORY: 
 *
 * Copyright (c) 2001-2008 Archosaur Studio, All Rights Reserved.
 */

#ifndef _AUTOHILLPOLY_H_
#define _AUTOHILLPOLY_H_

#include "AutoPartTerrainBaseSvr.h"
#include "PolygonMountainSvr.h"

class CAutoHome;
class CRandomNumber;

class CAutoHillPoly : public CAutoPartTerrainBase
{
public:
	CAutoHillPoly(CAutoHome* pAutoHome);
	virtual ~CAutoHillPoly();

public:
	void Release();

	// Create polygon hill
	bool CreateHillPoly(float fMaxHeight, float fMainSmooth, float fPartSmooth, DWORD dwSeed, int nNumCurve, float* pCurvePoints, bool bHillUp, float fBorderErodibility);

	// Is polygon valid
	bool IsPolygonValid();
	// Set area points
	bool SetPoints(int nNumPoints, POINT_FLOAT* pPoints);
	// Get area points
	POINT_FLOAT* GetPoints() { return m_Area.GetFinalPoints(); }
	// Get points number
	int	GetNumPoints() { return m_Area.GetNumFinalPoints(); }
	// Get area points
	bool GetAreaPoints(int* pNumPoints, POINT_FLOAT** pPoints);
	// Store points
	bool StorePoints();
	// Restore points
	bool RestorePoints(); 

	inline CPolygonMountain* GetArea() { return &m_Area; }

protected:
	CPolygonMountain	m_Area;			// Polygon hill area;

	float*				m_pInArea;
	POINT_FLOAT			m_ptAreaLeftTop;
	int					m_nAreaWidth;
	int					m_nAreaHeight;
	float				m_fTransformBorder;
	float*				m_pDistance;
	float				m_fMaxDis;
	bool*				m_pInPolygon;
	int*				m_pMinDisType;
	float*				m_pNeedDraw;//山脊

protected:
	void ReleaseArea();
	bool CalArea();
	bool TransformArea(float fMainSmooth, float fPartSmooth, DWORD dwSeed, int nNumCurve, float* pCurvePoints, float fBorderErodibility, CRandomNumber* pRand);
	bool BlurArea(float* pData, int nWidth, int nHeight);
	// Apply height to terrain
	bool ApplyHeightToTerrain(float fMaxHeight, bool bHillUp);
	// Smooth hill to home border
	float SmoothHillToBorder(int x, int y, float fHeight);
};

#endif // #ifndef _AUTOHILLPOLY_H_
