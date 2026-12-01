#ifndef SIEGELAB_LIBRARY_PILLAR_BLOCK_H
#define SIEGELAB_LIBRARY_PILLAR_BLOCK_H

#include <cyclone/core.h>
#include "raylib.h"

#include "Block.h"

struct PillarConfig
{
	float width = 1.0f;
	float height = 3.0f;
	float length = 1.0f;
	float mass = 3.0f;
	cyclone::Vector3 center{ 0.0f, 1.5f, 0.0f };
	Color color = BLACK;
};

class PillarBlock : public Block
{
public:
	void ConfigurePhysics() override;
};

#endif