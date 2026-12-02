#include "CubeBlock.h"

void CubeBlock::ConfigurePhysics()
{
	BlockConfig config;
	config.width = 1.0f;
	config.height = 1.0f;
	config.length = 1.0f;
	config.mass = 1.5f;
	config.center = cyclone::Vector3(0.0f, 3.5f, 0.0f);
	config.color = RED;
	Configure(config);
}