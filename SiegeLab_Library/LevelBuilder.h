#ifndef SIEGELAB_LIBRARY_LEVEL_BUILDER_H_
#define SIEGELAB_LIBRARY_LEVEL_BUILDER_H_

#include "EntityId.h"
#include "SceneObjects.h"

struct BlockId 
{
	EntityId pillar;
	EntityId cube;
};

class LevelBuilder
{
public:
	BlockId BuildPillarCube(SceneObjects& _scene) const;
};

#endif