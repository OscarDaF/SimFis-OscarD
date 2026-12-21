#pragma once

#include "GeneradorMuelle.h"

class GenMuelleAnclado : public GeneradorMuelle
{
public:
	GenMuelleAnclado(double k, double rest, Vector3D anchorPos);
	~GenMuelleAnclado();
};
