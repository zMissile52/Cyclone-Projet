#ifndef SIEGELAB_LIBRARY_CUBE_BLOCK_H
#define SIEGELAB_LIBRARY_CUBE_BLOCK_H

#include <cyclone/core.h>
#include "raylib.h"

#include "Block.h"

struct CubeConfig
{
	float width = 1.0f;
	float height = 1.0f;
	float length = 1.0f;
	float mass = 1.5f;
	cyclone::Vector3 center{0.0f, 3.5f, 0.0f};
	Color color = RED;

};

class CubeBlock : public Block
{
public:
	void ConfigurePhysics() override;
};

#endif