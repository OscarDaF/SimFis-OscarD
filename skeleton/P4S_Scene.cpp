#include "P4S_Scene.h"

#include "Particle.h"

#include "GeneradorMuelle.h"
#include "GeneradorGravedad.h"


void P4S_Scene::init()
{
	p = new Particle(Vector3D{ 0,10,0 }, Vector3D{ 0,0,0 }, Vector3D{ 0,0,0 }, 10 , 100 , Particle::ESFERA , 1 , Vector4{255.0f,0.0f,0.0f,255.0f} , false);
	GeneradorGravedad* gravGen = new GeneradorGravedad(Vector3{ 0,-9.8,0 });
	GeneradorMuelle* muelle = new GeneradorMuelle(10, 20, new Particle(Vector3D{ 0,20,0 }, { 0,0,0 }, { 0,0,0 }, 100));
	p->addForceGen(gravGen);

	p->addForceGen(muelle);
}

void P4S_Scene::update(double dt)
{
	p->integrateVerlet(dt);
	p->update(dt);
}

void P4S_Scene::keyPress(unsigned char key, const physx::PxTransform& camera)
{
}

void P4S_Scene::cleanup()
{
	delete sist;
	delete p;
}
