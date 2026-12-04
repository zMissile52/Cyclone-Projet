#ifndef SIEGELAB_LIBRARY_CUBE_BLOCK_H_
#define SIEGELAB_LIBRARY_CUBE_BLOCK_H_

#include "Block.h"

class CubeBlock : public Block
{
public:
	void SetPosition(const cyclone::Vector3& _position);
	void ConfigurePhysics() override;

private:
	cyclone::Vector3 m_position{ 0.75f, 3.5f, 0.0f };
};

#endif