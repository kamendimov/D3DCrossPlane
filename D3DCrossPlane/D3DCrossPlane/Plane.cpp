#pragma once
#include "pch.h"
#include "Plane.h"
#include <cmath>

//Процеса се състои от два етапа:
//1. Изчисляване дали пресичащия триъгълник има обща права с пресичания.
	//Ако това е така се изчислява , коя точка от двете прави е аст от правата на другия триъгълник.
    //Както е описано в документа првсечните точки са такива , които са включени в дргата права.
	//Това означава , че е възможно и двете точки от едната права да са включени в другата , както и 
	//една точка от едната права да е включена в другара , а втората включена да е от втората права в първата.
//2. Ако условието от т. 1 не е изпълненто се преминава към общия случай на изчисляване на пресечна права между двата
	//триъгълника.

void CPlane::CalculatePlaneToPlaneIntersaction(CSurfacePoint*& CrossPoint1, CSurfacePoint*& CrossPoint2, CPlane* CuttingPolygon)
{
	if (!DoLinesOverlape(&PlanePoint1, &PlanePoint2, CuttingPolygon, CrossPoint1, CrossPoint2) &&
		!DoLinesOverlape(&PlanePoint2, &PlanePoint3, CuttingPolygon, CrossPoint1, CrossPoint2) &&
		!DoLinesOverlape(&PlanePoint3, &PlanePoint1, CuttingPolygon, CrossPoint1, CrossPoint2))
	{
		CalcLineToLineIntersactionPoint(CrossPoint1, CrossPoint2, &CuttingPolygon->PlanePoint1, &CuttingPolygon->PlanePoint2);
		CalcLineToLineIntersactionPoint(CrossPoint1, CrossPoint2, &CuttingPolygon->PlanePoint2, &CuttingPolygon->PlanePoint3);
		CalcLineToLineIntersactionPoint(CrossPoint1, CrossPoint2, &CuttingPolygon->PlanePoint3, &CuttingPolygon->PlanePoint1);
	}
}

bool CPlane::DoLinesOverlape(CSurfacePoint* basePoint1, CSurfacePoint* basePoint2, CPlane* CuttingPolygon, 
	CSurfacePoint*& crossPoint1, CSurfacePoint*& crossPoint2)
{
	int OverlapPointIndex;
	//Изчисляване на успоредност.
	if (AreTheLinesParallel(basePoint1, basePoint2, &CuttingPolygon->PlanePoint1, &CuttingPolygon->PlanePoint2))
	{
		CreateResultPointIfLineContainsPoint(basePoint1, basePoint2, &CuttingPolygon->PlanePoint1, crossPoint1, crossPoint2);
		CreateResultPointIfLineContainsPoint(basePoint1, basePoint2, &CuttingPolygon->PlanePoint2, crossPoint1, crossPoint2);
		return true;
	}
	if (AreTheLinesParallel(basePoint1, basePoint2, &CuttingPolygon->PlanePoint2, &CuttingPolygon->PlanePoint3))
	{
		CreateResultPointIfLineContainsPoint(basePoint1, basePoint2, &CuttingPolygon->PlanePoint2, crossPoint1, crossPoint2);
		CreateResultPointIfLineContainsPoint(basePoint1, basePoint2, &CuttingPolygon->PlanePoint3, crossPoint1, crossPoint2);
		return true;
	}
	if (AreTheLinesParallel(basePoint1, basePoint2, &CuttingPolygon->PlanePoint3, &CuttingPolygon->PlanePoint1))
	{
		CreateResultPointIfLineContainsPoint(basePoint1, basePoint2, &CuttingPolygon->PlanePoint3, crossPoint1, crossPoint2);
		CreateResultPointIfLineContainsPoint(basePoint1, basePoint2, &CuttingPolygon->PlanePoint1, crossPoint1, crossPoint2);
		return true;
	}
	return false;
}

void CPlane::CreateResultPointIfLineContainsPoint(CSurfacePoint* basePoint1, CSurfacePoint* basePoint2, 
	CSurfacePoint* cuttingPolygonPlanePoint, CSurfacePoint*& crossPoint1, CSurfacePoint*& crossPoint2)
{
	if (crossPoint1 == NULL || crossPoint2 == NULL)
	{
		int OverlapPointIndex;
		//Изчисляване дали точката е част от правата.
		if (IsPointInLine(OverlapPointIndex, basePoint1, basePoint2, cuttingPolygonPlanePoint))
		{
			//Създаване на пресечна точка.
			if (crossPoint1 == NULL)
			{
				CreateResultPoint(crossPoint1, cuttingPolygonPlanePoint);
			}
			else if (crossPoint2 == NULL)
			{
				CreateResultPoint(crossPoint2, cuttingPolygonPlanePoint);
			}
		}
	}
}

void CPlane::CreateResultPoint(CSurfacePoint*& resultPoint, CSurfacePoint* crossPoint)
{
	resultPoint = new CSurfacePoint;
	resultPoint->XCoord = crossPoint->XCoord;
	resultPoint->YCoord = crossPoint->YCoord;
	resultPoint->ZCoord = crossPoint->ZCoord;
}

void CPlane::CalcLineToLineIntersactionPoint(CSurfacePoint*& CrossPoint1, CSurfacePoint*& CrossPoint2,
	CSurfacePoint* CuttingPolygonPlanePoint1, CSurfacePoint* CuttingPolygonPlanePoint2)
{
	int OverlapPointIndex;

	CSurfacePoint ResultPoint;
	bool HasCrossPoint;

	CalcLineToPlaneIntersactionPoint(HasCrossPoint, &PlanePoint1, &PlanePoint2, &PlanePoint3,
		CuttingPolygonPlanePoint1, CuttingPolygonPlanePoint2, &ResultPoint);

	if (HasCrossPoint)
	{
		HasCrossPoint = IsPointInLine(OverlapPointIndex, CuttingPolygonPlanePoint1, CuttingPolygonPlanePoint2, &ResultPoint);
		if (HasCrossPoint)
		{
			if (CrossPoint1 == NULL)
			{
				CrossPoint1 = new CSurfacePoint;
				CrossPoint1->XCoord = ResultPoint.XCoord;
				CrossPoint1->YCoord = ResultPoint.YCoord;
				CrossPoint1->ZCoord = ResultPoint.ZCoord;
			}
			else if (CrossPoint2 == NULL)
			{
				CrossPoint2 = new CSurfacePoint;
				CrossPoint2->XCoord = ResultPoint.XCoord;
				CrossPoint2->YCoord = ResultPoint.YCoord;
				CrossPoint2->ZCoord = ResultPoint.ZCoord;
			}
		}
	}
}

bool CPlane::IsPointInLine(int& PointOverlapIndex, CSurfacePoint* LinePt1, CSurfacePoint* LinePt2, CSurfacePoint* SrfCrossResultPoint)
{
	double fBasicL = LinePt1->CalcDistanceToPoint(LinePt2);
	double fLP1ToResult = LinePt1->CalcDistanceToPoint(SrfCrossResultPoint);
	double fLP2ToResult = SrfCrossResultPoint->CalcDistanceToPoint(LinePt2);

	if (fLP1ToResult <= CSurfacePoint::FLOAT_PRECISION)
	{
		PointOverlapIndex = 0;
	}
	else if (fLP2ToResult <= CSurfacePoint::FLOAT_PRECISION)
	{
		PointOverlapIndex = 1;
	}
	else
	{
		PointOverlapIndex = -1;
	}

	double Result = fabs(fBasicL - (fLP1ToResult + fLP2ToResult));
	return (Result <= CSurfacePoint::FLOAT_PRECISION);
}

void CPlane::CalcLineToPlaneIntersactionPoint(bool& bHasCrossPoint, CSurfacePoint* pSrfPt1, CSurfacePoint* pSrfPt2,
	CSurfacePoint* pSrfPt3, CSurfacePoint* pLinePt1, CSurfacePoint* pLinePt2, CSurfacePoint* pResultPt)
{
	ASSERT(pResultPt != NULL);

	double VectorA;
	double VectorB;
	double VectorC;
	double VectorD;

	CalculatePlaneNormalVector(pSrfPt1, pSrfPt2, pSrfPt3, VectorA, VectorB, VectorC, VectorD);

	//Ax + By + Cz + D = 0

	double Dev = (VectorA * (pLinePt2->XCoord - pLinePt1->XCoord) +
		VectorB * (pLinePt2->YCoord - pLinePt1->YCoord) + VectorC * (pLinePt2->ZCoord - pLinePt1->ZCoord));

	bHasCrossPoint = false;

	if (fabs(Dev) > CSurfacePoint::FLOAT_PRECISION)
	{
		double t = (-VectorD - VectorA * pLinePt1->XCoord - VectorB * pLinePt1->YCoord - VectorC * pLinePt1->ZCoord) / Dev;
		pResultPt->XCoord = pLinePt1->XCoord + t * (pLinePt2->XCoord - pLinePt1->XCoord);
		pResultPt->YCoord = pLinePt1->YCoord + t * (pLinePt2->YCoord - pLinePt1->YCoord);
		pResultPt->ZCoord = pLinePt1->ZCoord + t * (pLinePt2->ZCoord - pLinePt1->ZCoord);

		bHasCrossPoint = true;
	}
	//else - The Line between points pLinePt1 and pLinePt2 is paralel of the plane.
}

void CPlane::CalculatePlaneNormalVector(CSurfacePoint* pSrfPt1, CSurfacePoint* pSrfPt2, CSurfacePoint* pSrfPt3, 
	double& dA, double& dB, double& dC, double& dD)
{
	ASSERT(pSrfPt1 != NULL && pSrfPt2 != NULL && pSrfPt3 != NULL);

	//calculate A -> (y2-y1)(z3-z1)-(y3-y1)(z2-z1)
	dA = (pSrfPt2->YCoord - pSrfPt1->YCoord) * (pSrfPt3->ZCoord - pSrfPt1->ZCoord) -
		(pSrfPt3->YCoord - pSrfPt1->YCoord) * (pSrfPt2->ZCoord - pSrfPt1->ZCoord);

	//calculate B -> (Bz-Az)(Cx-Ax)-(Cz-Az)(Bx-Ax)
	dB = (pSrfPt2->ZCoord - pSrfPt1->ZCoord) * (pSrfPt3->XCoord - pSrfPt1->XCoord) -
		(pSrfPt3->ZCoord - pSrfPt1->ZCoord) * (pSrfPt2->XCoord - pSrfPt1->XCoord);

	//calculate C -> (Bx-Ax)(Cy-Ay)-(Cx-Ax)(By-Ay)
	dC = (pSrfPt2->XCoord - pSrfPt1->XCoord) * (pSrfPt3->YCoord - pSrfPt1->YCoord) -
		(pSrfPt3->XCoord - pSrfPt1->XCoord) * (pSrfPt2->YCoord - pSrfPt1->YCoord);

	//calculate D -> -(a*Ax + b*Ay + c*Az)
	dD = -(dA * pSrfPt1->XCoord + dB * pSrfPt1->YCoord + dC * pSrfPt1->ZCoord);
}

bool CPlane::AreTheLinesParallel(CSurfacePoint* pLine1StartPoint, CSurfacePoint* pLine1EndPoint,
	CSurfacePoint* pLine2StartPoint, CSurfacePoint* pLine2EndPoint)
{
	double fXYDen = ((pLine1EndPoint->XCoord - pLine1StartPoint->XCoord) * (pLine2EndPoint->YCoord - pLine2StartPoint->YCoord) -
		(pLine1EndPoint->YCoord - pLine1StartPoint->YCoord) * (pLine2EndPoint->XCoord - pLine2StartPoint->XCoord));

	double fZYDen = ((pLine1EndPoint->ZCoord - pLine1StartPoint->ZCoord) * (pLine2EndPoint->YCoord - pLine2StartPoint->YCoord) -
		(pLine1EndPoint->YCoord - pLine1StartPoint->YCoord) * (pLine2EndPoint->ZCoord - pLine2StartPoint->ZCoord));

	double fXZDen = ((pLine1EndPoint->ZCoord - pLine1StartPoint->ZCoord) * (pLine2EndPoint->XCoord - pLine2StartPoint->XCoord) -
		(pLine1EndPoint->XCoord - pLine1StartPoint->XCoord) * (pLine2EndPoint->ZCoord - pLine2StartPoint->ZCoord));

	return ((abs(fXYDen) < CSurfacePoint::FLOAT_PRECISION) &&
		(abs(fZYDen) < CSurfacePoint::FLOAT_PRECISION) &&
		(abs(fXZDen) < CSurfacePoint::FLOAT_PRECISION));
}