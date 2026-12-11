#include "GeneradorExplosion.h"
#include "Particle.h"
#include <cmath>
Vector3D GeneradorExplosion::calculateForce(Particle* p , float dt)
{
    Vector3D vCentroPos = p->getPos() - _center;
    float m = vCentroPos.magnitude();
    if (m < _radioExplosion)
    {
        return vCentroPos * (_K / (m * m)) * std::exp(-_tExplosion / _cteTE);
    }
    else
    {
        return { 0,0,0 };
    }
}

void GeneradorExplosion::update(float dt)
{
    _tExplosion += dt;
    GeneradorFuerza::update(dt);
}
