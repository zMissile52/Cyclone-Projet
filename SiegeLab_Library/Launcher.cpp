#include "Launcher.h"

#include <algorithm>
#include <iostream>
#include <functional>

#include "raylib.h"

#include "raylib.h"
#include "raymath.h"

namespace
{

    double budget = _dt * speed_orient;//TODO mettre le multiplicateur speed * dt
    
    // azimuth
    if (_settings.isPressedD) {
        yaw = yaw - budget; 
    }
    if (_settings.isPressedA) {
        yaw = yaw + budget;
    }
static constexpr double kMinYawDeg = -30.0;
constexpr double kMaxYawDeg = 30.0;
constexpr double kMinPitchDeg = 5.0;
constexpr double kMaxPitchDeg = 55.0;
constexpr double kMinSpeedMps = 8.0;
constexpr double kMaxSpeedMps = 22.0;
constexpr double kSpeedAdjustRate = 10.0;

}  // namespace

void Launcher::Aim(const InputSnapshot& _input, float _dt)
{
    UpdateAnglesAndSpeed(_input, _dt);
    UpdateDirection();
    m_shot_settings.speed = m_speed_mps;
}

void Launcher::UpdateAnglesAndSpeed(const InputSnapshot& _input, float _dt)
{
    const double step_deg = static_cast<double>(_dt) * m_turn_rate_deg_per_sec;
    const double step_speed = static_cast<double>(_dt) * kSpeedAdjustRate;

    if (_input.move_left_a)
    {
        m_yaw_deg = std::clamp(m_yaw_deg - step_deg, kMinYawDeg, kMaxYawDeg);
    // elevation
    if (_settings.isPressedS) {
        pitch = pitch - budget;
    }
    if (_input.move_right_d)
    {
        m_yaw_deg = std::clamp(m_yaw_deg + step_deg, kMinYawDeg, kMaxYawDeg);
    }
    if (_input.pitch_up_w)
    {
        m_pitch_deg = std::clamp(m_pitch_deg + step_deg, kMinPitchDeg, kMaxPitchDeg);
    }
    if (_input.pitch_down_s)
    {
        m_pitch_deg = std::clamp(m_pitch_deg - step_deg, kMinPitchDeg, kMaxPitchDeg);
    }
    if (_input.speed_down_q)
    {
        m_speed_mps = std::clamp(m_speed_mps - step_speed, kMinSpeedMps, kMaxSpeedMps);
    }
    if (_input.speed_up_e)
    {
        m_speed_mps = std::clamp(m_speed_mps + step_speed, kMinSpeedMps, kMaxSpeedMps);
    }
    if (_input.select_standard_1)
    {
        m_shot_settings.projectile_kind = ProjectileKind::kStandard;
    if (_settings.isPressedW) {
        pitch = pitch + budget;
    }


void Launcher::UpdateAnglesAndSpeed(const InputSnapshot& _input, float _dt)
{
    const double step_deg = static_cast<double>(_dt) * m_turn_rate_deg_per_sec;
    const double step_speed = static_cast<double>(_dt) * kSpeedAdjustRate;

    std::function<void(E_Key, double&, double, double, double)> updateKeyUsed = 
        [_input, this](E_Key k, double& v, double step, 
            double min, double max) {
        if (_input.is_key_down[(int)k]) {
            v = std::clamp(v - step, min, max);
        }
    };
    
    for (int i = 0; i < 6; i++) {
        if (i < 2) {
            updateKeyUsed(m_key_down_used[i], m_yaw_deg, step_deg,
                kMinYawDeg, kMaxYawDeg);
        }
        if (i < 4) {
            updateKeyUsed(m_key_down_used[i], m_pitch_deg, step_deg,
                kMinPitchDeg, kMaxPitchDeg);
        }
        if (i < 6) {
            updateKeyUsed(m_key_down_used[i], m_speed_mps, step_deg,
                kMinSpeedMps, kMaxSpeedMps);
        }
    }

    if (_input.select_standard_1)
    {
        m_shot_settings.projectile_kind = ProjectileKind::kStandard;
    }
    if (_input.select_heavy_2)
    {
        m_shot_settings.projectile_kind = ProjectileKind::kHeavy;
    if (_input.select_heavy_2)
    {
        m_shot_settings.projectile_kind = ProjectileKind::kHeavy;
    }
}

void Launcher::UpdateDirection()
{
    const float yaw_rad = static_cast<float>(-m_yaw_deg * DEG2RAD);
    const float pitch_rad = static_cast<float>(m_pitch_deg * DEG2RAD);

    Vector4 base = { 0 };
    base.x = dir.x;
    base.y = dir.y;
    base.z = dir.z;
    base.w = 0;
    
    base = base*MatrixRotateZ(rotaPitch);
    base = base*MatrixRotateY(rotaYaw);
    
    shotSets.direction = { base.x, base.y, base.z };
    
    //shotSets.direction.x = cosf(rotaYaw) * cosf(rotaPitch);
    //shotSets.direction.y = sinf(rotaPitch);
    //shotSets.direction.z = sinf(rotaYaw) * cosf(rotaPitch);

    return shotSets.direction;
}


void Launcher::draw(InputSnapshot _snapshot, float _dt)
{
    //TODO draw launcher
    Vector3 startPoint = { -5.0f, 0.75f, 0.0f };
    aim(_snapshot, _dt);
    cyclone::Vector3 launcherDir = shotSettings().direction;
    double lengthLine = 10;
    Vector3 movePoint =
        Vector3(
            startPoint.x + launcherDir.x * lengthLine,
            startPoint.y + launcherDir.y * lengthLine,
            startPoint.z + launcherDir.z * lengthLine
        );

    DrawLine3D(startPoint, movePoint, RED);
    DrawCube(startPoint, 0.5f, 1.5f, 0.5f, BLUE);
    const Vector3 initial_direction{ 1.0f, 0.0f, 0.0f };
    const Matrix rotation = MatrixMultiply(
        MatrixRotateZ(pitch_rad),
        MatrixRotateY(yaw_rad));
    const Vector3 rotated_direction = Vector3Transform(initial_direction, rotation);

    cyclone::Vector3 direction(
        rotated_direction.x,
        rotated_direction.y,
        rotated_direction.z);
    if (direction.squareMagnitude() > 0.0)
    {
        direction.normalise();
    }
    m_shot_settings.direction = direction;
}

void Launcher::Draw() const
{
    const ::Vector3 start_point{ -8.0f, 1.0f, 0.0f };
    const cyclone::Vector3& direction = m_shot_settings.direction;
    constexpr float line_length = 10.0f;
    const ::Vector3 end_point{
        start_point.x + static_cast<float>(direction.x) * line_length,
        start_point.y + static_cast<float>(direction.y) * line_length,
        start_point.z + static_cast<float>(direction.z) * line_length
    };

    DrawLine3D(start_point, end_point, RED);
    DrawCube(start_point, 0.5f, 1.5f, 0.5f, BLUE);
}