#include "P4S_Scene.h"

#include "Particle.h"

#include "GeneradorMuelle.h"
#include "GeneradorGravedad.h"
#include "GenMuelleAnclado.h"
#include "GenGomaElastica.h"
#include "GenFlotacion.h"

void P4S_Scene::init()
{

	//Gravedad
	GeneradorGravedad* gravGen = new GeneradorGravedad(Vector3{ 0,-9.8,0 });
	
	//Partícula unida a un punto estático
	Particle* pAnclada = new Particle(Vector3D{ -10,25,0 }, Vector3D{ 0,0,0 }, Vector3D{ 0,0,0 }, 1, 100, Particle::ESFERA, 1, Vector4{ 255.0f,0.0f,0.0f,255.0f }, false);
	GenMuelleAnclado* m3 = new GenMuelleAnclado(1, 10, { -10 , 30 , 0 });
	pAnclada ->addForceGen(gravGen);
	pAnclada->addForceGen(m3);

	_particulasP4.push_back(pAnclada);

	//2 particulas unidas por un muelle
	Particle* pMuelle1 = new Particle(Vector3D{ 20,25,0 }, Vector3D{ 0,0,0 }, Vector3D{ 0,0,0 }, 10 , 100 , Particle::ESFERA , 1 , Vector4{255.0f,0.0f,0.0f,255.0f} , false);
	Particle* pMuelle2 = new Particle(Vector3D{ 0,25,0 }, Vector3D{ 0,0,0 }, Vector3D{ 0,0,0 }, 10 , 100 , Particle::ESFERA , 1 , Vector4{255.0f,0.0f,0.0f,255.0f} , false);
	GeneradorMuelle* m2 = new GeneradorMuelle(1, 10 , pMuelle1);
	GeneradorMuelle* m1 = new GeneradorMuelle(1, 10	, pMuelle2);

	pMuelle1->addForceGen(gravGen);
	pMuelle1->addForceGen(m1);
	pMuelle2->addForceGen(gravGen);
	pMuelle2->addForceGen(m2);

	_particulasP4.push_back(pMuelle1);
	_particulasP4.push_back(pMuelle2);

	//2 Particulas unidas por una goma elástica

	Particle* pGoma1 = new Particle(Vector3D{ 30 , 25 , 0 }, Vector3{ 0,0,0 }, Vector3D{ 0,0,0 }, 5, 100, Particle::ESFERA, 1, Vector4{ 255.0f,0.0f,0.0f,255.0f }, false);
	Particle* pGoma2 = new Particle(Vector3D{ 46 , 25 , 0 }, Vector3{ 0,0,0 }, Vector3D{ 0,0,0 }, 5, 100, Particle::ESFERA, 1, Vector4{ 255.0f,0.0f,0.0f,255.0f }, false);
	GenGomaElastica* goma1 = new GenGomaElastica(1, 15, pGoma2);
	GenGomaElastica* goma2 = new GenGomaElastica(1, 15, pGoma1);

	pGoma1->addForceGen(goma1);
	pGoma2->addForceGen(goma2);

	_particulasP4.push_back(pGoma1);
	_particulasP4.push_back(pGoma2);

	//Flotacion

	Particle* pFlotacion = new Particle(Vector3D{ 60 , 10 ,0 }, { 0,0,0 }, { 0,0,0 }, 100, 100, Particle::CUBO, 5, { 1,1,1,1 }, false);
	GenFlotacion* f = new GenFlotacion(10, 100, 10);

	pFlotacion->addForceGen(gravGen);
	pFlotacion->addForceGen(f);
	
	_particulasP4.push_back(pFlotacion);

	 
}

void P4S_Scene::update(double dt)
{

	for (auto p : _particulasP4)
		p->calculateForces(dt);

	for (auto p : _particulasP4)
	{
		p->update(dt);
		p->integrateVerlet(dt);
	}

}

void P4S_Scene::keyPress(unsigned char key, const physx::PxTransform& camera)
{
}

void P4S_Scene::cleanup()
{
	for (auto p : _particulasP4)
		if (p) delete p;
}
