/*
 * FILE: AutoHome.h
 *
 * DESCRIPTION: Class for a home area, include terrain, grass, forest, water...
 *
 * CREATED BY: Jiang Dalong, 2006/06/09
 *
 * HISTORY: 
 *
 * Copyright (c) 2001-2008 Archosaur Studio, All Rights Reserved.
 */

#ifndef _AUTOHOME_H_
#define _AUTOHOME_H_

#include "AutoSceneFuncSvr.h"
#include <a3dvector.h>
#include "AutoHomeCommonSvr.h"
#include <hashmap.h>

class CAutoScene;
class CAutoTerrain;
class CAutoHillPoly;
class CAutoTerrainFlat;
class CAutoRoad;
class CAutoHomeAction;
class CAutoHomeBorder;
class CAutoHomeKeeper;

extern const int EDIT_BORDER;

class CAutoHome  
{
public:
	CAutoHome(CAutoScene* pAutoScene);
	virtual ~CAutoHome();

	bool Init(int nRowIndex, int nColIndex);
	bool Init(const char* szFile);
	bool Tick(DWORD dwTickTime);
	void Release();

	// Create a new home
	bool CreateNewHome();
	// Load home
	bool LoadHome(const char* szFile);
	// Get world position
	bool HeightMapToWorld(int x, int z, A3DVECTOR3& vPos);
	// Local pos to world pos
	bool LocalToWorld(const A3DVECTOR3& vPosIn, A3DVECTOR3& vPosOut);
	// World pos to local pos
	bool WorldToLocal(const A3DVECTOR3& vPosIn, A3DVECTOR3& vPosOut);
	// Local to height map
	bool LocalToHeightMap(const A3DVECTOR3& vPos, int* x, int* z);
	// World pos to local height map
	bool WorldToHeightMap(const A3DVECTOR3& vPos, int* x, int* z);
	// From world to home rect
	bool WorldToHomeRect(const POINT_FLOAT& ptWorld, POINT_FLOAT& ptHome);
	// From mask to local pos
	bool MaskToLocal(int x, int z, A3DVECTOR3& vPosOut);
	// From mask to world pos
	bool MaskToWorld(int x, int z, A3DVECTOR3& vPosOut);
	// From local to mask
	bool LocalToMask(const A3DVECTOR3& vPos, int* x, int* z);

	// Smooth border and apply result
	bool SmoothAndApplyBorder();
	// Update data by action
	bool UpdateHomeByAction();
	// Load home action from memory
	bool LoadActionFromMemory(const char* pMemAction, DWORD dwSize);
	// Get height map
	float* GetHeightMapData();
	// Get height map size
	int GetHeightMapSize();
	// Get home keeper position
	bool GetHomeKeeperPos(float* x, float* z, float* dirx, float* diry, float* dirz);
	// Get height map width
	int GetHeightMapWidth();
	// Get height map length
	int GetHeightMapLength();

	// Ray trace
	bool RayTrace(const A3DVECTOR3& vStart, const A3DVECTOR3& vEnd, A3DVECTOR3& vTracePos, bool bCheckModel, int nExceptIndex = -1);

	inline CAutoScene*			GetAutoScene()			{ return m_pAutoScene; }
	inline CAutoTerrain*		GetAutoTerrain()		{ return m_pAutoTerrain; }
 	inline CAutoHillPoly*		GetAutoHillPoly()		{ return m_pAutoHillPoly; }
 	inline CAutoTerrainFlat*	GetAutoTerrainFlat()	{ return m_pAutoTerrainFlat; }
 	inline CAutoRoad*			GetAutoRoad()			{ return m_pAutoRoad; }
	inline CAutoHomeAction*		GetAutoHomeAction()		{ return m_pAutoHomeAction; }
	inline CAutoHomeBorder*		GetAutoHomeBorder()		{ return m_pAutoHomeBorder; }
	inline CAutoHomeKeeper*		GetAutoHomeKeeper()		{ return m_pAutoHomeKeeper; }
	inline int					GetRowIndex()			{ return m_nRowIndex; }
	inline int					GetColIndex()			{ return m_nColIndex; }

protected:
	CAutoScene*				m_pAutoScene;			// Scene
	CAutoTerrain*			m_pAutoTerrain;			// Terrain
 	CAutoHillPoly*			m_pAutoHillPoly;		// Polygon hill
 	CAutoTerrainFlat*		m_pAutoTerrainFlat;		// Flat terrain
 	CAutoRoad*				m_pAutoRoad;			// Road
 	CAutoHomeAction*		m_pAutoHomeAction;		// Terrain action
 	CAutoHomeBorder*		m_pAutoHomeBorder;		// Border
	CAutoHomeKeeper*		m_pAutoHomeKeeper;		// Home keeper
	
	int						m_nRowIndex;			// Row index in the scene
	int						m_nColIndex;			// Column index in the scene

protected:
	//	Create auto terrain
	bool CreateAutoTerrain();
	// Create name by row and col
	bool GetNameFromRowCol(int r, int c, char* strName);
	// Init data
	bool InitData();
	// Get the item changes between the old and new actions
};

#endif // #ifndef _AUTOHOME_H_

