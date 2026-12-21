#include "P4S_Scene.h"

#include "Particle.h"

#include "GeneradorMuelle.h"
#include "GeneradorGravedad.h"
#include "GenMuelleAnclado.h"


void P4S_Scene::init()
{
	p1 = new Particle(Vector3D{ 10,25,0 }, Vector3D{ 0,0,0 }, Vector3D{ 0,0,0 }, 1 , 100 , Particle::ESFERA , 1 , Vector4{255.0f,0.0f,0.0f,255.0f} , false);
	p2 = new Particle(Vector3D{ 0,10,0 }, Vector3D{ 0,0,0 }, Vector3D{ 0,0,0 }, 2 , 100 , Particle::ESFERA , 1 , Vector4{255.0f,0.0f,0.0f,255.0f} , false);
	GeneradorGravedad* gravGen = new GeneradorGravedad(Vector3{ 0,-9.8,0 });
	GeneradorMuelle* m2 = new GeneradorMuelle(1, 10 , p1);
	GeneradorMuelle* m1 = new GeneradorMuelle(1, 10	, p2);

	p1->addForceGen(gravGen);
	p1->addForceGen(m1);
	p2->addForceGen(gravGen);
	p2->addForceGen(m2);


	p3 = new Particle(Vector3D{ -10,25,0 }, Vector3D{ 0,0,0 }, Vector3D{ 0,0,0 }, 1, 100, Particle::ESFERA, 1, Vector4{ 255.0f,0.0f,0.0f,255.0f }, false);
	GenMuelleAnclado* m3 = new GenMuelleAnclado(1, 10, { -10 , 30 , 0 });
	p3->addForceGen(gravGen);
	p3->addForceGen(m3);

}

void P4S_Scene::update(double dt)
{
	p1->integrateVerlet(dt);
	p2->integrateVerlet(dt);
	p3->integrateVerlet(dt);
}

void P4S_Scene::keyPress(unsigned char key, const physx::PxTransform& camera)
{
}

void P4S_Scene::cleanup()
{
	delete p1;
	delete p2;
}
