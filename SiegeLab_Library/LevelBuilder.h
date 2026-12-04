#ifndef SIEGELAB_LIBRARY_LEVEL_BUILDER_H_
#define SIEGELAB_LIBRARY_LEVEL_BUILDER_H_

#include "EntityId.h"
#include "SceneObjects.h"

struct PillarCubeId 
{
	EntityId pillar;
	EntityId cube;
};

class LevelBuilder
{
public:
	PillarCubeId BuildPillarCube(SceneObjects& _scene) const;
};

#endif