/*
 * FILE: Terrain.h
 *
 * DESCRIPTION: header for terrain class on server side
 *
 * CREATED BY: Hedi, 2004/11/22 
 *
 * HISTORY:
 *
 * Copyright (c) 2004 Archosaur Studio, All Rights Reserved.
 */

#ifndef _HOME_TERRAIN_H_
#define _HOME_TERRAIN_H_

#include "../terrain.h"

class HomeTerrain
{
private:
	// height map buffer and width height of it
	float *				m_pHeights;			// height map points of this terrain object
	int					m_nNumVertX;		// how many points in one row of this terrain object
	int					m_nNumVertZ;		// how many points in one column of this terrain object

	// range of this terrain object
	float				m_ox;				// origin (left-top point) of this terrain object
	float				m_oz;
	
	float				m_vGridSizeInv;		// value to be multiplied to get grid coords.

	// configuration data
	TERRAINCONFIG		m_config;			// terrain configuration data

	int 			m_lock;
public:
	inline float * GetHeights()			{ return m_pHeights; }
	inline int GetNumVertX()			{ return m_nNumVertX; }
	inline int GetNumVertZ()			{ return m_nNumVertZ; }

protected:

public:
	HomeTerrain();
	~HomeTerrain();

	bool Init(const TERRAINCONFIG& config, float xmin, float zmin, float xmax, float zmax);
	bool Release();
	bool UpdateHeight(float xmin, float zmin, int width, int height, const float * data);

	float GetHeightAt(float x, float z);
};

#endif//_TERRAIN_H_

