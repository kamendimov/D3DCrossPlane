#include "pch.h"
#include "SurfacePoint.h"

double CSurfacePoint::CalcDistanceToPoint(CSurfacePoint* SurfacePoint)
{
	double fDeltaX = XCoord - SurfacePoint->XCoord;
	double fDeltaY = YCoord - SurfacePoint->YCoord;
	double fDeltaZ = ZCoord - SurfacePoint->ZCoord;

	double fChord = sqrt(fDeltaX * fDeltaX + fDeltaY * fDeltaY + fDeltaZ * fDeltaZ);
	return fChord;
}

bool CSurfacePoint::DoesPointOverlap(CSurfacePoint* pVerPoint)
{
	double fDistance = CalcDistanceToPoint(pVerPoint);
	return (fDistance <= CSurfacePoint::FLOAT_PRECISION);
}