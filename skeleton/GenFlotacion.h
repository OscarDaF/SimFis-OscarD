#pragma once

#include "GeneradorFuerza.h"

class GenFlotacion : public GeneradorFuerza
{

protected:
	float _h;
	float _vol;
	float _densidad;
	float _g = 9.8f;

	Particle* superficieLiquido;

public:
	GenFlotacion(float h, float vol, float dens);
	Vector3D calculateForce(Particle* p , float dt) override;
	~GenFlotacion()
	{
		delete superficieLiquido;
	}
};

