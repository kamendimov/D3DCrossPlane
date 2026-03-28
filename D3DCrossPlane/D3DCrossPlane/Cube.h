#pragma once

#include "CubePlane.h"
#include "SurfacePoint.h"

class CCube
{
private:
	double const CUBE_POW = 0.333333333333333;
private:
	CPtrArray cubePoints;
public:
	CCubePlane top;
	CCubePlane bottom;

	CCubePlane front;
	CCubePlane back;

	CCubePlane right;
	CCubePlane left;

	double CubeSize;
public:
	CCube();
	~CCube();
public:
	int GetNumberPoints();
	void CalculatePoints(double cubeSize, int numberOfPoints);
	CSurfacePoint* GetPointByIndex(int Index);
private:
	void ReleasePoints();
	void CalculateTopPoints(double cubeSize, double step);
	void CalculateBottomPoints(double cubeSize, double step);
	void CalculateFrontPoints(double cubeSize, double step);
	void CalculateBackPoints(double cubeSize, double step);
	void CalculateRightPoints(double cubeSize, double step);
	void CalculateLeftPoints(double cubeSize, double step);
};