#include "PhysicsWorld.h"

PhysicsWorld::PhysicsWorld()
	: m_resolver(10)
{
	m_collisionData.contactArray = m_contacts;
	m_collisionData.friction = 0.5f;
	m_collisionData.restitution = 0.2f;
	m_collisionData.tolerance = 0.1f;
	m_collisionData.reset(kMaxContacts);
	m_resolver.setIterations(10, 10);
}

void PhysicsWorld::registerSphere(EntityId _id,
	cyclone::RigidBody& _body,
	cyclone::CollisionSphere& _sphere)
{
	_sphere.body = &_body;

	PhysicsRegistration registration;
	registration.id = _id;
	registration.body_ptr = &_body;
	registration.collide_ptr = &_sphere;
	registration.kind = ShapeKind::kSphere;

	for (PhysicsRegistration& item : m_registrations)
	{
		if (item.id == _id)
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
	_box.body = &_body;

	PhysicsRegistration registration;
	registration.id = _id;
	registration.body_ptr = &_body;
	registration.collide_ptr = &_box;
	registration.kind = ShapeKind::kBox;

	for (PhysicsRegistration& item : m_registrations)
	{
		if (item.id == _id)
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
	for (int i = 0; i < m_registrations.size(); i++) 
	{
		if(m_registrations[i].body_ptr->getInverseMass() > 0)
			m_registrations[i].body_ptr->integrate(_dt);
	}
}

void PhysicsWorld::reset()
{
	m_registrations.clear();
	m_planes.clear();
}