#include "Block.h"

#include "raylib.h"
#include "rlgl.h"

void Block::Draw() const
{
	float matrix[16];
	 GetBody().getGLTransform(matrix);

	 const float width = static_cast<float>(m_box.halfSize.x * 2.0);
	 const float height = static_cast<float>(m_box.halfSize.y * 2.0);
	 const float length = static_cast<float>(m_box.halfSize.z * 2.0);

	 rlPushMatrix();
	 rlMultMatrixf(matrix);
	 DrawCube({ 0.0f, 0.0f, 0.0f }, width, height, length, m_color);
	 DrawCubeWires({ 0.0f, 0.0f, 0.0f }, width, height, length, GRAY);
	 rlPopMatrix();
}

void Block::RegisterPhysics(PhysicsWorld& _world)
{
}

void Block::SleepIfIdle(float _velocity_threshold)
{
	cyclone::RigidBody& body = GetBody();
	const cyclone::real threshold = static_cast<cyclone::real>(_velocity_threshold);

	if (body.getVelocity().squareMagnitude() +
		body.getRotation().squareMagnitude() < threshold * threshold)
	{
		body.setVelocity(0.0, 0.0, 0.0);
		body.setRotation(0.0, 0.0, 0.0);
		body.setAwake(false);
	}
}

void Block::Configure(const BlockConfig& _config)
{
	cyclone::RigidBody& body = GetBody();
	const cyclone::Vector3 half_size(
		_config.width / 2.0f,
		_config.height / 2.0f,
		_config.length / 2.0f);

	cyclone::Matrix3 inertia;

	ResetBodyState();
	body.setMass(_config.mass);
	inertia.setBlockInertiaTensor(half_size, _config.mass);
	body.setInertiaTensor(inertia);

	cyclone::Matrix3 fixed_rotation;
	fixed_rotation.setDiagonal(0.0f, 0.0f, 0.0f);
	body.setInverseInertiaTensor(fixed_rotation);

	body.setDamping(0.98, 0.85);
	body.setAcceleration(0.0, -9.81, 0.0);
	body.setPosition(_config.center);
	body.calculateDerivedData();

	m_box.body = &body;
	m_box.halfSize = half_size;
	m_box.calculateInternals();
	m_color = _config.color;

}

void Block::ResetBodyState()
{
	cyclone::RigidBody& body = GetBody();

	body.setOrientation(1.0, 0.0, 0.0, 0.0);
	body.setVelocity(0.0, 0.0, 0.0);
	body.setRotation(0.0, 0.0, 0.0);
	body.clearAccumulators();

	body.setCanSleep(true);
	body.setAwake(false);
}
