#pragma once

#include "Scene.h"
#include "SistemaParticulas.h"

class P4S_Scene : public Scene {
public:
    explicit P4S_Scene(std::string name) : Scene(std::move(name)) {}

    void init() override;

    void update(double dt) override;

    void keyPress(unsigned char key, const physx::PxTransform& camera) override;

    void cleanup() override;

private:

    SistemaParticulas* sist;
    Particle* p;
};

