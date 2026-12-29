/*
 * FILE: AutoHomeAction.h
 *
 * DESCRIPTION: Class for home actions
 *
 * CREATED BY: Jiang Dalong, 2005/05/08
 *
 * HISTORY: 
 *
 * Copyright (c) 2001-2008 Archosaur Studio, All Rights Reserved.
 */

#ifndef _AUTOHOMEACTION_H_
#define _AUTOHOMEACTION_H_

#include "AutoSceneFuncDlv.h"
#include "AutoHomeCommonDlv.h"
#include <vector.h>

class CAutoHome;

enum TERRAINACTIONTYPE
{
	TAT_BASE_TERRAIN			= 0,
	TAT_HILL_RECT				= 1,
	TAT_HILL_POLY				= 2,
	TAT_HILL_LINE				= 3,
	TAT_TEXTURE_POLY			= 4,
	TAT_WATER					= 5,
	TAT_ROAD					= 6,
	TAT_FOREST_POLY				= 7,
	TAT_FOREST_LINE				= 8,
	TAT_GRASS_POLY				= 9,
	TAT_BUILDING				= 10,
	TAT_BASE_TEXTURE_INFO		= 11,
	TAT_HILL_TEXTURE_INFO		= 12,
	TAT_PART_TEXTURE_INFO		= 13,
	TAT_WATER_TEXTURE_INFO		= 14,
	TAT_ROAD_TEXTURE_INFO		= 15,
	TAT_TERRAIN_FLAT			= 16,
	TAT_SKY						= 17,
	TAT_LIGHT					= 18,
	TAT_FOG						= 19,
	TAT_BASE_MASK				= 20,
	TAT_FOREST_POINT			= 21,
	TAT_GRASS_POINT				= 22,
	TAT_HOME_KEEPER				= 23,
}; 

class CAutoHomeAction   
{
public:
	struct BASETERRAIN// Base terrain
	{
		int		nOperator;
		float	fMaxHeight;
		int		nBaseFrequency;
		float	fPersistence;
		float	fTextureRatio;
		float	fMainTexture;
		float	fPatchTexture;
		float	fPatchDivision;
		DWORD	dwRandomSeed;
		DWORD	dwElementID;
	};
	struct TEXTUREINFO// Texture info
	{
		int		nOperator;
		float	fMainTextureU;
		float	fMainTextureV;
		float	fPatchTextureU;
		float	fPatchTextureV;
		DWORD	dwMainID;
		DWORD	dwPatchID;
		DWORD	dwMainElementID;
		DWORD	dwPatchElementID;
	};
	struct HILLPOLY// Hill poly
	{
		int	  nOperator;
		float fMaxHeight;
		float fMainSmooth;
		float fPartSmooth;
		DWORD dwSeed;
		float fTextureRatio;
		float fMainTexture;
		float fPatchTexture;
		float fPatchDivision;
		float fBridgeScope;
		float fBridgeDepth;
		int nNumPoints;
		bool bHillUp;
		int nNumCurvePoint;
		float fBorderErode;
		DWORD	dwElementID;
		POINT_FLOAT* pPoints;
		float* pCurvePoints;
	};
	struct HILLLINE// Hill line
	{
		int   nOperator;
		float fMaxHeight;
		float fHillWidth;
		float fMainSmooth;
		float fPartSmooth;
		DWORD dwSeed;
		float fTextureRatio;
		float fMainTexture;
		float fPatchTexture;
		float fPatchDivision;
		float fBridgeScope;
		int nNumPoints;
		bool  bHillUp;
		int nNumCurvePoint;
		int nNumCurveLinePoint;
		float fBorderErode;
		DWORD	dwElementID;
		POINT_FLOAT* pPoints;
		float* pCurvePoints;
		float* pCurveLinePoints;
	};
	struct PARTTEXTURE// Part texture
	{
		int nOperator;
		float fTextureRatio;
		float fMainTexture;
		float fPatchTexture;
		float fPatchDivision;
		DWORD dwSeed;
		float fBorderScope;
		int nTextureType;
		int nNumPoints;
		DWORD	dwElementID;
		POINT_FLOAT* pPoints;
	};
	struct WATER// Water
	{
		int nOperator;
		float fWaterHeight;
		float fSandWidth;
		float fWaveSize;
		DWORD	dwElementID;
	};
	struct ROAD// Road
	{
		int nOperator;
		float fRoadWidth;
		float fRoadHeight;
		float fMainSmooth;
		float fPartSmooth;
		DWORD dwSeed;
		bool bFlatRoad;
		int nNumPoints;
		DWORD	dwElementID;
		POINT_FLOAT* pPoints;
	};
	struct FORESTPOLY// Forest poly
	{
		int nOperator;
		int nPlantType;
		float fDensityX;
		float fDensityZ;
		float fMaxSlope;
		int nNumTreeType;
		DWORD dwSeed;
		int nNumPoints;
		DWORD	dwElementID;
		DWORD* pIDs;
		float* pWeights;
		POINT_FLOAT* pPoints;
	};
	struct FORESTLINE// Forest line
	{
		int nOperator;
		float fSpace;
		float fSpaceNoise;
		float fMaxSlope;
		int nNumTreeType;
		DWORD dwSeed;
		int nNumPoints;
		DWORD	dwElementID;
		DWORD* pIDs;
		float* pWeights;
		POINT_FLOAT* pPoints;
	};
	struct GRASSPOLY// Grass poly
	{
		int nOperator;
		int nGrassKind;
		float fDensity;
		DWORD dwSeed;
		int nNumGrassType;
		int nNumPoints;
		DWORD	dwElementID;
		DWORD* pIDs;
		float* pWeights;
		POINT_FLOAT* pPoints;
	};
	struct BUILDING// Building
	{
		int nOperator;
		DWORD dwTypeID;
		DWORD dwUniqueID;
		int	nParentIndex;
		DWORD dwParentPlaneID;
		float fPosX;
		float fPosY;
		float fPosZ;
		float fRotateY;
		DWORD	dwElementID;
	};
	struct TERRAINFLAT// Terrain flat
	{
		int nOperator;
		int nNumPoints;
		DWORD	dwElementID;
		POINT_FLOAT* pPoints;
	};
	struct SKY// Sky
	{
		int nOperator;
		DWORD dwDaySkyID;
		DWORD dwNightSkyID;
	};
	struct LIGHT// Light
	{
		int nOperator;
		int nNameLength;
		float fPosX;
		float fPosY;
		float fPosZ;
		DWORD dwColor;
		DWORD dwAmbient;
		float fRange;
		float fFallOff;
		float fAttenuation0;
		float fAttenuation1;
		float fAttenuation2;
		DWORD dwStatus;
		char* szName;
	};
	struct FOG// fog
	{
		int nOperator;
		bool bFogEnableDay;
		float fFogStartDay;
		float fFogEndDay;
		DWORD dwFogColorDay;
		bool bFogEnableNight;
		float fFogStartNight;
		float fFogEndNight;
		DWORD dwFogColorNight;
		DWORD dwFogColorWater;
	};
	struct FORESTPOINT// Forest point
	{
		int			nOperator;
		DWORD		dwID;
		float		fPosX;
		float		fPosZ;
		DWORD	dwElementID;
	};
	struct GRASSPOINT// Grass point
	{
		int				nOperator;
		int				nGrassKind;
		DWORD			dwID;
		POINT_FLOAT		ptPos;
		float			fWidth;
		float			fHeight;
		float			fDensity;
		DWORD			dwSeed;
		DWORD			dwElementID;
	};
	struct HOMEKEEPER// Home keeper
	{
		int				nOperator;
		float			fPosX;
		float			fPosY;
		float			fPosZ;
		float			fDirX;
		float			fDirY;
		float			fDirZ;
		DWORD			dwElementID;
	};

public:
	CAutoHomeAction(CAutoHome* pAutoHome);
	virtual ~CAutoHomeAction();

public:
	// Save all actions
	bool SaveActions(const char* szFile);
	// Load actions
	bool LoadActions(const char* szFile);
	// Save actions to a memory
	bool SaveActionsToMemory(char** pMemAction, DWORD* pMemSize);
	// Load actions from a memory
	bool LoadActionsFromMemory(const char* pMemAction, DWORD dwMemSize);
	// Get all action count
	int GetActionCount();
	// Release
	void Release();

	// Load actions, only for test
	bool LoadActionsTemp(const char* szFile, int* pSize, char** ppMemAction);

	inline void SetUpDownPri(int nPri) { m_nUpDownPri = nPri; }
	inline int GetUpDownPri() { return m_nUpDownPri; }
	inline void SetBorderSmoothType(int nBorder, int nType) { m_aBorderSmoothType[nBorder] = nType; }
	inline int* GetBorderSmoothType() { return m_aBorderSmoothType; }
	inline void SetBorderSmoothWidth(int nBorder, float fWidth) { m_aBorderSmoothWidth[nBorder] = fWidth; }
	inline float* GetBorderSmoothWidth() { return m_aBorderSmoothWidth; }

	inline abase::vector<HILLPOLY>* GetActionHillPoly() { return &m_aHillPoly; }
	inline abase::vector<ROAD>* GetActionRoad() { return &m_aRoad; }
	inline abase::vector<TERRAINFLAT>* GetActionTerrainFlat() { return &m_aTerrainFlat; }
	inline abase::vector<PARTTEXTURE>* GetActionPartTexture() { return &m_aPartTexture; }
	inline abase::vector<FORESTPOINT>* GetActionForestPoint() { return &m_aForestPoint; }
	inline abase::vector<GRASSPOINT>* GetActionGrassPoint() { return &m_aGrassPoint; }
	inline abase::vector<BUILDING>* GetActionBuilding() { return &m_aBuilding; }
	inline int GetNumActionHillPoly() { return m_aHillPoly.size(); }
	inline int GetNumActionRoad() { return m_aRoad.size(); }
	inline int GetNumActionTerrainFlat() { return m_aTerrainFlat.size(); }
	inline int GetNumActionPartTexture() { return m_aPartTexture.size(); }
	inline int GetNumActionBuilding() { return m_aBuilding.size(); }
	inline int GetNumActionForestPoint() { return m_aForestPoint.size(); }
	inline int GetNumActionGrassPoint()	{ return m_aGrassPoint.size(); }
	inline TEXTUREINFO& GetHillTextureInfo()	{ return m_anHillTextureInfo; }
	inline TEXTUREINFO& GetPartTextureInfo()	{ return m_anPartTextureInfo; }
	inline TEXTUREINFO& GetRoadTextureInfo()	{ return m_anRoadTextureInfo; }
	inline TEXTUREINFO& GetWaterTextureInfo()	{ return m_anWaterTextureInfo; }
	inline HOMEKEEPER* GetActionHomeKeeper() { return &m_anHomeKeeper; }
	inline bool IsAddHomeKeeper() { return m_bAddHomeKeeper; }

protected:
	CAutoHome*				m_pAutoHome;			// Auto home point
	BASETERRAIN				m_anBaseTerrain;		// Base terrain
	abase::vector<HILLPOLY>			m_aHillPoly;	// Hill poly
	abase::vector<ROAD>				m_aRoad;		// Road action
	abase::vector<TERRAINFLAT>		m_aTerrainFlat;	// Terrain flat action
	abase::vector<PARTTEXTURE>		m_aPartTexture;	// Part texture
	abase::vector<BUILDING>			m_aBuilding;	// Building action
	abase::vector<FORESTPOINT>		m_aForestPoint;	// Forest point action
	abase::vector<GRASSPOINT>		m_aGrassPoint;	// Grass point action
	WATER					m_anWater;				// Water action
	TEXTUREINFO				m_anHillTextureInfo;	// Hill texture info action
	TEXTUREINFO				m_anPartTextureInfo;	// Part texture info action
	TEXTUREINFO				m_anWaterTextureInfo;	// Water texture info action
	TEXTUREINFO				m_anRoadTextureInfo;	// Road texture info action
	HOMEKEEPER				m_anHomeKeeper;			// Home keeper

	bool					m_bAddBaseTerrain;		// Is add base terrain?
	bool					m_bAddWater;			// Is add water?
	bool					m_bAddHillTextureInfo;	// Is add hill texture info?
	bool					m_bAddPartTextureInfo;	// Is add part texture info?
	bool					m_bAddWaterTextureInfo;	// Is add water texture info?
	bool					m_bAddRoadTextureInfo;	// Is add road texture info?
	bool					m_bAddHomeKeeper;		// Is add home keeper?

	int						m_nUpDownPri;			// Terrain up and down PRI
	int						m_aBorderSmoothType[4];	// Border smooth type
	float					m_aBorderSmoothWidth[4];// Border smooth width

	int						m_nHillPolyNodePos;		// Current hill poly node position
	int						m_nRoadNodePos;			// Current road node position
	int						m_nTerrainFlatNodePos;	// Current terrain flat node position
	int						m_nPartTextureNodePos;	// Current part texture node position
	int						m_nBuildingNodePos;		// Current building node position
	int						m_nForestPointNodePos;	// Current forest point node position
	int						m_nGrassPointNodePos;	// Current grass point node position

protected:
	// Clear all actions
	void ClearAllActions();
	// Clear all hill actions
	void ClearAllHillActions();
	// Clear all part texture actions
	void ClearAllPartTextureActions();
	// Clear all road actions
	void ClearAllRoadActions();
	// Clear all forest actions
	void ClearAllForestActions();
	// Clear all grass actions
	void ClearAllGrassActions();
	// Clear all terrain flat actions
	void ClearAllTerrainFlatActions();
	// Clear all building actions
	void ClearAllBuildingActions();
	// Check memory size
	bool CheckMemorySize(const char* pMemStart, const char* pMemCur, DWORD dwTotlSize, DWORD dwReadSize);
};

#endif // #ifndef _AUTOHOMEACTION_H_
