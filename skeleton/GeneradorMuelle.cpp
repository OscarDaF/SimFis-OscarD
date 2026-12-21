#include "GeneradorMuelle.h"
#include "Particle.h"

Vector3D GeneradorMuelle::calculateForce(Particle* p, float dt)
{

	Vector3D relative_pos_vector = _other->getPos() - p->getPos();

	Vector3D force;

	const float l = relative_pos_vector.magnitude();
	const float deltax = l - _resLengt;

	force = relative_pos_vector * deltax * _k;

	return force;
}

void GeneradorMuelle::update(float dt)
{
	GeneradorFuerza::update(dt);
}

GeneradorMuelle::~GeneradorMuelle()
{
	_other = nullptr;
}
