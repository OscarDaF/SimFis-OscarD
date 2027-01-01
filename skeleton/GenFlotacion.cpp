#include "GenFlotacion.h"
#include "Particle.h"
GenFlotacion::GenFlotacion(float h, float vol, float dens) : _h(h), _vol(vol), _densidad(dens) 
{

}

Vector3D GenFlotacion::calculateForce(Particle* p, float dt)
{
    float hPart = p->getPos().y;
    float h0 = superficieLiquido->getPos().y;

    Vector3D f = { 0,0,0 };
    float inmersed = 0.0f;

    if (hPart - h0 > _h * 0.5)
    {
        inmersed = 0.0f;
    }
    else if (h0 - hPart > _h * 0.5)
    {
        inmersed = 1;
    }
    else
    {
        inmersed = (h0 - hPart) / _h * 0.5;
    }

    f.y = _densidad * _vol * inmersed * _g;
    return f;

}
