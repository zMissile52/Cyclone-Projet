#ifndef SIEGELAB_LIBRARY_GAMEENTITY_H_
#define SIEGELAB_LIBRARY_GAMEENTITY_H_

#include <cyclone/body.h>


class GameEntity
{
public:
	virtual ~GameEntity() = default;
	virtual void draw() const = 0;
private:
	cyclone::RigidBody body;
};

#endif