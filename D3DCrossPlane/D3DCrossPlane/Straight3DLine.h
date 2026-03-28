#pragma once

#include "SurfacePoint.h"

class CStraight3DLine
{
public:
	CStraight3DLine();
	~CStraight3DLine();
	double CalculateLenght();
public:
	CSurfacePoint P1;
	CSurfacePoint P2;
};