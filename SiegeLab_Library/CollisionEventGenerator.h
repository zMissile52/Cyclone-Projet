#pragma once
#include "PhysicsWorld.h"

class CollisionEventGenerator
{
	struct CollisionPairState {
		bool armed;
		int quietFrames;
		int missingFrames;
	};
public:
	void generate(ContactSnapshot _snapshot, CollisionPairState coverage);
	void reset();
};

