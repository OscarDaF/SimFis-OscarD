#pragma once
#include "GeneradorFuerza.h"

class GeneradorMuelle : public GeneradorFuerza
{
protected:

	double _k;
	double _resLengt;
	Particle* _other;

public:
	GeneradorMuelle(double k, double rL, Particle* othr) : GeneradorFuerza(), _k(k), _resLengt(rL), _other(othr) {};

	Vector3D calculateForce(Particle* p, float dt) override;
	void update(float dt) override;
	inline void setK(double k) { _k = k; }
	virtual ~GeneradorMuelle();

};

