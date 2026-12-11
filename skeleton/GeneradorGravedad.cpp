#include "GeneradorGravedad.h"
#include "Particle.h"

Vector3D GeneradorGravedad::calculateForce(Particle* p, float dt)
{
	return _gravedad * p->getMass();
}
