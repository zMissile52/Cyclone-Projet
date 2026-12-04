#ifndef SIEGELAB_LIBRARY_PHYSICS_WORLD_H_
#define SIEGELAB_LIBRARY_PHYSICS_WORLD_H_

#include <vector>
#include <cyclone/core.h>
#include <cyclone/body.h>
#include <cyclone/collide_fine.h>
#include <array>

#include "EntityId.h"

struct ContactSnapshot {
	EntityId idA;
	EntityId idB;
	cyclone::Vector3 point;
	cyclone::Vector3 normal;
	double closingSpeed;
};

enum class ShapeKind {
	kSphere,
	kBox,
	kPlane,
	Count
};

enum class PlaneKind {
	kHalf,
	kTrue,
	Count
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
	
	void ResetCollisionData();
	bool HasContactCapacity() const;
	void ResolveCollisionData(float _dt);


private:
	using CollisionFonction = unsigned(*)(
		cyclone::CollisionPrimitive*,
		cyclone::CollisionPrimitive*, 
		cyclone::CollisionData*);

	using CollisionPlaneFonc = 
		unsigned(*)(
			cyclone::CollisionPrimitive*,
			cyclone::CollisionPlane&,
			cyclone::CollisionData*);

	void fillCollisionList();

	template<typename X, typename Y, unsigned (*F)(const X&, const Y&, cyclone::CollisionData*)>
	void registerCollisionType(ShapeKind a, ShapeKind b);

	template<typename X, unsigned (*F)(const X&, 
		const cyclone::CollisionPlane&, cyclone::CollisionData*)>
	void registerCollisionPlane(ShapeKind a, PlaneKind b);

	static constexpr size_t list_size = static_cast<size_t>(ShapeKind::Count);
	static constexpr size_t plane_cout = static_cast<size_t>(PlaneKind::Count);
	
	std::array<std::array
		<CollisionFonction, list_size>, list_size> m_collision_list{};
	std::array<std::array
		<CollisionPlaneFonc, list_size>, plane_cout> m_collisions_planes{};
	std::vector<PhysicsRegistration> m_registrations;
	std::vector<cyclone::CollisionPlane> m_planes;

	static constexpr unsigned kMaxContacts = 256;

	cyclone::Contact m_contacts[kMaxContacts];
	cyclone::CollisionData m_collisionData;
	cyclone::ContactResolver m_resolver;
	//CollisionEventGenerator m_collision_event;
};


// X = class shape1, Y = class shape2, F = fonction de relation entre les 2
template<typename X, typename Y, unsigned (*F)(const X&, const Y&, cyclone::CollisionData*)>
void PhysicsWorld::registerCollisionType(ShapeKind a, ShapeKind b)
{
	auto i = (int)a;
	auto j = (int)b;
	m_collision_list[i][j] = [](cyclone::CollisionPrimitive* x, cyclone::CollisionPrimitive* y
		, cyclone::CollisionData* data)
		{ 
			return F(static_cast<X&>(*x), static_cast<Y&>(*y), data); 
		};

	if (i == j) return;

	m_collision_list[j][i] = [](cyclone::CollisionPrimitive* x, cyclone::CollisionPrimitive* y
		, cyclone::CollisionData* data)
		{
			return F(static_cast<X&>(*y), static_cast<Y&>(*x), data);
		};
}


template<typename X, unsigned (*F)(const X&, const cyclone::CollisionPlane&, cyclone::CollisionData*)>
void PhysicsWorld::registerCollisionPlane(ShapeKind a, PlaneKind b)
{
	auto i = (int)a;
	auto j = (int)b;
	m_collisions_planes[i][j] = [](cyclone::CollisionPrimitive* x, cyclone::CollisionPlane& y
		, cyclone::CollisionData* data)
		{
			return F(static_cast<X&>(*x), y, data);
		};

}


#endif


