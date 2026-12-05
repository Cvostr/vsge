#include "EditorSceneLayer.hpp"

#include <Core/Time.hpp>
#include <Engine/Application.hpp>
#include <MonoScripting/MonoScriptStorage.hpp>
#include <mpi/Desktop/Dialog.hpp>
#include "../EditorLayers/EditorLayer.hpp"
#include "../EditorLayers/ImGuiLayer.hpp"
#include "Windows/InspectorWindow.hpp"

using namespace VSGEditor;
using namespace VSGE;

EditorSceneLayer* EditorSceneLayer::_this = nullptr;

EditorSceneLayer::EditorSceneLayer()
{

}

EditorSceneLayer::~EditorSceneLayer()
{

}

void EditorSceneLayer::OnAttach()
{

}

void EditorSceneLayer::OnUpdate()
{

}

void EditorSceneLayer::OnDetach()
{

}

void EditorSceneLayer::PlayScene() {
    VSGE::Application* app = VSGE::Application::Get();
    VSGE::SceneLayer* scene_layer = app->GetLayer<VSGE::SceneLayer>();

    if (!MonoScriptStorage::Get()->IsScriptingReady())
        return;

    if (MonoScriptStorage::Get()->HasCompilationErrors()) {
        Mpi::MessageDialogDesc desc;
        desc.dialogTitle = "Error starting scene!";
        desc.dialogMessage = "Script compilation error!\nFix errors in order to start scene.";
        desc.dialogType = Mpi::MESSAGE_DIALOG_TYPE_ERROR;
        Mpi::Dialog::MessageDialog(desc);
        return;
    }

    EditorLayer::Get()->SetEditorCameraMode(EDITOR_CAMERA_MODE_GAME_CAMERA);

    try {
        if (!scene_layer->IsScenePaused()) {
            //Save scene
            scene_layer->BackupScene();
        }
        //Start scene execution
        scene_layer->StartScene();
    }
    catch (const std::exception& ex) {
        StopScene();
        Mpi::MessageDialogDesc desc;
        desc.dialogTitle = "Error starting scene!";
        desc.dialogMessage = "Scene cannot be started.\nReason: " + std::string(ex.what());
        desc.dialogType = Mpi::MESSAGE_DIALOG_TYPE_ERROR;
        Mpi::Dialog::MessageDialog(desc);
    }
}
void EditorSceneLayer::PauseScene() {
    VSGE::Application* app = VSGE::Application::Get();
    VSGE::SceneLayer* scene_layer = app->GetLayer<VSGE::SceneLayer>();

    scene_layer->PauseScene();
}
void EditorSceneLayer::StopScene() {
    VSGE::Application* app = VSGE::Application::Get();
    VSGE::SceneLayer* scene_layer = app->GetLayer<VSGE::SceneLayer>();

    // Restore default time scale
    TimePerf::Get()->SetTimeScale(1.f);

    EditorLayer::Get()->SetEditorCameraMode(EDITOR_CAMERA_MODE_EDIT_CAMERA);
    scene_layer->StopScene();

    InspectorWindow* insp = ImGuiLayer::Get()->GetWindow<InspectorWindow>();
    insp->SetShowingEntity(nullptr);
    EditorLayer::Get()->SetPickedEntity(nullptr);
    // Clear scene
    scene_layer->GetMainScene()->NewScene();
    // Deserialize temp scene
    scene_layer->RestoreScene();

    EditorLayer::Get()->RecompileScriptsAfterStop();
}
