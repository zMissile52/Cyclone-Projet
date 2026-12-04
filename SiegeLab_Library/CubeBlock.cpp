#include "CubeBlock.h"

void CubeBlock::SetPosition(const cyclone::Vector3& _position)
{
	m_position = _position;
}

void CubeBlock::ConfigurePhysics()
{
	BlockConfig config;
	config.width = 1.0f;
	config.height = 1.0f;
	config.length = 1.0f;
	config.mass = 1.5f;
	config.center = m_position;
	config.color = ORANGE;
	Configure(config);
}