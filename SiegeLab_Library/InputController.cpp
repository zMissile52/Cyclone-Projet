#include "InputController.h"

InputSnapshot InputController::Capture() const
{
	InputSnapshot snapshot{};
	snapshot.right_mouse_down = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
	snapshot.mouse_delta = GetMouseDelta();

	for (int i = 0; i < (int)E_Key::Count; i++) {
		if (IsKeyPressed(g_keyLinks[i])) {
			snapshot.is_key_pressed[i] = true;
		}
		if (IsKeyDown(g_keyLinks[i])) {
			snapshot.is_key_down[i] = true;
		}
	}

	snapshot.reset_camera = IsKeyPressed(KEY_R);
	snapshot.fire_pressed_space = IsKeyPressed(KEY_SPACE);
	return snapshot;
}