#include "ResourcePickWindow.hpp"
#include <Resources/ResourceCache.hpp>
#include <ImageBtnText.h>
#include "../EditorLayers/ImGuiLayer.hpp"
#include "../Misc/Thumbnails.hpp"
#include "../Misc/VkMaterialsThumbnails.hpp"
#include "MonoScripting/MonoScriptStorage.hpp"

using namespace VSGEditor;
using namespace VSGE;

ResourcePickerWindow::ResourcePickerWindow() {
    SetSize(600, 600);
    _showCloseCross = true;
    _allow_empty_resource = false;
    reference = nullptr;
    script_reference = nullptr;
    resourceType = RESOURCE_TYPE_NONE;
    _changed = false;
}

void ResourcePickerWindow::OnDrawWindow() 
{
    if (Draw("Select")) {
        
        if (reference)
            DrawResourcePicker(resourceType);
        if (script_reference)
            DrawScriptPicker();
        
        ImGui::End();
    }
}

void ResourcePickerWindow::Show() 
{
    // Clear search field on each window open
    searchStr.clear();
    EditorWindow::Show();
}

void ResourcePickerWindow::DrawResourcePicker(ResourceType resourceType) {
    size_t resources_size = ResourceCache::Get()->GetResourcesCount();
    float width = ImGui::GetCurrentWindow()->Size.x;
    uint32 drawn_pix = 0;

    // Field for search on all window width
    ImGui::PushItemWidth(-1.0f);
    ImGui::InputText("##S", &this->searchStr);
    ImGui::PopItemWidth();

    if (_allow_empty_resource) {
        if (ImGui::Button("...", ImVec2(32, 32))) {
            reference->Unset();
            _changed = true;
            Hide();
        }
    }

    for (size_t resource_i = 0; resource_i < resources_size; resource_i++) 
    {
        Resource* resource = ResourceCache::Get()->GetResources()[resource_i];
        if (resource->GetResourceType() == resourceType) 
        {
            if (!searchStr.empty() && resource->GetName().find(searchStr) == std::string::npos)
                continue;

            if (resourceType == RESOURCE_TYPE_TEXTURE) {
                ImguiVulkanTexture* texture = TextureThumbnails::Get()->GetCheckerboardTexture();

                ImguiVulkanTexture* tex = TextureThumbnails::Get()->GetTextureResource(resource->GetDataDescription().file_path);
                if (tex)
                    texture = tex;

                if (texture) {
                    unsigned int pix = 0;
                    bool hovered = false;
                    bool clicked = ImageButtonWithText((void*)texture->imtexture, resource->GetName().c_str(),
                        &pix, &hovered, ImVec2(64, 64),
                        ImVec2(0, 0),
                        ImVec2(1, 1),
                        -1,
                        ImVec4(0, 0, 0, 0),
                        ImVec4(1, 1, 1, 1),
                        resource_i);
                    if (clicked) {
                        SetResourceToReference(resource);
                    }

                    //Summarize pixels
                    drawn_pix += pix;
                    //If we have enough space
                    if ((width - drawn_pix) > 256)
                        //Then draw next in same line
                        ImGui::SameLine();
                    else
                        drawn_pix = 0;
                }
            }
            else if (resourceType == RESOURCE_TYPE_MATERIAL) {
                ImTextureID texture = TextureThumbnails::Get()->GetCheckerboardTexture()->imtexture;

                if (resource->GetState() != RESOURCE_STATE_READY) {
                    resource->Load();
                }

                ImTextureID thumb = VkMaterialsThumbnails::Get()->GetMaterialThumbnailTexture(resource->getId());
                if (resource->IsReady())
                    VkMaterialsThumbnails::Get()->CreateThumbnail(resource);
                if (thumb)
                    texture = thumb;


                if (texture) {
                    unsigned int pix = 0;
                    bool hovered = false;
                    bool clicked = ImageButtonWithText((void*)texture, resource->GetName().c_str(), &pix, &hovered, ImVec2(64, 64));
                    if (clicked) {
                        SetResourceToReference(resource);
                    }

                    //Summarize pixels
                    drawn_pix += pix;
                    //If we have enough space
                    if ((width - drawn_pix) > 256)
                        //Then draw next in same line
                        ImGui::SameLine();
                    else
                        drawn_pix = 0;
                }
            }
            else if (ImGui::Button(resource->GetName().c_str())) {
                SetResourceToReference(resource);
            }
        }
    }
}
void ResourcePickerWindow::DrawScriptPicker() 
{
    MonoScriptStorage* storage = MonoScriptStorage::Get();

    // Field for search on all window width
    ImGui::PushItemWidth(-1.0f);
    ImGui::InputText("##S", &this->searchStr);
    ImGui::PopItemWidth();

    for (auto& script : storage->GetScripts()) 
    {
        const std::string& className = script->GetClassName();

        if (!searchStr.empty() && className.find(searchStr) == std::string::npos)
            continue;

        if (ImGui::Button(className.c_str())) {
            script_reference->SetClassName(className);
            Hide();
        }
    }
}

void ResourcePickerWindow::SetResourceType(VSGE::ResourceType type)
{
    resourceType = type;
}

void ResourcePickerWindow::SetResourceToReference(Resource* resource) {
    reference->SetResource(resource->getId());
    _changed = true;
    Hide();
}

void ResourcePickerWindow::SetResourceToReference(const std::string& resource_name) {
    reference->SetResource(resource_name);
    Hide();
}

void ResourcePickerWindow::SetAllowEmptyResource(bool empty_resource) {
    _allow_empty_resource = empty_resource;
}

void ResourcePickerWindow::SetResourceReference(VSGE::ResourceReference* reference) {
    this->reference = reference;
    script_reference = nullptr;
    _changed = false;
}

void ResourcePickerWindow::SetScriptReference(VSGE::EntityScriptComponent* script) {
    script_reference = script;
    reference = nullptr;
}

bool ResourcePickerWindow::IsChanged(VSGE::ResourceReference* reference)
{
    if (reference == this->reference) {
        bool saved = _changed;
        _changed = false;
        return saved;
    }

    return false;
}