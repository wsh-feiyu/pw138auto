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

#include "AutoSceneFuncSvr.h"
#include "AutoHomeCommonSvr.h"
#include <a3dvector.h>
#include <vector.h>
#include <hashmap.h>

class CAutoHome;
class CHomeTerrain;
class CAutoSceneConfig;
class CAutoHomeBorderData;

class CAutoScene  
{
public:
	struct HOMENETDATA
	{
		int			nTerrainID;		//	Block ID
		int			nHomeID;		//	Owner ID
		int			nSize;
		const char* pData;
	};
	// Update home info
	struct UPDATEHOMEINFO
	{
		int			nTerrainID;
		bool		bLoaded;
		CAutoHome*	pAutoHome;
	};

	class callback
	{
	public:
		virtual ~callback(){}
		virtual int GetActionData(int nTid, HOMENETDATA& data) = 0;
		virtual int SetHeightMap(int nTid, const float* pHeightMap, int nWidth, int nLength) = 0;
	};
	
public:
	CAutoScene();
	virtual ~CAutoScene();

	bool InitConfig(const char* szConfigFile);
	bool InitScene(int nNumBlockRow, int nNumBlockCol, int nWorldID);
	void Release();
	// Update home data from server
	bool UpdateDataFromServer(int nCount, const HOMENETDATA* pHomeData, callback& cb) const;
	// Get home area by terrain ID
	bool GetHomeAreaByTerrainID(int nTid, float* minx, float* minz, float* maxx, float* maxz) const;
	// Get home keeper position
	bool GetHomeKeeperPos(int nTid, const HOMENETDATA& data, float* posx, float* posz, 
							unsigned char* dirh, unsigned char* dirv) const;

	// Get row and col by a position
	bool GetRowColByPos(const POINT_FLOAT& ptWorld, int* row, int* col) const;
	
	inline CAutoSceneConfig* GetAutoSceneConfig() const			{ return m_pAutoSceneConfig; }
	inline CAutoHomeBorderData* GetAutoHomeBorderData() const	{ return m_pAutoHomeBorderData; } 

	inline float	GetBlockSize() const		{ return m_fBlockSize; }
	inline float	GetWorldWid() const			{ return m_fWorldWid; }
	inline float	GetWorldLen() const			{ return m_fWorldLen; }
	inline int		GetBlockRowNum() const		{ return m_iNumBlockRow; }
	inline int		GetBlockColNum() const		{ return m_iNumBlockCol; }
	inline const RectF& GetSceneRect() const	{ return m_rcWorld; }
	inline void		SetWorldID(int nWorldID)	{ m_nWorldID = nWorldID; }
	inline int		GetWorldID() const			{ return m_nWorldID; }

protected:
	CAutoSceneConfig*		m_pAutoSceneConfig;		// Scene config
	CAutoHomeBorderData*	m_pAutoHomeBorderData;	// Home border line

	float			m_fWorldWid;		//	world width (x axis) in logic unit (metres)
	float			m_fWorldLen;		//	World length (z axis) in logic unit (metres)
	float			m_fBlockSize;		//	Block size (on x and z axis) in logic unit (metres)
	int				m_iNumBlock;		//	Number of block
	int				m_iNumBlockRow;		//	Block row number in whole world
	int				m_iNumBlockCol;		//	Block column number of whole world
	RectF			m_rcWorld;			//	Whole world area in logic unit (metres)

	int				m_nWorldID;			// World ID

protected:
	//	Compress horizontal direction to a byte
	BYTE CompressDirH(float x, float z) const;
	//	Decompress horizontal direction
	A3DVECTOR3 DecompressDirH(BYTE byDir) const;
	// Initialize
	bool Init(const char* szConfigFile);
	// Add Terrain data to terrain ID map
	void AddTerrainDataToMap(int nDataType, int nDataIndex, abase::hash_map<int, int>& mapTerrainID) const;
	// Update home by home map
	bool ApplyHomeDataMap(abase::hash_map<int, int>& mapTerrainID, callback& cb) const;
};

#endif // #ifndef _AUTOSCENE_H_

