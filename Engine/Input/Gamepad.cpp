#include "Gamepad.hpp"

using namespace VSGE;

Gamepad::Gamepad(const std::string& name) :
	btnHold{},
	axisValues{},
	name(name)
{

}

const std::string& Gamepad::GetName() const
{
	return name;
}

void Gamepad::SetButtonHold(GamepadButton btn, bool hold)
{
	if (btn < 0 || btn >= GAMEPAD_MAX_BUTTONS)
		return;

	btnHold[btn] = hold;
}

bool Gamepad::IsButtonHold(GamepadButton btn) const
{
	if (btn < 0 || btn >= GAMEPAD_MAX_BUTTONS)
		return false;

	return btnHold[btn];
}

void Gamepad::SetAxisNormalizedValue(GamepadAxis axis, float value)
{
	if (axis < 0 || axis >= GAMEPAD_MAX_AXIS)
		return;

	axisValues[axis] = value;
}

float Gamepad::GetAxisValue(GamepadAxis axis) const
{
	if (axis < 0 || axis >= GAMEPAD_MAX_AXIS)
		return 0;

	return axisValues[axis];
}