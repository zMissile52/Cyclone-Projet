#include "pch.h"

#include <cmath>

// Test Pool

TEST(Pool, CapacityLimit) {
	ObjectPool<int, 3> pool;

	EntityId a = pool.Create<int>();
	EntityId b = pool.Create<int>();
	EntityId c = pool.Create<int>();

	*pool.Get(a) = 10;
	*pool.Get(b) = 20;
	*pool.Get(c) = 30;

	EXPECT_EQ(10, *pool.Get(a));
	EXPECT_EQ(20, *pool.Get(b));
	EXPECT_EQ(30, *pool.Get(c));

}

TEST(Pool, RecycledSlotChangesGeneration) {
	ObjectPool<int, 1> pool;

	EntityId a = pool.Create<int>();
	*pool.Get(a) = 7;

	EXPECT_EQ(7, *pool.Get(a));

	pool.Destroy(a);
	EXPECT_EQ(nullptr, pool.Get(a));


	EntityId b = pool.Create<int>();
	*pool.Get(b) = 42;
	EXPECT_NE(b, a);
}

TEST(Pool, StaleHandleRejected) {
	ObjectPool<int, 1> pool;
	EntityId a = pool.Create<int>();

	*pool.Get(a) = 7;
	pool.Destroy(a);

	EntityId b = pool.Create<int>();
	*pool.Get(b) = 42;

	EXPECT_EQ(pool.Get(a), nullptr);
	EXPECT_EQ(42, *pool.Get(b));
	EXPECT_NE(7, *pool.Get(b));
}

TEST(Pool, LiveAdressStable) {
	ObjectPool<int, 3> pool;

	EntityId a = pool.Create<int>();
	EntityId b = pool.Create<int>();
	EntityId c = pool.Create<int>();


	*pool.Get(a) = 10;
	*pool.Get(b) = 20;
	*pool.Get(c) = 30;


	
	EXPECT_EQ(10, *pool.Get(a));
	EXPECT_EQ(a.generation, pool.GetGenerationSlot(a));
}

TEST(Pool, ClearInvalidatesHandles) {
	ObjectPool<int, 2> pool;
	EntityId a = pool.Create<int>();
	EntityId b = pool.Create<int>();

	*pool.Get(a) = 10;
	*pool.Get(b) = 20;
	

	pool.Clear();

	EXPECT_EQ(pool.Get(a), nullptr);
	EXPECT_EQ(pool.Get(b), nullptr);
	EntityId c = pool.Create<int>();
	*pool.Get(c) = 30;

	EXPECT_EQ(30, *pool.Get(c));
}

//Test Entities

TEST(Entities, FactoryCreatesDerivedTypes) 
{
	SceneObjects scene;

	const EntityId standard_id = scene.createEntity<StandardProjectile>();
	const EntityId heavy_id = scene.createEntity<HeavyProjectile>();
	GameEntity* standard = scene.get(standard_id);
	GameEntity* heavy = scene.get(heavy_id);

	EXPECT_NE(standard_id, heavy_id);
	ASSERT_NE(nullptr, standard);
	ASSERT_NE(nullptr, heavy);
	EXPECT_NE(standard, heavy);
	EXPECT_NE(&standard->GetBody(), &heavy->GetBody());

	Projectile* standard_projectile = static_cast<Projectile*>(standard);
	Projectile* heavy_projectile = static_cast<Projectile*>(heavy);
	standard_projectile->ConfigurePhysics();
	heavy_projectile->ConfigurePhysics();
	EXPECT_EQ(&standard_projectile->GetBody(), standard_projectile->GetSphere().body);
	EXPECT_EQ(&heavy_projectile->GetBody(), heavy_projectile->GetSphere().body);
}

TEST(Entities, VirtualDrawDispatchWithoutRTTI)
{
	CountingEntity entity;
	GameEntity& base = entity;

	EXPECT_EQ(0, entity.GetDrawCount());
	base.Draw();
	base.Draw();
	EXPECT_EQ(2, entity.GetDrawCount());
}

TEST(Entities, ProjectileProfilesAreDistinct) 
{
	static_assert(std::is_base_of_v<Projectile, StandardProjectile>);
	static_assert(std::is_base_of_v<Projectile, HeavyProjectile>);

	StandardProjectile standard;
	HeavyProjectile heavy;
	standard.ConfigurePhysics();
	heavy.ConfigurePhysics();

	EXPECT_NEAR(1.0, standard.GetBody().getMass(), 1e-4);
	EXPECT_NEAR(0.28, standard.GetSphere().radius, 1e-4);
	EXPECT_NEAR(2.0, heavy.GetBody().getMass(), 1e-4);
	EXPECT_NEAR(0.36, heavy.GetSphere().radius, 1e-4);
}

TEST(Entities, ConstrainedFactoryRejectsUnrelatedTypes)
{
	static_assert(CanCreateEntity<StandardProjectile>);
	static_assert(!CanCreateEntity<int>);

	SceneObjects scene;
	const EntityId id = scene.createEntity<StandardProjectile>();
	EXPECT_NE(nullptr, scene.get(id));
}

//Test Camera

TEST_F(OrbitCameraTest, TargetAndRadiusRemainStable)
{
	const Vector3 target{ 2.0f, 1.0f, 0.0f };
	const float radius = 10.0f;
	OrbitCamera cam;
	SetState(cam, target, radius, 0.0f, 20.0f);

	const Camera3D first = cam.GetCamera();
	EXPECT_NEAR(2.0f, first.position.x, kPosTol);
	EXPECT_NEAR(4.4202f, first.position.y, kPosTol);
	EXPECT_NEAR(9.3969f, first.position.z, kPosTol);
	EXPECT_NEAR(radius, DistanceToTarget(first, target), kPosTol);

	SetState(cam, target, radius, 90.0f, 30.0f);
	const Camera3D second = cam.GetCamera();
	EXPECT_NEAR(10.6603f, second.position.x, kPosTol);
	EXPECT_NEAR(6.0f, second.position.y, kPosTol);
	EXPECT_NEAR(0.0f, second.position.z, kPosTol);
	EXPECT_NEAR(radius, DistanceToTarget(second, target), kPosTol);
}

TEST_F(OrbitCameraTest, PitchAndZoomAreClamped)
{
	OrbitCamera cam;
	InputSnapshot drag{};
	drag.right_mouse_down = true;
	drag.mouse_delta.y = 400.0f;
	cam.Update(drag, 1.0f / 60.0f);
	EXPECT_NEAR(0.0f, cam.GetPitch(), kPosTol);

	drag.mouse_delta.y = -800.0f;
	cam.Update(drag, 1.0f / 60.0f);
	EXPECT_NEAR(kMaxPitch, cam.GetPitch(), kPosTol);

	SetState(cam, { 0.0f, 0.0f, 0.0f }, 2.0f, 0.0f, 0.0f);
	EXPECT_NEAR(2.0f, cam.GetDistance(), kPosTol);
}

TEST_F(OrbitCameraTest, FullTurnReturnsToSamePose)
{
	const Vector3 target{ 0.0f, 0.0f, 0.0f };
	OrbitCamera cam;
	SetState(cam, target, 10.0f, 30.0f, 20.0f);
	const Vector3 start_pos = cam.GetCamera().position;

	SetState(cam, target, 10.0f, 390.0f, 20.0f);
	const Vector3 end_pos = cam.GetCamera().position;
	EXPECT_NEAR(4.6985f, end_pos.x, kPosTol);
	EXPECT_NEAR(3.4202f, end_pos.y, kPosTol);
	EXPECT_NEAR(8.1380f, end_pos.z, kPosTol);
	EXPECT_LT(std::abs(start_pos.x - end_pos.x), kTurnTol);
	EXPECT_LT(std::abs(start_pos.y - end_pos.y), kTurnTol);
	EXPECT_LT(std::abs(start_pos.z - end_pos.z), kTurnTol);
}

TEST_F(OrbitCameraTest, RotationSpeedUsesDeltaTime)
{
	OrbitCamera cam_a;
	SetState(cam_a, { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, 0.0f);
	StepKeyYaw(cam_a, 90.0f, 1.0f, 0.5f);

	OrbitCamera cam_b;
	SetState(cam_b, { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, 0.0f);
	StepKeyYaw(cam_b, 90.0f, 1.0f, 0.25f);
	StepKeyYaw(cam_b, 90.0f, 1.0f, 0.25f);

	const Vector3 pos_a = cam_a.GetCamera().position;
	const Vector3 pos_b = cam_b.GetCamera().position;
	EXPECT_NEAR(45.0f, cam_a.GetYaw(), kPosTol);
	EXPECT_NEAR(7.0711f, pos_a.x, kPosTol);
	EXPECT_NEAR(7.0711f, pos_a.z, kPosTol);
	EXPECT_NEAR(pos_a.x, pos_b.x, kTurnTol);
	EXPECT_NEAR(pos_a.y, pos_b.y, kTurnTol);
	EXPECT_NEAR(pos_a.z, pos_b.z, kTurnTol);
}

TEST_F(OrbitCameraTest, MouseDragIsFrameRateIndependent)
{
	OrbitCamera cam_60;
	SetState(cam_60, { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, 0.0f);
	InputSnapshot drag_60{};
	drag_60.right_mouse_down = true;
	drag_60.mouse_delta.x = 2.0f;
	for (int i = 0; i < 60; ++i)
	{
		cam_60.Update(drag_60, 1.0f / 60.0f);
	}

	OrbitCamera cam_30;
	SetState(cam_30, { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, 0.0f);
	InputSnapshot drag_30{};
	drag_30.right_mouse_down = true;
	drag_30.mouse_delta.x = 4.0f;
	for (int i = 0; i < 30; ++i)
	{
		cam_30.Update(drag_30, 1.0f / 30.0f);
	}

	const Vector3 pos_60 = cam_60.GetCamera().position;
	EXPECT_NEAR(30.0f, cam_60.GetYaw(), kPosTol);
	EXPECT_NEAR(5.0f, pos_60.x, kPosTol);
	EXPECT_NEAR(8.6603f, pos_60.z, kPosTol);
	EXPECT_NEAR(cam_60.GetYaw(), cam_30.GetYaw(), kPosTol);
}

//Test Launcher

TEST_F(LauncherTest, ZeroAzimuthHasNoZComponent)
{
	Launcher launcher;
	AimAt(launcher, 0.0, 30.0, 8.0);
	const cyclone::Vector3 direction = launcher.GetShotSettings().direction;
	const cyclone::Vector3 expected = ExpectedDirection(0.0, 30.0);
	EXPECT_TRUE(Ecart(direction, expected));
	EXPECT_NEAR(0.0, direction.z, kTolerance);
}

TEST_F(LauncherTest, DirectionIsNormalized)
{
	Launcher positive_azimuth;
	AimAt(positive_azimuth, 30.0, 30.0, 8.0);
	EXPECT_TRUE(Ecart(positive_azimuth.GetShotSettings().direction,
		ExpectedDirection(30.0, 30.0)));
	EXPECT_NEAR(1.0, positive_azimuth.GetShotSettings().direction.magnitude(),
		kTolerance);

	Launcher negative_azimuth;
	AimAt(negative_azimuth, -30.0, 45.0, 8.0);
	EXPECT_TRUE(Ecart(negative_azimuth.GetShotSettings().direction,
		ExpectedDirection(-30.0, 45.0)));
	EXPECT_NEAR(1.0, negative_azimuth.GetShotSettings().direction.magnitude(),
		kTolerance);
}

TEST_F(LauncherTest, ParametersAreClamped)
{
	Launcher launcher;
	AimAt(launcher, 45.0, -10.0, 30.0);

	EXPECT_TRUE(Ecart(launcher.GetShotSettings().direction,
		ExpectedDirection(30.0, 5.0)));
	EXPECT_DOUBLE_EQ(22.0, launcher.GetShotSettings().speed);
}

TEST_F(LauncherTest, AimIsIndependentFromCamera)
{
	Launcher launcher;
	AimAt(launcher, 20.0, 30.0, 8.0);
	const cyclone::Vector3 expected = ExpectedDirection(20.0, 30.0);

	OrbitCamera camera;
	InputSnapshot camera_input{};
	camera_input.right_mouse_down = true;
	camera_input.mouse_delta.x = 120.0f;
	camera.Update(camera_input, 1.0f);
	EXPECT_TRUE(Ecart(launcher.GetShotSettings().direction, expected));
	const ::Vector3 camera_position_after_first_move =
		camera.GetCamera().position;

	camera_input.mouse_delta.x = -240.0f;
	camera.Update(camera_input, 1.0f);
	EXPECT_TRUE(Ecart(launcher.GetShotSettings().direction, expected));
	const ::Vector3 camera_position_after_second_move =
		camera.GetCamera().position;
	const double camera_position_delta =
		std::abs(camera_position_after_first_move.x - camera_position_after_second_move.x)
		+ std::abs(camera_position_after_first_move.y - camera_position_after_second_move.y)
		+ std::abs(camera_position_after_first_move.z - camera_position_after_second_move.z);
	EXPECT_GT(camera_position_delta, kTolerance);
}

TEST_F(LauncherTest, SelectsConcreteProjectileKind)
{
	Launcher launcher;
	AimAt(launcher, 20.0, 30.0, 16.0);
	const cyclone::Vector3 expected_direction = ExpectedDirection(20.0, 30.0);
	InputSnapshot input{};

	input.is_key_pressed[(int)E_Key::TWO] = true;
	launcher.Aim(input, 0.0f);
	EXPECT_EQ(ProjectileKind::kHeavy,
		launcher.GetShotSettings().projectile_kind);
	EXPECT_NEAR(16.0, launcher.GetShotSettings().speed, kTolerance);
	EXPECT_TRUE(Ecart(launcher.GetShotSettings().direction, expected_direction));

	input = {};
	input.is_key_pressed[(int)E_Key::ONE] = true;
	launcher.Aim(input, 0.0f);
	EXPECT_EQ(ProjectileKind::kStandard,
		launcher.GetShotSettings().projectile_kind);
	EXPECT_NEAR(16.0, launcher.GetShotSettings().speed, kTolerance);
	EXPECT_TRUE(Ecart(launcher.GetShotSettings().direction, expected_direction));
}

//Test Trajectory

TEST(Trajectory, StartsAtLauncher)
{
	TrajectoryPredictor predictor;
	ShotSettings settings{};
	settings.origin = cyclone::Vector3(-8.0f, 1.0f, 0.0f);
	settings.direction = cyclone::Vector3(10.0f, 5.0f, 0.0f);
	settings.speed = 1.0f;
	settings.projectile_kind = ProjectileKind::kStandard;

	cyclone::CollisionPlane plane{};
	plane.direction = cyclone::Vector3(0.0f, 1.0f, 0.0f);
	plane.offset = 0.0f;

	const cyclone::CollisionPlane ground = plane;
	const TrajectoryResult result = predictor.PredictUntilFirstContact(
		settings, nullptr, &ground, 0, 20, 1.0f / 60.0f);

	ASSERT_GE(result.point_count, 1);
	EXPECT_NEAR(result.points[0].x, -8.0f, 1e-4f);
	EXPECT_NEAR(result.points[0].y, 1.0f, 1e-4f);
	EXPECT_NEAR(result.points[0].z, 0.0f, 1e-4f);
}

//Test Physics

TEST_F(PhysicsWorldTest, RegisterBorrowsObject) {
	PhysicsWorld pw;
	ObjectPool<cyclone::CollisionPrimitive, 1> objects;
	
	EXPECT_EQ(0, GetRegisterNB(pw));

	EntityId id_a = objects.Create<cyclone::CollisionBox>();
	auto obj = objects.Get(id_a);
	cyclone::CollisionBox box = static_cast<cyclone::CollisionBox>(*obj);
	pw.registerBox(id_a, *obj->body, box);

	EXPECT_EQ(1, GetRegisterNB(pw));

	pw.unregisterObject(id_a);

	EXPECT_EQ(0, GetRegisterNB(pw));
}


TEST_F(PhysicsWorldTest, StepUsesCyclone) {
	PhysicsWorld pw;
	ObjectPool<cyclone::CollisionPrimitive, 2> objects;
	double step = 1.0 / 60.0;


	EntityId id_a = objects.Create<cyclone::CollisionBox>();
	EntityId id_b = objects.Create<cyclone::CollisionBox>();


	auto obja = objects.Get(id_a);
	auto objb = objects.Get(id_b);

	obja->body = new cyclone::RigidBody{};
	objb->body = new cyclone::RigidBody{};

	obja->body->setPosition(0, 20, 0);
	obja->body->setMass(1);
	obja->body->setVelocity(0, -9.81, 0);
	obja->body->setDamping(1, 1);

	objb->body->setPosition(0, 20, 0);
	objb->body->setMass(1);
	objb->body->setVelocity(0, -9.81, 0);
	objb->body->setDamping(1, 1);


	cyclone::CollisionBox boxA = static_cast<cyclone::CollisionBox>(*obja);
	pw.registerBox(id_a, *obja->body, boxA);

	cyclone::CollisionBox boxB = static_cast<cyclone::CollisionBox>(*objb);
	pw.registerBox(id_b, *objb->body, boxB);

	for (int i = 0; i < 60; i++) {
		pw.step(step);
	}
	
	cyclone::CollisionPrimitive* colA = objects.Get(id_a);
	cyclone::CollisionPrimitive* colB = objects.Get(id_b);

	const cyclone::Vector3 distance = colA->body->getPosition()
		- colB->body->getPosition();
	cyclone::real vect = real_sqrt(distance.scalarProduct(distance));
	EXPECT_TRUE(vect < 1e-4);

}
