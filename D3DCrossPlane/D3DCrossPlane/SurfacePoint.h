#pragma once
class CSurfacePoint
{
public:
	static constexpr double FLOAT_PRECISION = 0.0001;
public:
	double XCoord;
	double YCoord;
	double ZCoord;

public:
	double CalcDistanceToPoint(CSurfacePoint* SurfacePoint);
	bool DoesPointOverlap(CSurfacePoint* pVerPoint);
};

