#pragma once
#include "ShotSettings.h"
#include "InputController.h"

class Launcher
{
	friend class LauncherTest;
private:
	double yaw = 0;  //{-30, 30}; // horizontal // azimuth
	double pitch = 5;  //{5, 55}; // vertical // elevation
	double speed = 8;  //{8, 22}; // en m/s
	double speed_orient = 100;
	ShotSettings shotSets;

    double m_yaw_deg = 0.0;
    double m_pitch_deg = 5.0;
    double m_speed_mps = 8.0;
    double m_turn_rate_deg_per_sec = 90.0;
    ShotSettings m_shot_settings{};

    E_Key m_key_down_used[6] = { E_Key::A, E_Key::D,
        E_Key::W, E_Key::S, E_Key::Q, E_Key::E, };


};

