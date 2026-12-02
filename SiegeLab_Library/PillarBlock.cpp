#include "PillarBlock.h"

void PillarBlock::ConfigurePhysics()
{
	BlockConfig config;
	config.width = 1.0f;
	config.height = 3.0f;
	config.length = 1.0f;
	config.mass = 3.0f;
	config.center = cyclone::Vector3(0.0f, 1.5f, 0.0f);
	config.color = BLACK;
	Configure(config);
}