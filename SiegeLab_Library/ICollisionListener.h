#ifndef SIEGELAB_LIBRARY_ICOLLISION_LISTENER_H
#define SIEGELAB_LIBRARY_ICOLLISION_LISTENER_H

#include "CollisionEventDispatcher.h"

class ICollisionListener
{
	virtual void onColision(const CollisionEventDispatcher& _event) = 0;
};

#endif