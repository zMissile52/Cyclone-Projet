#include "PhysicsWorld.h"
#include <functional>

PhysicsWorld::PhysicsWorld()
	: m_resolver(10)
{
	m_collisionData.contactArray = m_contacts;
	m_collisionData.friction = 0.5f;
	m_collisionData.restitution = 0.2f;
	m_collisionData.tolerance = 0.1f;
	m_collisionData.reset(kMaxContacts);
	m_resolver.setIterations(10, 10);
	fillCollisionList();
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
	for (int i = 0; i < m_registrations.size(); i++) {
		if (m_registrations[i].body_ptr->getInverseMass() > 0) {
			m_registrations[i].body_ptr->integrate(_dt);
		}	
	}

	for (int i = 0; i < m_registrations.size(); i++) {
		for (int j = i; j < m_registrations.size(); j++) {
			if (j == i) continue;
			int kind_a = (int)m_registrations[i].kind;
			int kind_b = (int)m_registrations[j].kind;

			cyclone::CollisionPrimitive* collide_a = m_registrations[i].collide_ptr;
			cyclone::CollisionPrimitive* collide_b = m_registrations[j].collide_ptr;

			m_collision_list[kind_a][kind_b](collide_a, collide_b, &m_collisionData);
		}
	}

	for (int i = 0; i < m_registrations.size(); i++) {
		int kind = (int)m_registrations[i].kind;
		cyclone::CollisionPrimitive* collide = m_registrations[i].collide_ptr;
		
	}

	if (m_collisionData.contactCount > 0) {
		
	}

	
	//cyclone::ContactResolver contactResolver;
}

void PhysicsWorld::reset()
{
	m_registrations.clear();
	m_planes.clear();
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

	registerCollisionPlane<CollisionBox,
		CollisionDetector::boxAndHalfSpace>(ShapeKind::kBox, PlaneKind::kHalf);
	registerCollisionPlane<CollisionSphere,
		CollisionDetector::sphereAndHalfSpace>(ShapeKind::kSphere, PlaneKind::kHalf);
	registerCollisionPlane<CollisionSphere,
		CollisionDetector::sphereAndTruePlane>(ShapeKind::kBox, PlaneKind::kTrue);

}


void PhysicsWorld::ResetCollisionData()
{
	m_collisionData.contactArray = m_contacts;
	m_collisionData.reset(kMaxContacts);
}

bool PhysicsWorld::HasContactCapacity() const
{
	return m_collisionData.contactsLeft > 0;
}

void PhysicsWorld::ResolveCollisionData(float _dt)
{
	const unsigned contact_count = kMaxContacts - m_collisionData.contactsLeft;
	if (contact_count == 0)
	{
		return;
	}
	m_resolver.resolveContacts(
		m_collisionData.contactArray, contact_count, _dt);
}