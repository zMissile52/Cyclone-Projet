#include "pch.h"

#include <cmath>

using namespace cyclone;

// Test ObjectPool
TEST(ObjectPool, poolCapacity) {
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

TEST(ObjectPool, RecycledSlot) {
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

TEST(ObjectPool, StaleHandleRejected) {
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

TEST(ObjectPool, LiveAdressStable) {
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

TEST(ObjectPool, ClearInvalidatesHandles) {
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
	camera.update(camera_input, 1.0f);
	EXPECT_TRUE(Ecart(launcher.GetShotSettings().direction, expected));
	const ::Vector3 camera_position_after_first_move =
		camera.getCamera().position;

	camera_input.mouse_delta.x = -240.0f;
	camera.update(camera_input, 1.0f);
	EXPECT_TRUE(Ecart(launcher.GetShotSettings().direction, expected));
	const ::Vector3 camera_position_after_second_move =
		camera.getCamera().position;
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
	//EXPECT_NEAR(16.0, launcher.GetShotSettings().speed, kTolerance);
	//EXPECT_TRUE(Ecart(launcher.GetShotSettings().direction, expected_direction));

	input = {};
	input.is_key_pressed[(int)E_Key::ONE] = true;
	launcher.Aim(input, 0.0f);
	//EXPECT_EQ(ProjectileKind::kStandard,
	//	launcher.GetShotSettings().projectile_kind);
	//EXPECT_NEAR(16.0, launcher.GetShotSettings().speed, kTolerance);
	//EXPECT_TRUE(Ecart(launcher.GetShotSettings().direction, expected_direction));
}

//Test TrajectoryPredictor

TEST(TrajectoryPredictor, StartsAtLauncher)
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
	const TrajectoryResult result = predictor.predictUntilFirstContact(
		settings, nullptr, &ground, 0, 20, 1.0f / 60.0f);

	ASSERT_GE(result.point_count, 1);
	EXPECT_NEAR(result.points[0].x, -8.0f, 1e-4f);
	EXPECT_NEAR(result.points[0].y, 1.0f, 1e-4f);
	EXPECT_NEAR(result.points[0].z, 0.0f, 1e-4f);
}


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
	obja->body->setAwake();

	objb->body->setPosition(0, 20, 0);
	objb->body->setMass(1);
	objb->body->setVelocity(0, -9.81, 0);
	objb->body->setDamping(1, 1);
	objb->body->setAwake();


	cyclone::CollisionBox boxA = static_cast<cyclone::CollisionBox>(*obja);
	pw.registerBox(id_a, *obja->body, boxA);

	cyclone::CollisionBox boxB = static_cast<cyclone::CollisionBox>(*objb);
	pw.registerBox(id_b, *objb->body, boxB);

	for (int i = 0; i < 60; i++) {
		pw.step(step);
	}
	
	cyclone::CollisionPrimitive* colA = objects.Get(id_a);
	cyclone::CollisionPrimitive* colB = objects.Get(id_b);

	const cyclone::Vector3 distance =
		colA->body->getPosition() - colB->body->getPosition();
	cyclone::real vect = real_sqrt(distance.scalarProduct(distance));

	const cyclone::Vector3 initialPos = cyclone::Vector3(0, 20, 0);
	EXPECT_TRUE(vect < 1e-4);
	EXPECT_FALSE(colA->body->getPosition() == initialPos);
	EXPECT_FALSE(colB->body->getPosition() == initialPos);
}


TEST_F(PhysicsWorldTest, RegisteredColliderIsUsed) {
	PhysicsWorld world;
	ObjectPool<cyclone::CollisionPrimitive, 1> objects;
	EntityId id = objects.Create<CollisionSphere>();
	
	CollisionSphere sphere = static_cast<CollisionSphere>(*objects.Get(id));
	world.registerSphere(id, *objects.Get(id)->body, sphere);
	sphere.radius = 0.5;
	sphere.body = new cyclone::RigidBody{};
	sphere.body->setPosition(0, 0.45, 0);

	world.step(0.25);



}