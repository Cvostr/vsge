#include "VariantInput.hpp"
#include <imgui.h>
#include <Base/ImguiHelper.hpp>

using namespace VSGEditor;
using namespace ImGui;

bool VSGEditor::DrawVariantInput(const std::string& label, Variant& value) 
{
	bool result = false;
	const char* label_s = label.c_str();
	switch (value.GetType()) {
	case VALUE_TYPE_INT32:
		result = DrawIntControl(label_s, value.GetValue<int>());
		break;
	case VALUE_TYPE_FLOAT:
		result = DrawFloatControl(label_s, value.GetValue<float>());
		break;
	case VALUE_TYPE_DOUBLE:
		result = DrawDoubleControl(label_s, value.GetValue<double>());
		break;
	case VALUE_TYPE_BOOL:
		result = DrawCheckboxControl(label_s, value.GetValue<bool>());
		break;
	case VALUE_TYPE_VEC3F:
		result = DrawVec3Control(label_s, value.GetValue<Vec3>());
		break;
	case VALUE_TYPE_VEC3I:
		result = InputInt3(label_s, (int*)&value.GetValue<Vec3i>());
		break;
	case VALUE_TYPE_VEC2F:
		result = DrawVec2Control(label_s, value.GetValue<Vec2>());
		break;
	case VALUE_TYPE_VEC2I:
		result = DrawVec2iControl(label_s, value.GetValue<Vec2i>());
		break;
	case VALUE_TYPE_VEC4F:
		result = DrawVec4Control(label_s, value.GetValue<Vec4>());
		break;
	case VALUE_TYPE_QUAT:
		result = DrawVec4Control(label_s, value.GetValue<Vec4>());
		break;
	case VALUE_TYPE_VEC4I:
		result = InputInt4(label_s, (int*)&value.GetValue<Vec4i>());
		break;
	case VALUE_TYPE_COLOR:
		result = DrawColorControl(label_s, value.GetValue<VSGE::Color>());
		break;
	}

	return result;
}