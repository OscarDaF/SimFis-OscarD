#include "VientoSR.h"

VientoSR::VientoSR(Vector3 vel , float k)
{
	_vel = vel;
	_k = k;
}

void VientoSR::updateForce(SolidoRigido* solido)
{
	// TODO Actividad 1/2.

	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	d->addForce((_vel - d->getLinearVelocity()) * _k);
}
