/*
 * FILE: AutoScene.h
 *
 * DESCRIPTION: Class for a scene
 *
 * CREATED BY: Jiang Dalong, 2006/06/12
 *
 * HISTORY: 
 *
 * Copyright (c) 2001-2008 Archosaur Studio, All Rights Reserved.
 */

#ifndef _AUTOSCENE_H_
#define _AUTOSCENE_H_

#include "AutoHomeCommonDlv.h"
#include <hashmap.h>

struct HOMEACTIONCHANGE
{
	int		nElementID;
	int		nCount;
};

class CAutoHomeAction;
class CAutoSceneConfig;

class CAutoScene  
{
public:
	CAutoScene();
	virtual ~CAutoScene();

	bool Init(const char* szConfigFile, const char* szLimitationFile);

	// Get the action changes between the old and new actions
	bool GetActionChanges(const char* pOldActionMem, int nOldSize, const char* pNewActionMem, int nNewSize, 
						 HOMEACTIONCHANGE** ppActionList, int* pNumAction);
	// Get Home keeper's position
	bool GetHomeKeeperPos(int nTid, const char* pActionMem, int nMemSize,
						float* posx, float* posy, float* posz, unsigned char* dirh, unsigned char* dirv);
	// Check home action data
	bool IsHomeActionDataValid(const char* pActionMem, int nSize);
	// Get action list in a home
	bool GetActionList(const char* pActionMem, int nSize, HOMEACTIONCHANGE** ppActionList, int* pNumAction);

	inline float	GetBlockSize() const		{ return m_fBlockSize; }
	inline float	GetWorldWid() const			{ return m_fWorldWid; }
	inline float	GetWorldLen() const			{ return m_fWorldLen; }
	inline int		GetBlockRowNum() const		{ return m_iNumBlockRow; }
	inline int		GetBlockColNum() const		{ return m_iNumBlockCol; }

protected:
	CAutoSceneConfig*		m_pAutoSceneConfig;		// Scene config

	float					m_fWorldWid;		//	world width (x axis) in logic unit (metres)
	float					m_fWorldLen;		//	World length (z axis) in logic unit (metres)
	float					m_fBlockSize;		//	Block size (on x and z axis) in logic unit (metres)
	int						m_iNumBlockRow;		//	Block row number in whole world
	int						m_iNumBlockCol;		//	Block column number of whole world
	
	
	HOMEACTIONCHANGE*		m_pActionChangeList;	// Action change list
	HOMEACTIONCHANGE*		m_pActionList;			// Action list

protected:
	void Release();
	// Calculate all action items to(from) storage
	bool FixStorageByAction(CAutoHomeAction* pAction, abase::hash_map<int, int>& mapItem, int nAdd);
	// Find and add item
	bool FindAndAddItem(abase::hash_map<int, int>& mapItem, int nElementID, int nAdd);
	// Remove item, if adding number is 0.
	void RemoveZeroAction(abase::hash_map<int, int>& mapItem);
	// Fill action change list
	bool FillActionChangeList(abase::hash_map<int, int>& mapItem);
	//	Compress horizontal direction to a byte
	BYTE CompressDirH(float x, float z) const;
	// Check house limitation
	bool IsHouseLimitationValid(CAutoHomeAction* pHomeAction);
	// Fill action list
	bool FillActionList(abase::hash_map<int, int>& mapItem);
};

#endif // #ifndef _AUTOSCENE_H_

