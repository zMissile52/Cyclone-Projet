#pragma once
#include "EntityId.h"
#include "GameEntity.h"
#include <cyclone/collide_fine.h>
class PhysicsRegistration
{
	EntityId id;
	cyclone::RigidBody* bodyptr;
	cyclone::CollisionPrimitive* collideptr;
	// TODO ShapeKind ?
};

