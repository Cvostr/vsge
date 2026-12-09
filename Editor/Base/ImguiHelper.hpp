#pragma once

#include <Math/Vec4.hpp>
#include <Math/Vec3.hpp>
#include <Math/Color.hpp>
#include <string>

namespace VSGEditor {
	bool DrawVec4Control(const std::string& text, Vec4& value, bool drag = false);
	bool DrawVec3Control(const std::string& text, Vec3& value, bool drag = false);
	bool DrawVec2Control(const std::string& text, Vec2& value, bool drag = false);
	bool DrawVec2iControl(const std::string& text, Vec2i& value, bool drag = false);
	bool DrawColorControl(const std::string& text, VSGE::Color& value);
	bool DrawFloatControl(const std::string& text, float& value);
	bool DrawDoubleControl(const std::string& text, double& value);
	bool DrawIntControl(const std::string& text, int& value);
	bool DrawCheckboxControl(const std::string& text, bool& value);
	bool DrawStringControl(const std::string& text, std::string& value);
	bool DrawComboControl(const std::string& text, const std::string& current);
}