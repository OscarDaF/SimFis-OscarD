#include "TorbellinoSR.h"

TorbellinoSR::TorbellinoSR(Vector3 centro, float intensidad)
{
	_centro = centro;
	_intensidad = intensidad;
}

void TorbellinoSR::updateForce(SolidoRigido* solido)
{
	// TODO Actividad 1/2.
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	Vector3 pos = d->getGlobalPose().p;

	float vX = -(pos.z - _centro.z);
	float vY = 50 - (pos.y - _centro.y);
	float vZ = pos.x - _centro.x;


	Vector3 vientoPos(vX, vY, vZ);


	d->addForce((vientoPos - d->getLinearVelocity()) * _intensidad);
}
