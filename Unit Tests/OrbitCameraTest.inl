#pragma once

#include <cmath>

#include "raymath.h"

class OrbitCameraTest : public ::testing::Test
{
public:
    static constexpr float kPosTol = 1e-3f;
    static constexpr float kTurnTol = 1e-4f;
    static constexpr float kMaxPitch = 89.99f;

    static void ComputePose(OrbitCamera& _cam)
    {
        const float yaw_rad = _cam.m_yaw * DEG2RAD;
        const float pitch_rad = _cam.m_pitch * DEG2RAD;
        Vector3 offset{ 0.0f, 0.0f, _cam.m_distance };
        offset = Vector3Transform(offset, MatrixRotateX(-pitch_rad));
        offset = Vector3Transform(offset, MatrixRotateY(yaw_rad));
        _cam.m_position = Vector3Add(_cam.m_target, offset);
    }

    static void SetState(OrbitCamera& _cam,
        const Vector3& _target,
        float _distance,
        float _yaw_deg,
        float _pitch_deg)
    {
        _cam.m_target = _target;
        _cam.m_distance = _distance;
        _cam.m_yaw = _yaw_deg;
        _cam.m_pitch = _pitch_deg;
        ComputePose(_cam);
    }

    static void StepKeyYaw(OrbitCamera& _cam,
        float _speed_deg_per_sec,
        float _axis_input,
        float _dt)
    {
        _cam.m_yaw += _speed_deg_per_sec * _axis_input * _dt;
        ComputePose(_cam);
    }

    static float DistanceToTarget(const Camera3D& _cam, const Vector3& _target)
    {
        const float dx = _cam.position.x - _target.x;
        const float dy = _cam.position.y - _target.y;
        const float dz = _cam.position.z - _target.z;
        return std::sqrt(dx * dx + dy * dy + dz * dz);
    }
};
