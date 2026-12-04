#include "PillarBlock.h"

void PillarBlock::SetPosition(const cyclone::Vector3& _position)
{
	m_position = _position;
}

void PillarBlock::ConfigurePhysics()
{
	BlockConfig config;
	config.width = 1.0f;
	config.height = 3.0f;
	config.length = 1.0f;
	config.mass = 3.0f;
	config.center = m_position;
	config.color = BROWN;
	Configure(config);
}