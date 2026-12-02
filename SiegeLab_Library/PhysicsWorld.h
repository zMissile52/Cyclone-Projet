#ifndef SIEGELAB_LIBRARY_PHYSICS_WORLD_H_
#define SIEGELAB_LIBRARY_PHYSICS_WORLD_H_

#include <vector>
#include <cyclone/core.h>
#include <cyclone/body.h>
#include <cyclone/collide_fine.h>

#include "EntityId.h"

enum class ShapeKind {
	kSphere,
	kBox
};

struct PhysicsRegistration
{
	EntityId id{};
	cyclone::RigidBody* bodyptr{ nullptr };
	cyclone::CollisionPrimitive* collideptr{ nullptr };
	ShapeKind kind{};
};

class PhysicsWorld
{
	friend class PhysicsWorldTest;
public:
	void registerSphere(EntityId _id, 
						cyclone::RigidBody& _body, 
						cyclone::CollisionSphere& _sphere);
	void registerBox(EntityId _id, 
					 cyclone::RigidBody& _body, 
					 cyclone::CollisionBox& _box);
	void registerPlane(cyclone::CollisionPlane& _plane);
	void unregisterObject(EntityId _id);
	void step(float _dt);
	void reset();

private:
	
	PhysicsRegistration* m_registrations;
	int m_nbRegister = 0;
	cyclone::CollisionPlane* m_planes;
	int m_nbPlane = 0;
};

#endif