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
	
	for (int i = 0; i < m_nbRegister; i++)
	{
		if (m_registrations[i].id == registration.id)
		{
			m_registrations[i] = registration;
			return;
		}
	}
	m_registrations[m_nbRegister] = registration;
	m_nbRegister++;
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

	for (int i = 0; i < m_nbRegister; i++)
	{
		if (m_registrations[i].id == registration.id)
		{
			m_registrations[i] = registration;
			return;
		}
	}
	m_registrations[m_nbRegister] = registration;
	m_nbRegister++;
}

void PhysicsWorld::registerPlane(cyclone::CollisionPlane& _plane)
{
	m_planes[m_nbPlane] = _plane;
	m_nbPlane++;
}

void PhysicsWorld::unregisterObject(EntityId _id)
{
	int decal = m_nbRegister;
	for (int index = 0; index < m_nbRegister; ++index)
	{
		if (m_registrations[index].id == _id)
		{
			decal = index;
			m_nbRegister--;
			break;
		}
	}

	for (int index = decal; index < m_nbRegister; ++index)
	{
		m_registrations[index] = m_registrations[index + 1];
	}
}

void PhysicsWorld::step(float _dt)
{
	

}

void PhysicsWorld::reset()
{
	//TODO
}