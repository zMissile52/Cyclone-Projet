
#include "Game.h"

#include <cyclone/collide_fine.h>
#include <cyclone/contacts.h>
#include <cyclone/core.h>

#include "raylib.h"

#include "CubeBlock.h"
#include "HeavyProjectile.h"
#include "InputController.h"
#include "Launcher.h"
#include "OrbitCamera.h"
#include "PillarBlock.h"
#include "StandardProjectile.h"
#include "TrajectoryPredictor.h"

namespace GamePhysics
{
    constexpr float kFixedDt = 1.0f / 60.0f;
    constexpr unsigned kMaxContacts = 16;
    constexpr float kContactFriction = 0.5f;
    constexpr float kContactRestitution = 0.0f;
    constexpr float kContactTolerance = 0.001f;

    cyclone::CollisionPlane CreateGroundPlane()
    {
        cyclone::CollisionPlane ground;
        ground.direction = cyclone::Vector3(0.0, 1.0, 0.0);
        ground.offset = 0.0;
        return ground;
    }

    void ConfigureCollisionData(
        cyclone::CollisionData& _data,
        cyclone::Contact* _contacts)
    {
        _data.contactArray = _contacts;
        _data.reset(kMaxContacts);
        _data.friction = kContactFriction;
        _data.restitution = kContactRestitution;
        _data.tolerance = kContactTolerance;
    }

    void PrepareBlocks(PillarBlock& _pillar, CubeBlock& _cube)
    {
        _pillar.GetBody().integrate(kFixedDt);
        _cube.GetBody().integrate(kFixedDt);

        _pillar.GetBox().calculateInternals();
        _cube.GetBox().calculateInternals();
    }

    void PrepareProjectile(Projectile& _projectile)
    {
        _projectile.GetBody().integrate(kFixedDt);
        _projectile.GetSphere().calculateInternals();
    }

    void AddBlockContacts(
        PillarBlock& _pillar,
        CubeBlock& _cube,
        const cyclone::CollisionPlane& _ground,
        cyclone::CollisionData& _data)
    {
        if (_data.hasMoreContacts())
            cyclone::CollisionDetector::boxAndHalfSpace(
                _pillar.GetBox(), _ground, &_data);

        if (_data.hasMoreContacts())
            cyclone::CollisionDetector::boxAndHalfSpace(
                _cube.GetBox(), _ground, &_data);

        if (_data.hasMoreContacts())
            cyclone::CollisionDetector::boxAndBox(
                _pillar.GetBox(), _cube.GetBox(), &_data);
    }

    void AddProjectileContacts(
        Projectile& _projectile,
        PillarBlock& _pillar,
        CubeBlock& _cube,
        const cyclone::CollisionPlane& _ground,
        cyclone::CollisionData& _data)
    {
        cyclone::CollisionSphere& sphere = _projectile.GetSphere();

        if (_data.hasMoreContacts())
            cyclone::CollisionDetector::sphereAndHalfSpace(
                sphere, _ground, &_data);

        if (_data.hasMoreContacts())
            cyclone::CollisionDetector::boxAndSphere(
                _pillar.GetBox(), sphere, &_data);

        if (_data.hasMoreContacts())
            cyclone::CollisionDetector::boxAndSphere(
                _cube.GetBox(), sphere, &_data);
    }

    void ResolveContacts(
        cyclone::ContactResolver& _resolver,
        cyclone::CollisionData& _data)
    {
        if (_data.contactCount == 0)
            return;

        _resolver.resolveContacts(
            _data.contactArray, _data.contactCount, kFixedDt);
    }

    void RefreshBodies(
        PillarBlock& _pillar,
        CubeBlock& _cube,
        Projectile* _projectile)
    {
        _pillar.GetBody().calculateDerivedData();
        _cube.GetBody().calculateDerivedData();

        constexpr float kBlockSleepThreshold = 0.05f;
        _pillar.SleepIfIdle(kBlockSleepThreshold);
        _cube.SleepIfIdle(kBlockSleepThreshold);

        _pillar.GetBox().calculateInternals();
        _cube.GetBox().calculateInternals();

        if (_projectile == nullptr)
            return;

        _projectile->GetBody().calculateDerivedData();
        _projectile->GetSphere().calculateInternals();
    }

    void Step(
        PillarBlock& _pillar,
        CubeBlock& _cube,
        Projectile* _projectile,
        cyclone::ContactResolver& _resolver)
    {
        PrepareBlocks(_pillar, _cube);

        if (_projectile != nullptr)
            PrepareProjectile(*_projectile);

        const cyclone::CollisionPlane ground = CreateGroundPlane();

        cyclone::Contact contacts[kMaxContacts];
        cyclone::CollisionData data;
        ConfigureCollisionData(data, contacts);

        AddBlockContacts(_pillar, _cube, ground, data);

        if (_projectile != nullptr)
            AddProjectileContacts(
                *_projectile, _pillar, _cube, ground, data);

        ResolveContacts(_resolver, data);
        RefreshBodies(_pillar, _cube, _projectile);
    }
}

namespace
{
    constexpr unsigned kTrajectorySteps = 120;

    cyclone::Vector3 CreateProjectileOrigin()
    {
        return cyclone::Vector3(-5.25, 0.75, 0.0);
    }

    class GameSession
    {
    public:
        void Run();

    private:
        void Initialize();
        void Update(float _frame_dt, const InputSnapshot& _snap);
        void HandleShot(const ShotSettings& _settings);
        void UpdatePhysics(float _frame_dt);
        void Draw() const;

        InputController m_input;
        OrbitCamera m_camera;
        Launcher m_launcher;
        TrajectoryPredictor m_predictor;

        cyclone::ContactResolver m_resolver{ 100 };

        StandardProjectile m_std_proj;
        HeavyProjectile m_heavy_proj;
        Projectile* m_active_proj = nullptr;

        PillarBlock m_pillar;
        CubeBlock m_cube;

        TrajectoryResult m_trajectory;
        float m_accumulator = 0.0f;
    };

    void GameSession::Initialize()
    {
        m_resolver.setIterations(100, 100);
        m_pillar.ConfigurePhysics();
        m_cube.ConfigurePhysics();
    }

    void GameSession::HandleShot(const ShotSettings& _settings)
    {
        m_active_proj = (_settings.projectile_kind == ProjectileKind::kHeavy)
            ? static_cast<Projectile*>(&m_heavy_proj)
            : static_cast<Projectile*>(&m_std_proj);

        m_active_proj->Fire(_settings);
    }

    void GameSession::Update(
        float _frame_dt,
        const InputSnapshot& _snap)
    {
        m_camera.Update(_snap, _frame_dt);
        m_launcher.Aim(_snap, _frame_dt);

        ShotSettings aim_settings = m_launcher.GetShotSettings();
        aim_settings.origin = CreateProjectileOrigin();

        const cyclone::CollisionPlane ground = GamePhysics::CreateGroundPlane();

        m_trajectory = m_predictor.PredictUntilFirstContact(
            aim_settings, nullptr, &ground, 0, kTrajectorySteps,
            GamePhysics::kFixedDt);

        if (_snap.fire_pressed_space)
            HandleShot(aim_settings);

        UpdatePhysics(_frame_dt);
    }

    void GameSession::UpdatePhysics(float _frame_dt)
    {
        m_accumulator += _frame_dt;

        while (m_accumulator >= GamePhysics::kFixedDt)
        {
            GamePhysics::Step(
                m_pillar, m_cube, m_active_proj, m_resolver);

            m_accumulator -= GamePhysics::kFixedDt;
        }
    }

    void GameSession::Draw() const
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(m_camera.GetCamera());

        m_pillar.Draw();
        m_cube.Draw();

        if (m_active_proj != nullptr)
            m_active_proj->Draw();

        m_predictor.DrawTrajectory(m_trajectory);
        m_launcher.Draw();
        DrawGrid(10, 1.0f);

        EndMode3D();
        EndDrawing();
    }

    void GameSession::Run()
    {
        Initialize();

        while (!WindowShouldClose())
        {
            const float frame_dt = GetFrameTime();
            const InputSnapshot snap = m_input.Capture();

            Update(frame_dt, snap);
            Draw();
        }
    }
}

void Game::Run()
{
    InitWindow(1280, 720, "Siege Lab");
    SetTargetFPS(60);

    GameSession session;
    session.Run();

    CloseWindow();
}
