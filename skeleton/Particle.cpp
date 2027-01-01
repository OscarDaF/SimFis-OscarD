#include "Particle.h"
#include "GeneradorGravedad.h"
#include <algorithm>
Particle::Particle() : _pose({0,0,0}) , _vel({0,0,0}) , initialCalc(true) , _gravedad({0,0,0})
{
	_ac = { 0.0f,.0f,.0f };
	damping = .98f;
	renderItem = new RenderItem(CreateShape(physx::PxSphereGeometry(1.0f)), &_pose, Vector4(.0f, 1.0f, .0f, 1.0f));

}

Particle::Particle(Vector3D Pos, Vector3D vel , Vector3D grav , float tVida) : 
	_vel(vel) , initialCalc(true) , _gravedad(grav) , _tVida(tVida) , _tVidaAct(tVida)
{
	_pose = physx::PxTransform(Pos);
	_ac = { 0.0f,.0f,.0f };
	damping = .98f;
	renderItem = new RenderItem(CreateShape(physx::PxSphereGeometry(1.0f)) , &_pose, Vector4(.0f , 1.0f , .0f , 1.0f));
}

Particle::Particle(Vector3D Pos, Vector3D vel, Vector3D grav , float mass, float tVida, FORMA shape , float size , Vector4 color , bool redSize = false)
	: _vel(vel), initialCalc(true), _gravedad(grav), _tVida(tVida) , _m (mass), _shape(shape), _scale({size , size , size}), _color(color), _tVidaAct(tVida), _canReduceSize(redSize)
{
	_pose = physx::PxTransform(Pos);
	_ac = { 0.0f,.0f,.0f };
	damping = .98f;

	if (_m != 0)
		_w = 1 / _m;
	else _w = 100000;
	buildShape(_scale);
}

Particle::Particle(Vector3D Pos, Vector3D vel, Vector3D grav, float mass, float tVida, FORMA shape, Vector3D scale, Vector4 color, bool redSize)
	: _vel(vel), initialCalc(true), _gravedad(grav), _tVida(tVida), _m(mass), _shape(shape), _scale(scale), _color(color), _tVidaAct(tVida), _canReduceSize(redSize)

{
	_pose = physx::PxTransform(Pos);
	_ac = { 0.0f,.0f,.0f };
	damping = .98f;

	if (_m != 0)
		_w = 1 / _m;
	else _w = 100000;
	buildShape(_scale);
}


Particle::~Particle()
{
	if (renderItem != nullptr)
	{
		renderItem->shape->release();
		renderItem->release();
		renderItem = nullptr;
	}
}

void Particle::integrateEuler(double t)
{
	physx::PxTransform previousP = _pose;
	_pose.p = previousP.p + (_vel * t);
	Vector3 previousV = _vel;
	_vel = previousV + (_ac * t);
	_vel = _vel * pow(damping, t);
}

void Particle::integrateSemiImplicitEuler(double t)
{
	_vel = _vel + (_ac*t);
	_vel = _vel * pow(damping , t);
	_pose.p = _pose.p + (_vel * t);
}

void Particle::integrateVerlet(double t)
{
	if (initialCalc)
	{
		initialCalc = false;
		lastPoseVerlet = _pose;
		integrateSemiImplicitEuler(t);
	}
	else
	{
		physx::PxTransform previousP = _pose;
		_pose.p = 2 * previousP.p - lastPoseVerlet.p + (_ac * (t * t));
		lastPoseVerlet = previousP;
	}
}

void Particle::update(float dt)
{
	if (_canReduceSize) resize();
	_tVidaAct -= dt;
}

void Particle::calculateForces(float dt)
{
	_acumuladorF = { 0,0,0 };
	for (auto force : _FuerzasAplicadas)
	{
		if (force->getActive())
		{
			_acumuladorF += force->calculateForce(this , dt);
		}
	}
	recalculateAC();
}

void Particle::recalculateAC()
{
	_ac = { 0,0,0 };
	_ac += _acumuladorF * _w;
}

void Particle::resize()
{
	if (_tVidaAct > 0)
	{
		renderItem->release();
		Vector3D nScale = (_scale * _tVidaAct) * (1 / _tVida);
		buildShape(nScale);
	}
}

void Particle::buildShape(Vector3D scale)
{

	physx::PxShape* partShape;
	switch (_shape)
	{
	case Particle::ESFERA:
		partShape = CreateShape(physx::PxSphereGeometry(scale.x));
		break;
	case Particle::CUBO:
		partShape = CreateShape(physx::PxBoxGeometry(scale));
		break;
	case Particle::CAPSULE:
		partShape = CreateShape(physx::PxCapsuleGeometry(scale.x, scale.y));
	default:
		break;
	}
	Vector4 coloractual;
	if (_color != _secColor)
	{
		float alpha = _tVidaAct / _tVida;

		if (alpha < 0.0f) alpha = 0.0f;
		if (alpha > 1.0f) alpha = 1.0f;

		coloractual = _secColor + (_color - _secColor) * alpha;
	}
	else coloractual = _color;

	renderItem = new RenderItem(partShape, &_pose, coloractual);
}
