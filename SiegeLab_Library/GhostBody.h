#ifndef SIEGELAB_LIBRARY_GHOST_BODY_H
#define SIEGELAB_LIBRARY_GHOST_BODY_H

#include <cyclone/body.h>
#include <cyclone/collide_fine.h>

struct GhostBody
{
	cyclone::RigidBody body;
	cyclone::CollisionSphere sphere;
	bool hit = false;
	cyclone::Vector3 hit_point{ 0.0f, 0.0f, 0.0f };
};

#endif