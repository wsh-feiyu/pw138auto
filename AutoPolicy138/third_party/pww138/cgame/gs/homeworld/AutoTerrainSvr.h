/*
 * FILE: AutoTerrain.h
 *
 * DESCRIPTION: Class for automaticlly generating terrain
 *
 * CREATED BY: Jiang Dalong, 2005/01/04
 *
 * HISTORY: 
 *
 * Copyright (c) 2001-2008 Archosaur Studio, All Rights Reserved.
 */

#ifndef _AUTOTERRAIN_H_
#define _AUTOTERRAIN_H_

#include "PerlinNoise2D.h"
#include "AutoSceneFuncSvr.h"
#include "AutoHomeCommonSvr.h"

extern const int MASK_SIZE;
extern const int MAX_HEIGHT;
extern const int BORDER_SIZE;

class CAutoHome;
class CAutoScene;
class A3DVECTOR3;

class CAutoTerrain
{
public:	// Types

	//	Height map data
	struct HEIGHTMAP
	{
		int			iWidth;			//	Size of height map
		int			iHeight;
		float*		pHeightData;	//	Raw height data
		float*		pAbsHeight;		//	Absolute height data
		float*		pAbsHeightBak;	//	Backuped absolute height data
		float*		pAbsHeightOri;	//	Origin absolute height data
		float*		pAbsHeightUp;	//	Up displacement of height data
		float*		pAbsHeightDown;	//	Down displacement of height data
		float*		pAbsHeightRoad;	//	Road displacement of height data
		A3DVECTOR3*	aNormals;		//	Vertex normal data
	};

	//	Vertex info
	struct VERTEXINFO
	{
		int		x;			//	x coordinate
		int		z;			//	z coordinate
		float	fHeight;	//	height
	};

	//	Up and down PRI
	enum UPDOWNPRI
	{
		UDP_BOTH = 0,	//	Add up and down
		UDP_UP,			//	If up, no down
		UDP_DOWN,		//	If down, no up
	};

	//	Border type
	enum BORDERTYPE
	{
		BT_LEFT = 0,
		BT_TOP,
		BT_RIGHT,
		BT_BOTTOM,
		BT_COUNT,
	};

	// Border smooth type
	enum BORDERSMOOTHTYPE
	{
		BST_NONE	= 0,
		BST_LINEAR	= 1,
		BST_COSINE	= 2,
		BST_ROUND	= 3,
	};

public:

	CAutoTerrain(CAutoHome* pAutoHome);
	virtual ~CAutoTerrain();

public:		//	Attributes

public:

	//	Initialize terrain
	bool Init();
	//	Release
	void Release();
	//	Tick
	bool Tick(DWORD dwTickTime);

	//	Update terrain
	bool CreateTerrainHeight(float fAmplitude, int nFrequency, float fPersistence, DWORD dwRandSeed);
	//	Reset terrain
	void ResetTerrain(bool bApply=true);
	// Restore base terrain
	bool RestoreBaseTerrain(bool bApply=true);

	//	Apply terrain height and normal
	bool ApplyHeightAndNormal(bool bUpdateNormal=true);

	// Get vertices of min and max height
	bool GetExtremeVertices(VERTEXINFO& min, VERTEXINFO& max);
	// Get vertices of min and max height in rect
	bool GetExtremeVerticesInRect(VERTEXINFO& min, VERTEXINFO& max, RectI rect);
	// Update absolute height by up and down at a position
	bool UpdateAbsHeightAtPos(int nPos);
	// Update Absolute height by up and down
	bool UpdateAbsHeight();
	// Clear all hill
	bool ClearAllHill(bool bUpdate);
	// Clear road height
	bool ClearRoadHeight(bool bUpdate);
	// Get height weight by x,y weights
	float GetHeightWeight(float fWeightX, float fWeightY);
	//	Update vertex normals
	bool UpdateVertexNormals();
	//	Reset height data for file
	bool ResetHeightData(float fMaxHeight);
	
	// Get height at a special position from height map
	float GetPosHeightFromHeightmap(const A3DVECTOR3& vPos);
	// Get local terrain area
	void GetTerrainAreaLocal(RectF& rcTerrain);
	// Smooth height map border
	bool SmoothHeightBorder();
	// Get border smooth weight
	float GetBorderSmoothWeight(int nBorder, float fWeight);

	// Export heightmap
	bool ExportHeightmap(const char* szFileName);

	inline CAutoHome* GetAutoHome() { return m_pAutoHome; }
	inline HEIGHTMAP* GetHeightMap() { return &m_HeightMap; }
	inline bool GetReady() { return m_bReady; }
	inline void SetReady(bool bReady) { m_bReady = bReady; }
	inline float GetMaxTerrainHeight() { return m_MaxVertex.fHeight; }
	inline float GetMinTerrainHeight() { return m_MinVertex.fHeight; }
	inline float GetTerrainSize() { return m_fTerrainSize; }
	inline float GetTileSize() { return m_fTileSize; }
	inline void SetNeedRefreshHeight(bool bNeed) { m_bNeedRefreshHeight = bNeed; }
	inline void SetUpDownPri(int nPri) { m_nUpDownPri = nPri; }
	inline int GetUpDownPri() { return m_nUpDownPri; }
	inline bool IsBorderSmoothed() { return m_bBorderSmoothed; }
	inline bool IsBorderNormalFixed(int nBorder) { return m_bBorderNormalFixed[nBorder]; }
	inline void SetBorderNormalFixed(int nBorder, bool bFixed) { m_bBorderNormalFixed[nBorder] = bFixed; }
	inline void SetBorderSmoothType(int nBorder, int nType) { m_nBorderSmoothType[nBorder] = nType; }
	inline void SetBorderSmoothWidth(int nBorder, float fWidth) { m_fBorderSmoothWidth[nBorder] = fWidth; }
	
	//	Get terrain area in meters
	const RectF& GetTerrainArea() { return m_rcTerrain; }
	//	Get height scale of terrain
	float GetMaxHeight() { return m_fMaxHeight; }
	//	Get offset of terrain on Y axis
	float GetYOffset() { return m_fYOffset; }
	//	Blur a area
	bool BlurArea(float* pData, int nWidth, int nHeight);

protected:	// Attributes

	CAutoHome*		m_pAutoHome;		// 	Home object
	CAutoScene*		m_pAutoScene;		//	Scene object

	HEIGHTMAP		m_HeightMap;		// 	Height map
	bool			m_bReady;			// 	Height map ready

	float			m_fTerrainSize;		// 	Terrain size(meter)
	float			m_fTileSize;		// 	Tile size(meter)
	RectF			m_rcTerrain;		// 	Terrain rect(meter)
	VERTEXINFO		m_MinVertex;		// 	Vertex with min height
	VERTEXINFO		m_MaxVertex;		// 	Vertex with max height
	bool			m_bNeedRefreshHeight;//	 Need refresh height

	float			m_fMaxHeight;		//	Terrain's height scale, this isn't the maximum absolute height of terrain
	float			m_fYOffset;			//	Terrain's offset on Y axis

	int				m_nUpDownPri;		// Terrain up and down PRI
										// 0:Add hill and valley; 1: If hill, ignore valley; 2:If valley, ignore hill
	
	bool			m_bBorderSmoothed;	// Is border smoothed?
	bool			m_bBorderNormalFixed[BT_COUNT];	// Is border normal fixed? 0:left,1:top,2:right,3:bottom
	int				m_nBorderSmoothType[BT_COUNT];	// Border smooth type
	float			m_fBorderSmoothWidth[BT_COUNT];	// Border smooth width

protected:	//	Operations

	//	Create height map
	bool CreateHeightMap(float fAmplitude, int nFrequency, float fPersistence, DWORD dwRandSeed);
	//	Release height map
	void ReleaseHeightMap();

	//	Calculate terrain area
	void CalcTerrainArea();
	//	Create absolute height data
	bool CreateAbsHeightData();
	//	Get real height
	float GetRealHeight(int n) { return m_fYOffset + m_HeightMap.pHeightData[n] * m_fMaxHeight; }
};

#endif // #ifndef _AUTOTERRAIN_H_
