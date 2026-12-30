#pragma once

#include "InputConstants.hpp"

#define GAMEPAD_MAX_BUTTONS 30
#define GAMEPAD_MAX_AXIS 10

namespace VSGE {
	class Gamepad {
	private:
		bool btnHold[GAMEPAD_MAX_BUTTONS];
		float axisValues[GAMEPAD_MAX_AXIS];

	public:
		Gamepad();

		void SetButtonHold(GamepadButton btn, bool hold);
		bool IsButtonHold(GamepadButton btn);

		void SetAxisNormalizedValue(GamepadAxis axis, float value);
		float GetAxisValue(GamepadAxis axis);
	};
}