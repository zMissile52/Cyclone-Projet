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
	cyclone::RigidBody* body_ptr{ nullptr };
	cyclone::CollisionPrimitive* collide_ptr{ nullptr };
	ShapeKind kind{};
};

class PhysicsWorld
{
	friend class PhysicsWorldTest;
public:
	PhysicsWorld();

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

	static constexpr unsigned kMaxContacts = 256;

	cyclone::Contact m_contacts[kMaxContacts];
	cyclone::CollisionData m_collisionData;
	cyclone::ContactResolver m_resolver;
};

#endif