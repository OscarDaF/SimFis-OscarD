#pragma once

#include "GeneradorMuelle.h"

class GenGomaElastica : public GeneradorMuelle
{
public:
	GenGomaElastica(double k, double rL, Particle* othr) : GeneradorMuelle(k, rL, othr) {};
	Vector3D calculateForce(Particle* p, float dt) override;

};

