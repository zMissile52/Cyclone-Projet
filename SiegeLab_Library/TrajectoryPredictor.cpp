#include "TrajectoryPredictor.h"

TrajectoryResult TrajectoryPredictor::predictUntilFirstContact(
	const ShotSettings& _settings, 
	const cyclone::CollisionBox* _boxes, 
	const cyclone::CollisionPlane* _planes, 
	int _box_count, int _max_steps, float _dt) const
{
	TrajectoryResult result{};
	if (_dt <= 0.0f || _max_steps <= 0)
	{
		return result;
	}

	
}

void TrajectoryPredictor::InitGhost(GhostBody& _ghost, 
									const ShotSettings& _settings) const
{
	const bool is_heavy =
		(_settings.projectile_kind == ProjectileKind::kHeavy);
	const cyclone::real radius =
		is_heavy ? static_cast<cyclone::real>(0.36)
				 : static_cast<cyclone::real>(0.28);
	const cyclone::real mass =
		is_heavy ? static_cast<cyclone::real>(2.0)
				 : static_cast<cyclone::real>(1.0);
	_ghost.body.setMass(mass);
	_ghost.body.setPosition(_settings.origin);
	cyclone::Vector3 dir = _settings.direction;
	if (dir.squareMagnitude() > 0.0f) dir.normalise();

	_ghost.body.setVelocity(dir * _settings.speed);
	_ghost.body.setAcceleration(cyclone::Vector3(0.0f, 9.81f, 0.0f));
	_ghost.body.setDamping(1.0f, 1.0f);
	InitGhostSphere(_ghost, radius);
	
}

void TrajectoryPredictor::InitGhostSphere(GhostBody& _ghost, cyclone::real _radius) const
{
	_ghost.body.setCanSleep(false);
	_ghost.body.setAwake(true);
	_ghost.body.clearAccumulators();
	_ghost.body.calculateDerivedData();
	_ghost.sphere.body = &_ghost.body;
	_ghost.sphere.radius = _radius;
	_ghost.sphere.calculateInternals();
}
