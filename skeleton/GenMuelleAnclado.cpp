#include "GenMuelleAnclado.h"
#include "Particle.h"
GenMuelleAnclado::GenMuelleAnclado(double k, double rest, Vector3D anchorPos) : GeneradorMuelle( k , rest , nullptr)
{
	_other = new Particle(anchorPos, { 0,0,0 }, { 0,0,0 }, 1, 10, Particle::CUBO, 1, { 1,0,0,255.0f }, false);
}

GenMuelleAnclado::~GenMuelleAnclado()
{
}
