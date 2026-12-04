#ifndef SIEGELAB_LIBRARY_TEST_SCENE_H_
#define SIEGELAB_LIBRARY_TEST_SCENE_H_

#include <cyclone/collide_fine.h>
#include <cyclone/contacts.h>

#include <array>

#include "CubeBlock.h"
#include "HeavyProjectile.h"
#include "InputController.h"
#include "Launcher.h"
#include "OrbitCamera.h"
#include "PillarBlock.h"
#include "StandardProjectile.h"
#include "TrajectoryPredictor.h"

class TestScene
{
public:
    void Initialize();
    void Update(float _frame_dt, const InputSnapshot& _input);
    void Draw() const;

private:
    static constexpr float kFixedDt = 1.0f / 60.0f;
    static constexpr unsigned kMaxContacts = 64;
    static constexpr float kContactFriction = 0.5f;
    static constexpr float kContactRestitution = 0.0f;
    static constexpr float kContactTolerance = 0.001f;
    static constexpr unsigned kTrajectorySteps = 120;

    static cyclone::Vector3 CreateProjectileOrigin();
    static cyclone::CollisionPlane CreateGroundPlane();

    static void ConfigureCollisionData(
        cyclone::CollisionData& _data,
        cyclone::Contact* _contacts);

    void PrepareBlocks();
    void PrepareProjectile(Projectile& _projectile);

    void AddBlockContacts(
        const cyclone::CollisionPlane& _ground,
        cyclone::CollisionData& _data);

    void AddProjectileContacts(
        Projectile& _projectile,
        const cyclone::CollisionPlane& _ground,
        cyclone::CollisionData& _data);

    void ResolveContacts(cyclone::CollisionData& _data);
    void RefreshBodies(Projectile* _projectile);
    void StepPhysics();
    void UpdatePhysics(float _frame_dt);
    void HandleShot(const ShotSettings& _settings);

    OrbitCamera m_camera;
    Launcher m_launcher;
    TrajectoryPredictor m_predictor;
    cyclone::ContactResolver m_resolver{ 100 };
    StandardProjectile m_std_proj;
    HeavyProjectile m_heavy_proj;
    Projectile* m_active_proj = nullptr;
    std::array<PillarBlock, 6> m_pillars;
    CubeBlock m_cube;
    TrajectoryResult m_trajectory;
    float m_accumulator = 0.0f;
};

#endif