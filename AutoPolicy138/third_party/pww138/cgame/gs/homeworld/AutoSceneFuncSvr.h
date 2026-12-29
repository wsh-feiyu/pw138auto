/*
 * FILE: AutoSceneFunc.h
 *
 * DESCRIPTION: Some base functions for terrain
 *
 * CREATED BY: Jiang Dalong, 2005/03/25
 *
 * HISTORY: 
 *
 * Copyright (c) 2001-2008 Archosaur Studio, All Rights Reserved.
 */
#ifndef _AUTOSCENEFUNC_H_
#define _AUTOSCENEFUNC_H_

#include <stdio.h>

#define _max(a,b)    (((a) > (b)) ? (a) : (b))
#define _min(a,b)    (((a) < (b)) ? (a) : (b))

typedef struct
{
	float x;
	float y;
}POINT_FLOAT;

struct RectF
{
	RectF() {}
	RectF(float _left, float _top, float _right, float _bottom) 
	{
		left = _left;
		top = _top;
		right = _right;
		bottom = _bottom;
	}
	float left;
	float top;
	float right;
	float bottom;
	float Width() { return right - left; }
	float Height() { return bottom - top; }
};

struct RectI
{
	RectI() {}
	RectI(int _left, int _top, int _right, int _bottom) 
	{
		left = _left;
		top = _top;
		right = _right;
		bottom = _bottom;
	}
	int left;
	int top;
	int right;
	int bottom;
	int Width() { return right - left; }
	int Height() { return bottom - top; }
};

// Distance between 2 points
float Distance(POINT_FLOAT pt1, POINT_FLOAT pt2);
// Shortest distance between a point and a part line. pType: 0: To edge; 1: To ptLine1; 2: To ptLine2
float DistanceToPartLine(POINT_FLOAT pt, POINT_FLOAT ptLine1, POINT_FLOAT ptLine2, POINT_FLOAT* ptCross, int* pType);
// Slope of a line
float LineSlope(POINT_FLOAT pt1, POINT_FLOAT pt2);
// Which side of the line does a point lie
float AtLineSide(POINT_FLOAT pt, POINT_FLOAT ptLine1, POINT_FLOAT ptLine2);
// Law of cosine
float CosByLawOfCosine(POINT_FLOAT pt, POINT_FLOAT ptLine1, POINT_FLOAT ptLine2);
// Find the point on a line by some distance from a start point
POINT_FLOAT PointAtLine(POINT_FLOAT pt1, POINT_FLOAT pt2, float fDis);
// Calculate a point's position weight on a line
float WeightOnLine(POINT_FLOAT pt, POINT_FLOAT pt1, POINT_FLOAT pt2);
// Whether 2 lines are crossing
bool IsTwoLineCross(POINT_FLOAT ptStart1, POINT_FLOAT ptEnd1, POINT_FLOAT ptStart2, POINT_FLOAT ptEnd2);

// Change linear weight to cos weight
float CosWeight(float fWeight);
// Change linear weight to quarter round weight
float QuarRoundWeight(float fWeight);

float _getAngle(float X,float Y);
void _SwapFloat(float& a, float& b);

#define SAFERELEASE(p) \
{ \
	if (NULL != p) \
	{ \
		delete[] p; \
		p = NULL; \
	} \
}

#define _PI		3.1415926535f
#define DEG2RAD(deg) ((deg) * _PI / 180.0f)
#define RAD2DEG(rad) ((rad) * 180.0f / _PI)

#endif // #ifndef _AUTOSCENEFUNC_H_
