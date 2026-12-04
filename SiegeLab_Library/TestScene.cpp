#include "TestScene.h"

#include <cyclone/core.h>

#include "raylib.h"

constexpr float TestScene::kFixedDt;
constexpr unsigned TestScene::kMaxContacts;
constexpr float TestScene::kContactFriction;
constexpr float TestScene::kContactRestitution;
constexpr float TestScene::kContactTolerance;
constexpr unsigned TestScene::kTrajectorySteps;

cyclone::Vector3 TestScene::CreateProjectileOrigin()
{
    return cyclone::Vector3(-5.25, 0.75, 0.0);
}

cyclone::CollisionPlane TestScene::CreateGroundPlane()
{
    cyclone::CollisionPlane ground;
    ground.direction = cyclone::Vector3(0.0, 1.0, 0.0);
    ground.offset = 0.0;
    return ground;
}

void TestScene::ConfigureCollisionData(
    cyclone::CollisionData& _data,
    cyclone::Contact* _contacts)
{
    _data.contactArray = _contacts;
    _data.reset(kMaxContacts);
    _data.friction = kContactFriction;
    _data.restitution = kContactRestitution;
    _data.tolerance = kContactTolerance;
}

void TestScene::PrepareBlocks()
{
    for (PillarBlock& pillar : m_pillars)
    {
        pillar.GetBody().integrate(kFixedDt);
    }
    m_cube.GetBody().integrate(kFixedDt);

    for (PillarBlock& pillar : m_pillars)
    {
        pillar.GetBox().calculateInternals();
    }
    m_cube.GetBox().calculateInternals();
}

void TestScene::PrepareProjectile(Projectile& _projectile)
{
    _projectile.GetBody().integrate(kFixedDt);
    _projectile.GetSphere().calculateInternals();
}

void TestScene::AddBlockContacts(
    const cyclone::CollisionPlane& _ground,
    cyclone::CollisionData& _data)
{
    for (PillarBlock& pillar : m_pillars)
    {
        if (!_data.hasMoreContacts())
            break;

        cyclone::CollisionDetector::boxAndHalfSpace(
            pillar.GetBox(), _ground, &_data);

        if (_data.hasMoreContacts())
        {
            cyclone::CollisionDetector::boxAndBox(
                pillar.GetBox(), m_cube.GetBox(), &_data);
        }
    }

    for (std::size_t first = 0; first < m_pillars.size(); ++first)
    {
        for (std::size_t second = first + 1; second < m_pillars.size(); ++second)
        {
            if (!_data.hasMoreContacts())
                return;

            cyclone::CollisionDetector::boxAndBox(
                m_pillars[first].GetBox(),
                m_pillars[second].GetBox(),
                &_data);
        }
    }

    if (_data.hasMoreContacts())
    {
        cyclone::CollisionDetector::boxAndHalfSpace(
            m_cube.GetBox(), _ground, &_data);
    }
}

void TestScene::AddProjectileContacts(
    Projectile& _projectile,
    const cyclone::CollisionPlane& _ground,
    cyclone::CollisionData& _data)
{
    cyclone::CollisionSphere& sphere = _projectile.GetSphere();

    if (_data.hasMoreContacts())
    {
        cyclone::CollisionDetector::sphereAndHalfSpace(
            sphere, _ground, &_data);
    }

    for (PillarBlock& pillar : m_pillars)
    {
        if (!_data.hasMoreContacts())
            break;

        cyclone::CollisionDetector::boxAndSphere(
            pillar.GetBox(), sphere, &_data);
    }

    if (_data.hasMoreContacts())
    {
        cyclone::CollisionDetector::boxAndSphere(
            m_cube.GetBox(), sphere, &_data);
    }
}

void TestScene::ResolveContacts(cyclone::CollisionData& _data)
{
    if (_data.contactCount == 0)
        return;

    m_resolver.resolveContacts(
        _data.contactArray, _data.contactCount, kFixedDt);
}

void TestScene::RefreshBodies(Projectile* _projectile)
{
    for (PillarBlock& pillar : m_pillars)
    {
        pillar.GetBody().calculateDerivedData();
    }
    m_cube.GetBody().calculateDerivedData();

    constexpr float block_sleep_threshold = 0.1f;
    for (PillarBlock& pillar : m_pillars)
    {
        pillar.SleepIfIdle(block_sleep_threshold);
    }
    m_cube.SleepIfIdle(block_sleep_threshold);

    for (PillarBlock& pillar : m_pillars)
    {
        pillar.GetBox().calculateInternals();
    }
    m_cube.GetBox().calculateInternals();

    if (_projectile == nullptr)
        return;

    _projectile->GetBody().calculateDerivedData();
    _projectile->GetSphere().calculateInternals();
}

void TestScene::StepPhysics()
{
    PrepareBlocks();

    if (m_active_proj != nullptr)
        PrepareProjectile(*m_active_proj);

    const cyclone::CollisionPlane ground = CreateGroundPlane();

    cyclone::Contact contacts[kMaxContacts];
    cyclone::CollisionData data;
    ConfigureCollisionData(data, contacts);

    AddBlockContacts(ground, data);

    if (m_active_proj != nullptr)
        AddProjectileContacts(*m_active_proj, ground, data);

    ResolveContacts(data);
    RefreshBodies(m_active_proj);
}

void TestScene::Initialize()
{
    m_resolver.setIterations(100, 100);

    const std::array<cyclone::Vector3, 6> pillar_positions = {
        cyclone::Vector3(-1.0f, 1.5f, 0.0f),
        cyclone::Vector3(1.0f, 1.5f, 0.0f),
        cyclone::Vector3(-2.5f, 1.5f, -2.5f),
        cyclone::Vector3(2.5f, 1.5f, -2.5f),
        cyclone::Vector3(-2.5f, 1.5f, 2.5f),
        cyclone::Vector3(2.5f, 1.5f, 2.5f)
    };

    for (std::size_t index = 0; index < m_pillars.size(); ++index)
    {
        m_pillars[index].SetPosition(pillar_positions[index]);
        m_pillars[index].ConfigurePhysics();
    }
    m_cube.SetPosition(cyclone::Vector3(-1.0f, 3.5f, 0.0f));
    m_cube.ConfigurePhysics();
}

void TestScene::HandleShot(const ShotSettings& _settings)
{
    m_active_proj =
        (_settings.projectile_kind == ProjectileKind::kHeavy)
        ? static_cast<Projectile*>(&m_heavy_proj)
        : static_cast<Projectile*>(&m_std_proj);

    m_active_proj->Fire(_settings);
}

void TestScene::Update(float _frame_dt, const InputSnapshot& _input)
{
    m_camera.Update(_input, _frame_dt);
    m_launcher.Aim(_input, _frame_dt);

    ShotSettings aim_settings = m_launcher.GetShotSettings();
    aim_settings.origin = CreateProjectileOrigin();

    const cyclone::CollisionPlane ground = CreateGroundPlane();

    m_trajectory = m_predictor.PredictUntilFirstContact(
        aim_settings,
        nullptr,
        &ground,
        0,
        kTrajectorySteps,
        kFixedDt);

    if (_input.fire_pressed_space)
        HandleShot(aim_settings);

    UpdatePhysics(_frame_dt);
}

void TestScene::UpdatePhysics(float _frame_dt)
{
    m_accumulator += _frame_dt;

    while (m_accumulator >= kFixedDt)
    {
        StepPhysics();
        m_accumulator -= kFixedDt;
    }
}

void TestScene::Draw() const
{
    BeginDrawing();
    ClearBackground(RAYWHITE);

    BeginMode3D(m_camera.GetCamera());

    for (const PillarBlock& pillar : m_pillars)
    {
        pillar.Draw();
    }
    m_cube.Draw();

    if (m_active_proj != nullptr)
        m_active_proj->Draw();

    m_predictor.DrawTrajectory(m_trajectory);
    m_launcher.Draw();
    DrawGrid(10, 1.0f);

    EndMode3D();
    EndDrawing();
}