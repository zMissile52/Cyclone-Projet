#include "PhysicsWorld.h"
#include <functional>

void PhysicsWorld::registerSphere(EntityId _id,
	cyclone::RigidBody* _body,
	cyclone::CollisionSphere* _sphere)
{
	PhysicsRegistration registration;
	registration.id = _id;
	registration.bodyptr = _body;
	registration.collideptr = _sphere;
	registration.kind = ShapeKind::kSphere;

	for (PhysicsRegistration& item : m_registrations)
	{
		if (item.id == registration.id)
		{
			item = registration;
			return;
		}
	}
	m_registrations.push_back(registration);
}

void PhysicsWorld::registerBox(EntityId _id,
	cyclone::RigidBody* _body,
	cyclone::CollisionBox* _box)
{
	PhysicsRegistration registration;
	registration.id = _id;
	registration.bodyptr = _body;
	registration.collideptr = _box;
	registration.kind = ShapeKind::kBox;

	for (PhysicsRegistration& item : m_registrations)
	{
		if (item.id == registration.id)
		{
			item = registration;
			return;
		}
	}
	m_registrations.push_back(registration);
}

void PhysicsWorld::registerPlane(cyclone::CollisionPlane& _plane)
{
	m_planes.push_back(_plane);
}

void PhysicsWorld::unregisterObject(EntityId _id)
{
	for (int index = 0; index < m_registrations.size(); ++index)
	{
		if (m_registrations[index].id == _id)
		{
			m_registrations.erase(
				m_registrations.begin() +
				index);
			break;
		}
	}
}

void PhysicsWorld::step(float _dt)
{
	fillCollisionList();
	for (int i = 0; i < m_registrations.size(); i++) {
		
		if (m_registrations[i].bodyptr->getInverseMass() > 0) {
			m_registrations[i].bodyptr->integrate(_dt);
			for (int j = i; j < m_registrations.size(); j++) {
				if (j == i) continue;
				cyclone::CollisionData* data;
				int kind_a = (int)m_registrations[i].kind;
				int kind_b = (int)m_registrations[j].kind;

				cyclone::CollisionPrimitive* collide_a = m_registrations[i].collideptr;
				cyclone::CollisionPrimitive* collide_b = m_registrations[j].collideptr;

				m_collision_list[kind_a][kind_b](collide_a, collide_b, data);
				
			}
		}
			
	}
	
	
	//cyclone::ContactResolver contactResolver;
}

void PhysicsWorld::reset()
{
	//TODO
}

void PhysicsWorld::fillCollisionList()
{
	using namespace cyclone;

	registerCollisionType<CollisionBox, CollisionSphere,
		CollisionDetector::boxAndSphere>(ShapeKind::kBox, ShapeKind::kSphere);
	
	registerCollisionType<CollisionSphere, CollisionSphere,
		CollisionDetector::sphereAndSphere>(ShapeKind::kSphere, ShapeKind::kSphere);
	
	registerCollisionType<CollisionBox, CollisionBox,
		CollisionDetector::boxAndBox>(ShapeKind::kBox, ShapeKind::kBox);

	registerCollisionType<CollisionBox, CollisionPlane,
		CollisionDetector::boxAndHalfSpace>(ShapeKind::kBox, ShapeKind::kPlane);

}
