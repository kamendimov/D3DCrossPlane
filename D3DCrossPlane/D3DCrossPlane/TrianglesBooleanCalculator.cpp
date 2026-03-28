#include "pch.h"
#include "TrianglesBooleanCalculator.h"
#include "math.h"
#include <cmath>

//Клас за изчисляване на позициите на триъгълниците спрямо координатите на точките.
//Целта е да се изключат от процедура на изчисляване за пресичане на триъгълници , които
//не се намират в обхвата един на друг.

bool CTrianglesBooleanCalculator::CheckCrossTrianglesPositions(CPlane* basicTriangle, CPlane* crossTriangle, double cubeSize)
{
	return ((AreThePlanesInSameDomain(basicTriangle, crossTriangle) ||
		     AreThePlanesInSameDomain(crossTriangle, basicTriangle)) &&
		    !AreThePlanesInOpositeCubePlanes(basicTriangle, crossTriangle, cubeSize));
}

bool CTrianglesBooleanCalculator::AreThePlanesInSameDomain(CPlane* basicTriangle, CPlane* crossTriangle)
{
	return DoesIncludePoint(basicTriangle, &crossTriangle->PlanePoint1) ||
		   DoesIncludePoint(basicTriangle, &crossTriangle->PlanePoint2) ||
		   DoesIncludePoint(basicTriangle, &crossTriangle->PlanePoint3);
}

bool CTrianglesBooleanCalculator::AreThePlanesInOpositeCubePlanes(CPlane* basicTriangle, CPlane* crossTriangle, double cubeSize)
{
	return (((DoesPlaneOverlapeTopSurface(basicTriangle, cubeSize) && DoesPlaneOverlapeBottomSurface(crossTriangle)) ||
		     (DoesPlaneOverlapeRightSurface(basicTriangle, cubeSize) && DoesPlaneOverlapeLeftSurface(crossTriangle)) ||
		     (DoesPlaneOverlapeFrontSurface(basicTriangle, cubeSize) && DoesPlaneOverlapeBackSurface(crossTriangle))));
}

bool CTrianglesBooleanCalculator::DoesPlaneOverlapeTopSurface(CPlane* triangle, double cubeSize)
{
	return abs(triangle->PlanePoint1.YCoord - cubeSize) < CSurfacePoint::FLOAT_PRECISION &&
		abs(triangle->PlanePoint2.YCoord - cubeSize) < CSurfacePoint::FLOAT_PRECISION &&
		abs(triangle->PlanePoint3.YCoord - cubeSize) < CSurfacePoint::FLOAT_PRECISION;
}

bool CTrianglesBooleanCalculator::DoesPlaneOverlapeBottomSurface(CPlane* triangle)
{
	return triangle->PlanePoint1.YCoord < CSurfacePoint::FLOAT_PRECISION &&
		triangle->PlanePoint2.YCoord < CSurfacePoint::FLOAT_PRECISION &&
		triangle->PlanePoint3.YCoord < CSurfacePoint::FLOAT_PRECISION;
}

bool CTrianglesBooleanCalculator::DoesPlaneOverlapeRightSurface(CPlane* triangle, double cubeSize)
{
	return abs(triangle->PlanePoint1.XCoord - cubeSize) < CSurfacePoint::FLOAT_PRECISION &&
		abs(triangle->PlanePoint2.XCoord - cubeSize) < CSurfacePoint::FLOAT_PRECISION &&
		abs(triangle->PlanePoint3.XCoord - cubeSize) < CSurfacePoint::FLOAT_PRECISION;
}

bool CTrianglesBooleanCalculator::DoesPlaneOverlapeLeftSurface(CPlane* triangle)
{
	return triangle->PlanePoint1.XCoord < CSurfacePoint::FLOAT_PRECISION &&
		triangle->PlanePoint2.XCoord < CSurfacePoint::FLOAT_PRECISION &&
		triangle->PlanePoint3.XCoord < CSurfacePoint::FLOAT_PRECISION;
}

bool CTrianglesBooleanCalculator::DoesPlaneOverlapeFrontSurface(CPlane* triangle, double cubeSize)
{
	return abs(triangle->PlanePoint1.ZCoord - cubeSize) < CSurfacePoint::FLOAT_PRECISION &&
		abs(triangle->PlanePoint2.ZCoord - cubeSize) < CSurfacePoint::FLOAT_PRECISION &&
		abs(triangle->PlanePoint3.ZCoord - cubeSize) < CSurfacePoint::FLOAT_PRECISION;
}

bool CTrianglesBooleanCalculator::DoesPlaneOverlapeBackSurface(CPlane* triangle)
{
	return triangle->PlanePoint1.ZCoord < CSurfacePoint::FLOAT_PRECISION &&
		triangle->PlanePoint2.ZCoord < CSurfacePoint::FLOAT_PRECISION &&
		triangle->PlanePoint3.ZCoord < CSurfacePoint::FLOAT_PRECISION;
}

bool CTrianglesBooleanCalculator::DoesIncludePoint(CPlane* basicTriangle, CSurfacePoint* point)
{
	return CheckX_domain(basicTriangle, point) || CheckY_domain(basicTriangle, point) || CheckZ_domain(basicTriangle, point);
}

bool CTrianglesBooleanCalculator::CheckX_domain(CPlane* basicTriangle, CSurfacePoint* point)
{
	return (((point->XCoord - min(basicTriangle->PlanePoint1.XCoord, basicTriangle->PlanePoint2.XCoord) >= 0.0) &&
		(max(basicTriangle->PlanePoint1.XCoord, basicTriangle->PlanePoint2.XCoord) - point->XCoord >= 0.0)) ||

		((point->XCoord - min(basicTriangle->PlanePoint2.XCoord, basicTriangle->PlanePoint3.XCoord) >= 0.0) &&
			(max(basicTriangle->PlanePoint2.XCoord, basicTriangle->PlanePoint3.XCoord) - point->XCoord >= 0.0)) ||

		((point->XCoord - min(basicTriangle->PlanePoint3.XCoord, basicTriangle->PlanePoint1.XCoord) >= 0.0) &&
			(max(basicTriangle->PlanePoint3.XCoord, basicTriangle->PlanePoint1.XCoord) - point->XCoord >= 0.0)));
}

bool CTrianglesBooleanCalculator::CheckY_domain(CPlane* basicTriangle, CSurfacePoint* point)
{
	return (((point->YCoord - min(basicTriangle->PlanePoint1.YCoord, basicTriangle->PlanePoint2.YCoord) >= 0.0) &&
		(max(basicTriangle->PlanePoint1.YCoord, basicTriangle->PlanePoint2.YCoord) - point->YCoord >= 0.0)) ||

		((point->YCoord - min(basicTriangle->PlanePoint2.YCoord, basicTriangle->PlanePoint3.YCoord) >= 0.0) &&
			(max(basicTriangle->PlanePoint2.YCoord, basicTriangle->PlanePoint3.YCoord) - point->YCoord >= 0.0)) ||

		((point->YCoord - min(basicTriangle->PlanePoint3.YCoord, basicTriangle->PlanePoint1.YCoord) >= 0.0) &&
			(max(basicTriangle->PlanePoint3.YCoord, basicTriangle->PlanePoint1.YCoord) - point->YCoord >= 0.0)));
}

bool CTrianglesBooleanCalculator::CheckZ_domain(CPlane* basicTriangle, CSurfacePoint* point)
{
	return (((point->ZCoord - min(basicTriangle->PlanePoint1.ZCoord, basicTriangle->PlanePoint2.ZCoord) >= 0.0) &&
		(max(basicTriangle->PlanePoint1.ZCoord, basicTriangle->PlanePoint2.ZCoord) - point->ZCoord >= 0.0)) ||

		((point->ZCoord - min(basicTriangle->PlanePoint2.ZCoord, basicTriangle->PlanePoint3.ZCoord) >= 0.0) &&
			(max(basicTriangle->PlanePoint2.ZCoord, basicTriangle->PlanePoint3.ZCoord) - point->ZCoord >= 0.0)) ||

		((point->ZCoord - min(basicTriangle->PlanePoint3.ZCoord, basicTriangle->PlanePoint1.ZCoord) >= 0.0) &&
			(max(basicTriangle->PlanePoint3.ZCoord, basicTriangle->PlanePoint1.ZCoord) - point->ZCoord >= 0.0)));
}

void CTrianglesBooleanCalculator::ResleaseCrossPoints(CSurfacePoint*& crossPoint1, CSurfacePoint*& crossPoint2)
{
	if (crossPoint1 != NULL)
	{
		delete crossPoint1;
		crossPoint1 = NULL;
	}
	if (crossPoint2 != NULL)
	{
		delete crossPoint2;
		crossPoint2 = NULL;
	}
}