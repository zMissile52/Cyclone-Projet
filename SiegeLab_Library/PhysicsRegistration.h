#pragma once
#include "EntityId.h"
#include "GameEntity.h"
#include <cyclone/collide_fine.h>

enum ShapeKind {
	SPHERE,
	BOX
};

class PhysicsRegistration
{
	EntityId id;
	cyclone::RigidBody* bodyptr;
	cyclone::CollisionPrimitive* collideptr;
	ShapeKind shape;
};

