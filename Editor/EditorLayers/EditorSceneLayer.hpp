#pragma once

#include <Engine/ApplicationLayer.hpp>
#include <Scene/Scene.hpp>
#include <Scene/Camera.hpp>
#include <Resources/ResourceCache.hpp>
#include <Engine/WindowEvent.hpp>
#include <Core/Logger.hpp>
#include <MonoScripting/MonoScriptCompile.hpp>
#include <Scene/SceneLayer.hpp>
#include <Base/Project.hpp>
#include <Math/Ray.hpp>
#include <Base/Events.hpp>
#include <mpi/Filesystem/FilesystemWatcher.hpp>
#include <Misc/TerrainThreadedEditor.hpp>

namespace VSGEditor {

	class EditorSceneLayer : public VSGE::IApplicationLayer {
	private:
		static EditorSceneLayer* _this;

	public:

		EditorSceneLayer();
		~EditorSceneLayer();

		static EditorSceneLayer* Get() {
			return _this;
		}

		void OnAttach();
		void OnUpdate();
		void OnDetach();

		void PlayScene();
		void PauseScene();
		void StopScene();
	};
}