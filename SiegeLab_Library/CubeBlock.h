#ifndef SIEGELAB_LIBRARY_CUBE_BLOCK_H
#define SIEGELAB_LIBRARY_CUBE_BLOCK_H

#include "Block.h"

class CubeBlock : public Block
{
public:
	void configurePhysics() override;
};

#endif