#ifndef SIEGELAB_LIBRARY_BLOCK_H
#define SIEGELAB_LIBRARY_BLOCK_H

#include <cyclone/collide_fine.h>

#include "GameEntity.h"

class Block : public GameEntity
{
public:
	void Draw() const override;
	void RegisterPhysics(/*PhysicsWorld*/) override;
	virtual void configurePhysics() = 0;

	const cyclone::CollisionBox& GetBox() { return m_box; }

private:
	cyclone::CollisionBox m_box;
};

#endif
