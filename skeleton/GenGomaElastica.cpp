#include "GenGomaElastica.h"
#include "Particle.h"

Vector3D GenGomaElastica::calculateForce(Particle* p, float dt)
{
	Vector3D relative_pos_vector = _other->getPos() - p->getPos();

	Vector3D force;

	const float l = relative_pos_vector.magnitude();
	if (l > _resLengt)
	{
		const float deltax = l - _resLengt;

		force = relative_pos_vector * deltax * _k;

		return force;

	}
	else return Vector3D{ 0,0,0 };
}
