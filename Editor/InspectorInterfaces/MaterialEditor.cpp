#include "MaterialEditor.hpp"
#include "VariantInput.hpp"
#include "ResourcePicker.hpp"
#include <imgui.h>
#include <Graphics/MaterialTemplateCache.hpp>
#include <EditorLayers/EditorLayer.hpp>

using namespace VSGE;

void VSGEditor::DrawMaterialEditor(MaterialResource* material_resource) 
{
	EditorLayer* editorLayer = EditorLayer::Get();
	MaterialTemplateCache* mtemplates = MaterialTemplateCache::Get();
	Material* material = material_resource->GetMaterial();

	// Currently its not possible to detect that texture was actually changed
	// so add material as editor at any frame
	// TODO: Detect texture changes
	editorLayer->MarkResourceEdited(material_resource);

	// Load material, if it is unloaded
	if (material_resource->IsUnloaded()) {
		material_resource->Load();
		return;
	}

	if (material_resource->IsReady()) {
		// Prevent material from unloading, while editing it
		material_resource->Use();
		MaterialTemplate* _template = material->GetTemplate();
		std::string current_template_name = "";
		if (_template)
			current_template_name = _template->GetName();

		if (ImGui::BeginCombo("##Template", current_template_name.c_str())) {
			for (auto mtemplate : mtemplates->GetTemplates()) {
				bool is_selected = (current_template_name == mtemplate->GetName());
				if (ImGui::Selectable(mtemplate->GetName().c_str(), is_selected)) {
					current_template_name = mtemplate->GetName();
					material->SetTemplate(current_template_name);
					_template = material->GetTemplate();
				}
			}

			ImGui::EndCombo();
		}

		if (_template == nullptr)
			return;

		for (MaterialTexture* texture : material->GetTextures()) {
			if (texture->_name[0] != '@') {
				DrawResourcePicker(texture->_name.c_str(), texture->_resource, VSGE::RESOURCE_TYPE_TEXTURE, true);
				material->SetTexture(texture->_name, texture->_resource);
			}
		}

		for (MaterialParameter& param : material->GetParams()) {
			if (param.name[0] != '@') {
				if (DrawVariantInput(param.name, param.value)) {
					material->SetParameter(param.name, param.value);
				}
			}
		}
	}
}