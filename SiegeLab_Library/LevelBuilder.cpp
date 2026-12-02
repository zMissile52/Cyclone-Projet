#include "LevelBuilder.h"

#include "CubeBlock.h"
#include "PillarBlock.h"

BlockId LevelBuilder::BuildPillarCube(SceneObjects& _scene) const
{
	BlockId id;
	//id.cube = _scene.createEntity<CubeBlock>();
	//id.pillar = _scene.createEntity<PillarBlock>();

	//static_cast<PillarBlock*>(_scene.get(id.pillar))->ConfigurePhysics();
	//static_cast<CubeBlock*>(_scene.get(id.cube))->ConfigurePhysics();
	return id;
}
