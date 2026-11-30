#include "ToolbarWindow.hpp"
#include "../EditorLayers/ImGuiLayer.hpp"
#include "../EditorLayers/EditorLayer.hpp"
#include "../EditorLayers/EditorSceneLayer.hpp"
#include <Scene/SceneLayer.hpp>
#include <Engine/Application.hpp>
#include <ImGuizmo.h>
#include <Misc/EditorIcons.hpp>
#include <mpi/Desktop/Dialog.hpp>
#include <exception>

using namespace VSGEditor;

#define BTN_SIZE 30

void ToolbarWindow::OnDrawWindow() {
    VSGE::Application* app = VSGE::Application::Get();
    VSGE::SceneLayer* scene_layer = app->GetLayer<VSGE::SceneLayer>();
    EditorSceneLayer* editorSceneLayer = app->GetLayer<EditorSceneLayer>();

    if (Draw("Toolbar" , ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoMove | 
        ImGuiWindowFlags_NoResize | 
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoScrollWithMouse
        )) {
        
        if (ImGui::ImageButton(EditorIcons::Get()->GetTranslateIcon(), ImVec2(BTN_SIZE, BTN_SIZE))) {
            EditorLayer::Get()->SetTransformMode(ImGuizmo::OPERATION::TRANSLATE);
        }
        ImGui::SameLine();
        if (ImGui::ImageButton(EditorIcons::Get()->GetScaleIcon(), ImVec2(BTN_SIZE, BTN_SIZE))) {
            EditorLayer::Get()->SetTransformMode(ImGuizmo::OPERATION::SCALE);
        }
        ImGui::SameLine();
        if (ImGui::ImageButton(EditorIcons::Get()->GetRotateIcon(), ImVec2(BTN_SIZE, BTN_SIZE))) {
            EditorLayer::Get()->SetTransformMode(ImGuizmo::OPERATION::ROTATE);
        }

        ImGui::SameLine();
        if (!scene_layer->IsSceneRunning()) {
            ImGui::SetCursorPos(ImVec2(ImGui::GetWindowWidth() / 2, ImGui::GetCursorPosY()));
            if (ImGui::ImageButton(EditorIcons::Get()->GetPlayIcon(), ImVec2(BTN_SIZE, BTN_SIZE))) {
                editorSceneLayer->PlayScene();
            }
        }
        else {
            ImGui::SetCursorPos(ImVec2(ImGui::GetWindowWidth() / 2 - BTN_SIZE / 2, ImGui::GetCursorPosY()));
            if (ImGui::ImageButton(EditorIcons::Get()->GetPauseIcon(), ImVec2(BTN_SIZE, BTN_SIZE))) {
                editorSceneLayer->PauseScene();
            }
            ImGui::SameLine();
            if (ImGui::ImageButton(EditorIcons::Get()->GetStopIcon(), ImVec2(BTN_SIZE, BTN_SIZE))) {
                editorSceneLayer->StopScene();
            }
        }

        ImGui::End();
    }
    
    SetSize(app->GetWindow().GetWindowWidth(), TOOLBAR_WINDOW_HEIGHT);
}

ToolbarWindow::ToolbarWindow() {
    SetPos(0, 24);
}