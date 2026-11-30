#ifndef SIEGELAB_LIBRARY_INPUTCONTROLLER_H_
#define SIEGELAB_LIBRARY_INPUTCONTROLLER_H_

#include "raylib.h"

enum class E_Key {
	A,
	D,
	W,
	S,
	Q,
	E,
	ONE,
	TWO,
	SPACE,
	R,
	Count
};

int g_keyLinks[(int)E_Key::Count] = { 
	KEY_A, KEY_D, KEY_W, KEY_S,
	KEY_Q, KEY_E, KEY_ONE, KEY_TWO, KEY_SPACE, KEY_R
};

struct InputSnapshot
{
	bool    right_mouse_down = false;
	Vector2 mouse_delta{ 0.0f, 0.0f };

	bool is_key_down[(int)E_Key::Count] = { false };
	bool is_key_pressed[(int)E_Key::Count] = { false };



	//bool    reset_camera = false;

	//bool    move_left_a = false;
	//bool    move_right_d = false;
	//bool    pitch_up_w = false;
	//bool    pitch_down_s = false;
	//bool    speed_down_q = false;
	//bool    speed_up_e = false;

	//bool    select_standard_1 = false;
	//bool    select_heavy_2 = false;
	//bool    fire_pressed_space = false;
};

class InputController
{
public:
	InputSnapshot capture() const;
};

#endif