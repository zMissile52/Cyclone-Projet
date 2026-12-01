#include "Launcher.h"

#include <algorithm>
#include <iostream>
#include <functional>

#include "raymath.h"

namespace
{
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

    struct AjustValue{
        E_Key key;
        double& v; 
        double step;
        double min; 
        double max;
    };

    AjustValue valueTab[nbKeysDown] = {
        { E_Key::A,m_yaw_deg, - step_deg, kMinYawDeg, kMaxYawDeg },
        { E_Key::D,m_yaw_deg, step_deg, kMinYawDeg, kMaxYawDeg },
        { E_Key::W,m_pitch_deg, step_deg, kMinPitchDeg, kMaxPitchDeg },
        { E_Key::S,m_pitch_deg, - step_deg, kMinPitchDeg, kMaxPitchDeg },
        { E_Key::Q,m_speed_mps, step_speed, kMinSpeedMps, kMaxSpeedMps },
        { E_Key::E,m_speed_mps, step_speed, kMinSpeedMps, kMaxSpeedMps },
    };

    std::function<void(AjustValue)> updateKeyUsed = 
        [_input, this](AjustValue _value) {
        if (_input.is_key_down[(int)_value.key]) {
            _value.v = std::clamp(
                _value.v + _value.step, _value.min, _value.max);
        }
    };
    
    for (int i = 0; i < nbKeysDown; i++) {
        updateKeyUsed(valueTab[i]);
    }
    UpdateProjectKind(_input);


}

void Launcher::UpdateProjectKind(const InputSnapshot& _input)
{       
    if (_input.is_key_pressed[(int)E_Key::ONE])
    {
        m_shot_settings.projectile_kind = ProjectileKind::kStandard;
    }
    if (_input.is_key_pressed[(int)E_Key::TWO])
    {
        m_shot_settings.projectile_kind = ProjectileKind::kHeavy;
    }
}

void Launcher::UpdateDirection()
{
    const float yaw_rad = static_cast<float>(-m_yaw_deg * DEG2RAD);
    const float pitch_rad = static_cast<float>(m_pitch_deg * DEG2RAD);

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
    const ::Vector3 start_point{ -5.25f, 0.75f, 0.0f };
    const cyclone::Vector3& direction = m_shot_settings.direction;
    DrawCube(start_point, 0.5f, 1.5f, 0.5f, BLUE);
}