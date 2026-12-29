/*
 * FILE: AutoHomeKeeper.h
 *
 * DESCRIPTION: Class for home keeper
 *
 * CREATED BY: Jiang Dalong, 2007/01/09
 *
 * HISTORY: 
 *
 * Copyright (c) 2001-2008 Archosaur Studio, All Rights Reserved.
 */

#ifndef _AUTOHOMEKEEPER_H_
#define _AUTOHOMEKEEPER_H_

#include <a3dvector.h>

class CAutoHome;

class CAutoHomeKeeper  
{
public:
	CAutoHomeKeeper(CAutoHome* pAutoHome);
	virtual ~CAutoHomeKeeper();
	
	void Release();
	bool AddHomeKeeper(float fPosX, float fPosZ, const A3DVECTOR3& vDir);
	bool ResetPos(float fPosX, float fPosZ);
	bool ResetDir(const A3DVECTOR3& vDir);

	inline A3DVECTOR3 GetHomeKeeperPos()	{ return m_vPos; }
	inline A3DVECTOR3 GetHomeKeeperDir()	{ return m_vDir; }
	inline bool IsAddHomeKeeper()			{ return m_bAddHomeKeeper; }

protected:
	CAutoHome*		m_pAutoHome;
	
	A3DVECTOR3		m_vPos;
	A3DVECTOR3		m_vDir;

	bool			m_bAddHomeKeeper;
};

#endif // #ifndef _AUTOHOMEKEEPER_H_

