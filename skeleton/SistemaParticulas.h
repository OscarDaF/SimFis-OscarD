#pragma once

#include <vector>
#include <unordered_map>

#include "Vector3D.h"

#include "Particle.h"
#include "GeneradorFuerza.h"

#include "Emisor.h"

class SistemaParticulas
{
private:
	Vector3D pos;
	std::vector<Particle*> _particulas;
	std::vector<Emisor*> _emisores;
	std::vector<GeneradorFuerza*> _genFuersas;

	bool generate;
public:

	SistemaParticulas();
	~SistemaParticulas();

	void attachGenerador(GeneradorFuerza* generador);
	void attachEmisor(Emisor* copiaEmisor);
	void update(float dt);
	void switcGenerator();

	void keyPress(unsigned char key, const physx::PxTransform& camera) {
		if (key == 'o')
		{
			switcGenerator();
		}
		for (auto gen : _genFuersas)
			gen->keyPress(key, camera);
		for (auto em : _emisores)
			em->keyPress(key, camera);
	}
};

