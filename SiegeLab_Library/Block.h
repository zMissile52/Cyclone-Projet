#ifndef SIEGELAB_LIBRARY_BLOCK_H_
#define SIEGELAB_LIBRARY_BLOCK_H_

#include <cyclone/collide_fine.h>

#include "raylib.h"

#include "GameEntity.h"
#include "PhysicsWorld.h"

struct BlockConfig
{
	float width = 1.0f;
	float height = 1.0f;
	float length = 1.0f;
	float mass = 1.0f;
	cyclone::Vector3 center{ 0.0f, 0.0f, 0.0f };
	Color color = WHITE;
};

class Block : public GameEntity
{
public:
	void Draw() const override;
	void RegisterPhysics(PhysicsWorld& _world) override;
	virtual void ConfigurePhysics() = 0;

	void Configure(const BlockConfig& _config);
	void SleepIfIdle(float _velocity_threshold);

	const cyclone::CollisionBox& GetBox() const { return m_box; }
	cyclone::CollisionBox& GetBox() { return m_box; }

private:
	void ResetBodyState();

	cyclone::CollisionBox m_box;
	Color m_color = WHITE;
};

#endif