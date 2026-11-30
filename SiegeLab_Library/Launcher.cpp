#include "Launcher.h"
#include <algorithm>
#include <iostream>
#include <functional>

#include "raylib.h"
#include "raymath.h"

void Launcher::aim(const InputSnapshot _settings, float _dt)
{

    double budget = _dt * speed_orient;//TODO mettre le multiplicateur speed * dt
    
    // azimuth
    if (_settings.isPressedD) {
        yaw = yaw - budget; 
    }
    if (_settings.isPressedA) {
        yaw = yaw + budget;
    }

    // elevation
    if (_settings.isPressedS) {
        pitch = pitch - budget;
    }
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
    }
    
}

cyclone::Vector3 Launcher::CalculDir()
{
    cyclone::Vector3 dir = { 1, 0, 0 };
    float rotaPitch = (float)pitch * DEG2RAD; // en radian
    float rotaYaw = (float)yaw * DEG2RAD;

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
}



ShotSettings& Launcher::shotSettings()
{
    
    return shotSets;
}
