#ifndef SIEGELAB_LIBRARY_TRAJECTORY_PREDICTOR_H_
#define SIEGELAB_LIBRARY_TRAJECTORY_PREDICTOR_H_

#include <cyclone/core.h>
#include <cyclone/collide_fine.h>

#include "ShotSettings.h"
#include "GhostBody.h"

struct TrajectoryResult
{
	static constexpr int kMaxPoints = 256;

	cyclone::Vector3 points[kMaxPoints]{};
	int point_count = 0;
	bool hit_detected = false;
	cyclone::Vector3 hit_point{ 0.0f, 0.0f, 0.0f };
};

class TrajectoryPredictor
{
public:
    TrajectoryResult PredictUntilFirstContact(
        const ShotSettings& _settings,
        const cyclone::CollisionBox* _boxes,
        const cyclone::CollisionPlane* _planes,
        int _box_count,
        int _max_steps,
        float _dt) const;
    void DrawTrajectory(const TrajectoryResult& _trajectory) const;

private:
    bool StepGhost(GhostBody& _ghost,
        float _dt,
        TrajectoryResult& _result) const;
    bool CheckStepHit(GhostBody& _ghost,
        const cyclone::CollisionPlane* _ground,
        const cyclone::CollisionBox* _boxes,
        int _box_count,
        cyclone::Vector3& _hit_point) const;
    void InitGhost(GhostBody& _ghost, const ShotSettings& _settings) const;
    void InitGhostSphere(GhostBody& _ghost, cyclone::real _radius) const;
};

#endif