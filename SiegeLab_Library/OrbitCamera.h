#ifndef SIEGELAB_LIBRARY_ORBITCAMERA_H_
#define SIEGELAB_LIBRARY_ORBITCAMERA_H_

#include "raylib.h"
#include "ICameraController.h"

class OrbitCamera : public ICameraController
{
	friend class OrbitCameraTest;
public:
	void Update(const InputSnapshot& _input, float _dt) override;
	Camera3D GetCamera() const override;
	void Reset() override;

	Vector3  GetPosition() const { return m_position; }
	Vector3  GetTarget() const { return m_target; }
	float    GetYaw() const { return m_yaw; }
	float    GetPitch() const { return m_pitch; }
	float    GetDistance() const { return m_distance; }
	float    GetDegreesPerPixel() const { return m_degrees_per_pixel; }

private:
	Vector3 m_initial_target{ 0.0f, 1.0f, 0.0f };
	Vector3 m_initial_position{ 0.0f, 3.0f, 10.0f };
	float m_intial_distance = 10.0f;
	float m_initial_yaw = 0.0f;
	float m_initial_pitch = 0.0f;
	Vector3 m_position{ 0.0f, 3.0f, 10.0f };
	Vector3 m_target{ 0.0f, 1.0f, 0.0f };
	float m_yaw = 0.0f;
	float m_pitch = 0.0f;
	float m_distance = 10.0f;
	float m_degrees_per_pixel = 0.25f;
};

#endif