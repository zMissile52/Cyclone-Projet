#pragma once
#include "InputController.h"

struct CollisionPairState {
	bool armed;
	int quietFrames;
	int missingFrames;
};

class CollisionEventGenerator
{
public:
	void generate(InputSnapshot _is);
	void reset();
};

