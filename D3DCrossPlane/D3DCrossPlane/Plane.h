#pragma once

#include "pch.h"
#include "math.h"
#include "SurfacePoint.h"

class CPlane
{
public:
	CSurfacePoint PlanePoint1;
	CSurfacePoint PlanePoint2;
	CSurfacePoint PlanePoint3;

public:
	void CalculatePlaneToPlaneIntersaction(CSurfacePoint*& CrossPoint1, CSurfacePoint*& CrossPoint2, CPlane* CuttingPolygon);

private:
	void CreateResultPointIfLineContainsPoint(CSurfacePoint* basePoint1, CSurfacePoint* basePoint2,
		CSurfacePoint* cuttingPolygonPlanePoint, CSurfacePoint*& CrossPoint1, CSurfacePoint*& CrossPoint2);

	void CalcLineToLineIntersactionPoint(CSurfacePoint*& CrossPoint1, CSurfacePoint*& CrossPoint2,
		CSurfacePoint* CuttingPolygonPlanePoint1, CSurfacePoint* CuttingPolygonPlanePoint2);

	bool IsPointInLine(int& PointOverlapIndex, CSurfacePoint* LinePt1, CSurfacePoint* LinePt2, CSurfacePoint* SrfCrossResultPoint);

	void CalcLineToPlaneIntersactionPoint(bool& bHasCrossPoint, CSurfacePoint* pSrfPt1, CSurfacePoint* pSrfPt2,
		CSurfacePoint* pSrfPt3, CSurfacePoint* pLinePt1, CSurfacePoint* pLinePt2, CSurfacePoint* pResultPt);

	void CalculatePlaneNormalVector(CSurfacePoint* pSrfPt1, CSurfacePoint* pSrfPt2, CSurfacePoint* pSrfPt3,
		double& dA, double& dB, double& dC, double& dD);

	bool AreTheLinesParallel(CSurfacePoint* pLine1StartPoint, CSurfacePoint* pLine1EndPoint,
		CSurfacePoint* pLine2StartPoint, CSurfacePoint* pLine2EndPoint);

	bool DoLinesOverlape(CSurfacePoint* basePoint1, CSurfacePoint* basePoint2, CPlane* CuttingPolygon, 
		CSurfacePoint*& CrossPoint1, CSurfacePoint*& CrossPoint2);

	void CreateResultPoint(CSurfacePoint*& resultPoint, CSurfacePoint* crossPoint);
};