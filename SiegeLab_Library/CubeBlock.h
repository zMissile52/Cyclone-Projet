#ifndef SIEGELAB_LIBRARY_CUBE_BLOCK_H_
#define SIEGELAB_LIBRARY_CUBE_BLOCK_H_

#include "Block.h"

class CubeBlock : public Block
{
public:
	void ConfigurePhysics() override;
};

#endif