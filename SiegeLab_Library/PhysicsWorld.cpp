#include "PhysicsWorld.h"

void PhysicsWorld::registerSphere(EntityId _id,
	cyclone::RigidBody& _body,
	cyclone::CollisionSphere& _sphere)
{
	PhysicsRegistration registration;
	registration.id = _id;
	registration.bodyptr = &_body;
	registration.collideptr = &_sphere;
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
	cyclone::RigidBody& _body,
	cyclone::CollisionBox& _box)
{
	PhysicsRegistration registration;
	registration.id = _id;
	registration.bodyptr = &_body;
	registration.collideptr = &_box;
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
	for (int i = 0; i < m_registrations.size(); i++) {
		
		if(m_registrations[i].bodyptr->getInverseMass() > 0)
			m_registrations[i].bodyptr->integrate(_dt);
		
	}
}

void PhysicsWorld::reset()
{
	//TODO
}