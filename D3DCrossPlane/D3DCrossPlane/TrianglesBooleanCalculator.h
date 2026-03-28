#pragma once

#include "Plane.h"
#include "Cube.h"

class CTrianglesBooleanCalculator
{
public:
	bool CheckCrossTrianglesPositions(CPlane* basicTriangle, CPlane* crossTriangle, double cubeSize);
	void ResleaseCrossPoints(CSurfacePoint*& crossPoint1, CSurfacePoint*& crossPoint2);
private:
	bool AreThePlanesInSameDomain(CPlane* basicTriangle, CPlane* crossTriangle);
	bool AreThePlanesInOpositeCubePlanes(CPlane* basicTriangle, CPlane* crossTriangle, double cubeSize);
	bool DoesIncludePoint(CPlane* basicTriangle, CSurfacePoint* point);
	bool CheckX_domain(CPlane* basicTriangle, CSurfacePoint* point);
	bool CheckY_domain(CPlane* basicTriangle, CSurfacePoint* point);
	bool CheckZ_domain(CPlane* basicTriangle, CSurfacePoint* point);
	bool DoesPlaneOverlapeTopSurface(CPlane* triangle, double cubeSize);
	bool DoesPlaneOverlapeBottomSurface(CPlane* triangle);
	bool DoesPlaneOverlapeRightSurface(CPlane* triangle, double cubeSize);
	bool DoesPlaneOverlapeLeftSurface(CPlane* triangle);
	bool DoesPlaneOverlapeFrontSurface(CPlane* triangle, double cubeSize);
	bool DoesPlaneOverlapeBackSurface(CPlane* triangle);
};
