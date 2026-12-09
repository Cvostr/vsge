#include "ImguiHelper.hpp"
#include <imgui.h>
#include <imgui_internal.h>
#include <imgui_stdlib.h>

using namespace VSGEditor;

void LabelEx(const char* label) {
	ImGuiWindow* window = ImGui::GetCurrentWindow();
	const ImVec2 lineStart = ImGui::GetCursorScreenPos();
	const ImGuiStyle& style = ImGui::GetStyle();
	float fullWidth = ImGui::GetContentRegionAvail().x;
	float itemWidth = fullWidth * 0.6f;
	ImVec2 textSize = ImGui::CalcTextSize(label);
	ImRect textRect;
	textRect.Min = ImGui::GetCursorScreenPos();
	textRect.Max = textRect.Min;
	textRect.Max.x += fullWidth - itemWidth;
	textRect.Max.y += textSize.y;

	ImGui::SetCursorScreenPos(textRect.Min);

	ImGui::AlignTextToFramePadding();
	textRect.Min.y += window->DC.CurrLineTextBaseOffset;
	textRect.Max.y += window->DC.CurrLineTextBaseOffset;

	ImGui::ItemSize(textRect);
	if (ImGui::ItemAdd(textRect, window->GetID(label)))
	{
		ImGui::RenderTextEllipsis(ImGui::GetWindowDrawList(),
			textRect.Min, textRect.Max, textRect.Max.x,
			textRect.Max.x, label, nullptr, &textSize);

		if (textRect.GetWidth() < textSize.x && ImGui::IsItemHovered())
			ImGui::SetTooltip("%s", label);
	}

	ImVec2 new_pos = textRect.Max;
	new_pos.y -= textSize.y + window->DC.CurrLineTextBaseOffset;
	ImGui::SetCursorScreenPos(new_pos);
	ImGui::SameLine();
	ImGui::SetNextItemWidth(itemWidth);
}

void DrawControlHeader(const std::string& title) {
	LabelEx(title.c_str());
	ImGui::SameLine();
	ImGui::PushID(title.c_str());
}

bool VSGEditor::DrawVec4Control(const std::string& text, Vec4& value, bool drag) {
	bool result;
	DrawControlHeader(text);
	if (drag)
		result = ImGui::DragFloat4("##v", &value.x);
	else
		result = ImGui::InputFloat4("##v", &value.x);
	ImGui::PopID();
	return result;
}

bool VSGEditor::DrawVec3Control(const std::string& text, Vec3& value, bool drag) {
	bool result;
	DrawControlHeader(text);
	if(drag)
		result = ImGui::DragFloat3("##v", &value.x);
	else
		result = ImGui::InputFloat3("##v", &value.x);
	ImGui::PopID();
	return result;
}

bool VSGEditor::DrawVec2Control(const std::string& text, Vec2& value, bool drag) {
	bool result;
	DrawControlHeader(text);
	if (drag)
		result = ImGui::DragFloat2("##v", &value.x);
	else
		result = ImGui::InputFloat2("##v", &value.x);
	ImGui::PopID();
	return result;
}

bool VSGEditor::DrawVec2iControl(const std::string& text, Vec2i& value, bool drag) {
	bool result;
	DrawControlHeader(text);
	if (drag)
		result = ImGui::DragInt2("##v", &value.x);
	else
		result = ImGui::InputInt2("##v", &value.x);
	ImGui::PopID();
	return result;
}

bool VSGEditor::DrawColorControl(const std::string& text, VSGE::Color& value) {
	bool res;
	DrawControlHeader(text);
	res = ImGui::ColorEdit3("##v", &value.r);
	ImGui::PopID();
	return res;
}

bool VSGEditor::DrawFloatControl(const std::string& text, float& value) {
	bool res;
	DrawControlHeader(text);
	res = ImGui::InputFloat("##v", &value);
	ImGui::PopID();
	return res;
}

bool VSGEditor::DrawDoubleControl(const std::string& text, double& value) {
	bool res;
	DrawControlHeader(text);
	res = ImGui::InputDouble("##v", &value);
	ImGui::PopID();
	return res;
}

bool VSGEditor::DrawIntControl(const std::string& text, int& value) {
	bool res;
	DrawControlHeader(text);
	res = ImGui::InputInt("##v", &value);
	ImGui::PopID();
	return res;
}

bool VSGEditor::DrawCheckboxControl(const std::string& text, bool& value) {
	bool res;
	DrawControlHeader(text);
	res = ImGui::Checkbox("##v", &value);
	ImGui::PopID();
	return res;
}

bool VSGEditor::DrawStringControl(const std::string& text, std::string& value) {
	bool result;
	DrawControlHeader(text);
	result = ImGui::InputText("##v", &value);
	ImGui::PopID();
	return result;
}

bool VSGEditor::DrawComboControl(const std::string& text, const std::string& current) {
	LabelEx(text.c_str());
	ImGui::SameLine();
	std::string id = "##" + text;
	bool result = ImGui::BeginCombo(id.c_str(), current.c_str());
	return result;
}