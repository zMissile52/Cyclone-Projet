#ifndef SIEGELAB_LIBRARY_PILLAR_BLOCK_H_
#define SIEGELAB_LIBRARY_PILLAR_BLOCK_H_

#include "Block.h"

class PillarBlock : public Block
{
public:
	void ConfigurePhysics() override;
};

#endif