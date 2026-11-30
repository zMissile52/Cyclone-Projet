#pragma once
#include "EntityId.h"
#include <cyclone/core.h>
struct ContactSnapshot {
	EntityId a;
	EntityId b;
	cyclone::Vector3 point;
	cyclone::Vector3 normal;
	cyclone::real closingSpeed;
};

class PhysicsWorld
{
public:
	void registerSphere(EntityId _id);
	void registerBox(EntityId _id);
	void registerPlane();
	void unregisterObject();

	void step(float dt);
	void reset();


};

