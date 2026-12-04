#include "LevelBuilder.h"

#include "CubeBlock.h"
#include "PillarBlock.h"

PillarCubeId LevelBuilder::BuildPillarCube(SceneObjects& _scene) const
{
	PillarCubeId id;
	id.cube = _scene.createEntity<CubeBlock>();
	id.pillar = _scene.createEntity<PillarBlock>();

	static_cast<PillarBlock*>(_scene.get(id.pillar))->ConfigurePhysics();
	static_cast<CubeBlock*>(_scene.get(id.cube))->ConfigurePhysics();
	return id;
}
