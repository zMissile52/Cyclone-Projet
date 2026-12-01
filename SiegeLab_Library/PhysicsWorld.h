#ifndef SIEGELAB_LIBRARY_PHYSICS_WORLD_H
#define SIEGELAB_LIBRARY_PHYSICS_WORLD_H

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
	std::vector<PhysicsRegistration> m_registrations;
	std::vector < cyclone::CollisionPlane > m_planes;

	void IntegrateBodies(double _dt);
	void UpdateColliders();
	void DetectAllContacts();
	void ResolveContacts();
	void RefreshTransforms();
};

#endif