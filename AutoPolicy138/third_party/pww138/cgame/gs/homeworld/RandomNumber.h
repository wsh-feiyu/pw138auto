/*
 * FILE: RandomNumber.h
 *
 * DESCRIPTION: Random sequence method by Linear Congruence Generator
 *
 * CREATED BY: Jiang Dalong, 2007/1/18
 *
 * HISTORY: 
 *
 * Copyright (c) 2001-2008 Archosaur Studio, All Rights Reserved.
 */

#ifndef _RANDOMNUMBER_H_
#define _RANDOMNUMBER_H_

class CRandomNumber
{

public:
	CRandomNumber(unsigned int nSeed);
	~CRandomNumber();

public:
	void Srand(unsigned int nSeed);
	unsigned int Rand();

protected:
	unsigned int	m_nSeed;
};

#endif // #ifndef _RANDOMNUMBER_H_
