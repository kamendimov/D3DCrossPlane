#include "pch.h"
#include "Straight3DLine.h"

CStraight3DLine::CStraight3DLine()
{

}

CStraight3DLine::~CStraight3DLine()
{

}

double CStraight3DLine::CalculateLenght()
{
	return P1.CalcDistanceToPoint(&P2);
}