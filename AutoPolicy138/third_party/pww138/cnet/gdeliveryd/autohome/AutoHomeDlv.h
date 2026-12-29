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

#include "AutoHomeCommonDlv.h"

class CAutoScene;
class CAutoHomeAction;

class CAutoHome  
{
public:
	CAutoHome(CAutoScene* pAutoScene);
	virtual ~CAutoHome();
	void Release();

	// Initialize
	bool Init(int nRowIndex, int nColIndex);
	// Local pos to world pos
	bool LocalToWorld(float fLocalX, float fLocalZ, float* pWorldX, float* pWorldZ);
	// World pos to local pos
	bool WorldToLocal(float fWorldX, float fWorldZ, float* pLocalX, float* pLocalZ);
	// Load home action from memory
	bool LoadActionFromMemory(const char* pMemAction, DWORD dwSize);

	// Get home keeper's position
	bool GetHomeKeeperPos(float* posx, float* posy, float* posz, float* dirx, float* diry, float* dirz);

protected:
	int						m_nRowIndex;			// Row index in the scene
	int						m_nColIndex;			// Column index in the scene

	CAutoScene*				m_pAutoScene;
	CAutoHomeAction*		m_pAutoHomeAction;

protected:
};

#endif // #ifndef _AUTOHOME_H_

