#include "pch.h"
#include "Cube.h"

CCube::CCube()
{
}

CCube::~CCube()
{
	ReleasePoints();
}

int CCube::GetNumberPoints()
{
	return cubePoints.GetCount();
}

void CCube::CalculatePoints(double cubeSize, int numberOfPoints)
{
	if (cubeSize > 0 && numberOfPoints > 0)
	{
		CubeSize = cubeSize;
		ReleasePoints();
		double pointsPerSquare = numberOfPoints / 6.0;
		double numPointsPerRow = sqrt(pointsPerSquare);
		double step = cubeSize / numPointsPerRow;

		CalculateTopPoints(cubeSize, step);
		CalculateBottomPoints(cubeSize, step);

		CalculateFrontPoints(cubeSize, step);
		CalculateBackPoints(cubeSize, step);

		CalculateRightPoints(cubeSize, step);
		CalculateLeftPoints(cubeSize, step);
	}
}

void CCube::ReleasePoints()
{
	int size = cubePoints.GetCount();
	for (int q = 0; q < size; q++)
	{
		CSurfacePoint* srfPoint = (CSurfacePoint*)cubePoints.GetAt(q);
		delete srfPoint;
		srfPoint = NULL;
	}
	cubePoints.RemoveAll();
}

CSurfacePoint* CCube::GetPointByIndex(int Index)
{
	return (CSurfacePoint*)cubePoints.GetAt(Index);
}

void CCube::CalculateTopPoints(double cubeSize, double step)
{
	double xPosition = step;
	double zPosition = step;
	while (zPosition < cubeSize)
	{
		while (xPosition < cubeSize)
		{
			CSurfacePoint* srfPoint = new CSurfacePoint;
			srfPoint->XCoord = xPosition;
			srfPoint->YCoord = cubeSize;
			srfPoint->ZCoord = zPosition;
			cubePoints.Add(srfPoint);
			top.cubePlanePoints.Add(srfPoint);
			xPosition = xPosition + step;
		}
		xPosition = step;
		zPosition = zPosition + step;
	}
}

void CCube::CalculateBottomPoints(double cubeSize, double step)
{
	double xPosition = step;
	double zPosition = step;
	while (zPosition < cubeSize)
	{
		while (xPosition < cubeSize)
		{
			CSurfacePoint* srfPoint = new CSurfacePoint;
			srfPoint->XCoord = xPosition;
			srfPoint->YCoord = 0.0;
			srfPoint->ZCoord = zPosition;
			cubePoints.Add(srfPoint);
			bottom.cubePlanePoints.Add(srfPoint);
			xPosition = xPosition + step;
			if (xPosition > cubeSize)
			{
				srfPoint->XCoord = cubeSize - step;
			}
			if (zPosition > cubeSize - step)
			{
				((CSurfacePoint*)cubePoints[cubePoints.GetCount() - 1])->YCoord = cubeSize - step;
			}
		}
		xPosition = step;
		zPosition = zPosition + step;
	}
}

void CCube::CalculateFrontPoints(double cubeSize, double step)
{
	double xPosition = 0.0;
	double yPosition = 0.0;
	while (yPosition < cubeSize + step)
	{
		while (xPosition < cubeSize + step)
		{
			CSurfacePoint* srfPoint = new CSurfacePoint;
			srfPoint->XCoord = xPosition;
			srfPoint->YCoord = yPosition;
			srfPoint->ZCoord = cubeSize;
			cubePoints.Add(srfPoint);
			front.cubePlanePoints.Add(srfPoint);
			xPosition = xPosition + step;
			if (xPosition > cubeSize + step)
			{
				srfPoint->XCoord = cubeSize;
			}
			if (yPosition > cubeSize)
			{
				((CSurfacePoint*)cubePoints[cubePoints.GetCount() - 1])->YCoord = cubeSize;
			}
		}
		xPosition = 0.0;
		yPosition = yPosition + step;
	}
}

void CCube::CalculateBackPoints(double cubeSize, double step)
{
	double xPosition = 0.0;
	double yPosition = 0.0;
	while (yPosition < cubeSize + step)
	{
		while (xPosition < cubeSize + step)
		{
			CSurfacePoint* srfPoint = new CSurfacePoint;
			srfPoint->XCoord = xPosition;
			srfPoint->YCoord = yPosition;
			srfPoint->ZCoord = 0.0;
			cubePoints.Add(srfPoint);
			back.cubePlanePoints.Add(srfPoint);
			xPosition = xPosition + step;
			if (xPosition > cubeSize + step)
			{
				srfPoint->XCoord = cubeSize;
			}
			if (yPosition > cubeSize)
			{
				((CSurfacePoint*)cubePoints[cubePoints.GetCount() - 1])->YCoord = cubeSize;
			}
		}
		xPosition = 0.0;
		yPosition = yPosition + step;
	}
}

void CCube::CalculateRightPoints(double cubeSize, double step)
{
	double yPosition = 0.0;
	double zPosition = step;
	while (zPosition < cubeSize + step)
	{
		while (yPosition < cubeSize)
		{
			CSurfacePoint* srfPoint = new CSurfacePoint;
			srfPoint->XCoord = cubeSize;
			srfPoint->YCoord = yPosition;
			srfPoint->ZCoord = zPosition;
			cubePoints.Add(srfPoint);
			right.cubePlanePoints.Add(srfPoint);
			yPosition = yPosition + step;
			if (yPosition > cubeSize + step)
			{
				srfPoint->YCoord = cubeSize;
			}
			if (zPosition > cubeSize - step)
			{
				((CSurfacePoint*)cubePoints[cubePoints.GetCount() - 1])->ZCoord = cubeSize - step;
			}
		}
		yPosition = 0.0;
		zPosition = zPosition + step;
	}
}

void CCube::CalculateLeftPoints(double cubeSize, double step)
{
	double yPosition = 0.0;
	double zPosition = step;
	while (zPosition < cubeSize + step)
	{
		while (yPosition < cubeSize)
		{
			CSurfacePoint* srfPoint = new CSurfacePoint;
			srfPoint->XCoord = 0.0;
			srfPoint->YCoord = yPosition;
			srfPoint->ZCoord = zPosition;
			cubePoints.Add(srfPoint);
			left.cubePlanePoints.Add(srfPoint);
			yPosition = yPosition + step;
			if (yPosition > cubeSize + step)
			{
				srfPoint->YCoord = cubeSize;
			}
			if (zPosition > cubeSize - step)
			{
				((CSurfacePoint*)cubePoints[cubePoints.GetCount() - 1])->ZCoord = cubeSize - step;
			}
		}
		yPosition = 0.0;
		zPosition = zPosition + step;
	}
}