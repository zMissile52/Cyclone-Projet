#include "raylib.h"
#include "TrajectoryPredictor.h"

TrajectoryResult TrajectoryPredictor::PredictUntilFirstContact(
	const ShotSettings& _settings,
	const cyclone::CollisionBox* _boxes,
	const cyclone::CollisionPlane* _planes,
	int _box_count,
	int _max_steps,
	float _dt) const
{
	TrajectoryResult result{};
	if (_dt <= 0.0f || _max_steps <= 0)
	{
		return result;
	}
	GhostBody ghost{};
	InitGhost(ghost, _settings);
	result.points[result.point_count++] = ghost.body.getPosition();
	for (int step = 0; step < _max_steps; ++step)
	{
		if (!StepGhost(ghost, _dt, result))
		{
			break;
		}
		if (CheckStepHit(ghost, _planes, _boxes, _box_count, result.hit_point))
		{
			result.hit_detected = true;
			break;
		}
	}
	return result;
	
}

void TrajectoryPredictor::DrawTrajectory(const TrajectoryResult& _trajectory) const
{
	for (int i = 0; i + 1 < _trajectory.point_count; ++i)
	{
		const cyclone::Vector3& a = _trajectory.points[i];
		const cyclone::Vector3& b = _trajectory.points[i + 1];
		const Vector3 start{
			static_cast<float>(a.x),
			static_cast<float>(a.y),
			static_cast<float>(a.z) };
		const Vector3 end{
			static_cast<float>(b.x),
			static_cast<float>(b.y),
			static_cast<float>(b.z) };
		DrawLine3D(start, end, ORANGE);
	}
}

bool TrajectoryPredictor::StepGhost(GhostBody& _ghost, 
									float _dt, 
									TrajectoryResult& _result) const
{
	if (_result.point_count >= TrajectoryResult::kMaxPoints)
	{
		return false;
	}
	_ghost.body.integrate(static_cast<cyclone::real>(_dt));
	_ghost.body.calculateDerivedData();
	_ghost.sphere.calculateInternals();
	_result.points[_result.point_count] = _ghost.body.getPosition();
	++_result.point_count;
	return true;
}

bool TrajectoryPredictor::CheckStepHit(GhostBody& _ghost, 
									   const cyclone::CollisionPlane* _planes, 
									   const cyclone::CollisionBox* _boxes, 
	                                   int _box_count, cyclone::Vector3& _hit_point) const
{
	cyclone::Contact contact{};
	cyclone::CollisionData data{};
	data.contactArray = &contact;
	data.reset(1);
	data.tolerance = static_cast<cyclone::real>(0.01);
	for (int i = 0; i < _box_count && data.hasMoreContacts(); ++i)
	{
		cyclone::CollisionDetector::boxAndSphere(_boxes[i], _ghost.sphere, &data);
	}
	if (_planes != nullptr && data.hasMoreContacts())
	{
		cyclone::CollisionDetector::sphereAndTruePlane(
			_ghost.sphere, *_planes, &data);
	}
	if (data.contactCount > 0)
	{
		_hit_point = contact.contactPoint;
		return true;
	}
	return false;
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
	_ghost.body.setAcceleration(cyclone::Vector3(0.0f, -9.81f, 0.0f));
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
