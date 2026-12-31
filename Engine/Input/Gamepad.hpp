#pragma once

#include "InputConstants.hpp"
#include <string>

#define GAMEPAD_MAX_BUTTONS 30
#define GAMEPAD_MAX_AXIS 10

namespace VSGE {
	class Gamepad {
	private:
		bool btnHold[GAMEPAD_MAX_BUTTONS];
		float axisValues[GAMEPAD_MAX_AXIS];

		std::string name;
	public:
		Gamepad(const std::string& name);

		const std::string& GetName() const;

		void SetButtonHold(GamepadButton btn, bool hold);
		bool IsButtonHold(GamepadButton btn) const;

		void SetAxisNormalizedValue(GamepadAxis axis, float value);
		float GetAxisValue(GamepadAxis axis) const;
	};
}