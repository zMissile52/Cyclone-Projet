#ifndef SIEGELAB_LIBRARY_PILLAR_BLOCK_H
#define SIEGELAB_LIBRARY_PILLAR_BLOCK_H

#include "Block.h"

class PillarBlock : public Block
{
public:
	void configurePhysics() override;
};

#endif