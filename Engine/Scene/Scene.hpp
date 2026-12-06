#pragma once

#include "Entity.hpp"
#include "EntityComponents/AudioListenerComponent.hpp"
#include "SceneEnvironment.hpp"
#include "Physics/PhysicsWorld.hpp"
#include <map>

namespace VSGE {

	typedef std::pair<Guid, Guid> tGuidPair;

	enum SceneState {
		SCENE_STATE_LOADING,
		SCENE_STATE_IDLE,		// Scene was just loaded, not running before
		SCENE_STATE_PAUSED,
		SCENE_STATE_RUNNING
	};

	class Scene {
	private:
		Entity* _rootEntity;
		SceneEnvironmentSettings _environment_settings;
		std::queue<Entity*> _destroyQueue;
		PhysicsWorld* _physics_world;

		SceneState _state;

		void CallOnStart(Entity* entity);
		void CallOnUpdate(Entity* entity);
		void CallOnStop(Entity* entity);
		void Destroy();
	public:

		Scene();
		Scene(const Scene&) = delete;
		Scene(Scene&&) noexcept;
		~Scene();

		Scene& operator=(Scene&& other) noexcept;

		/// <summary>
		/// Clear all objects and setup new empty scene
		/// </summary>
		void NewScene();
		/// <summary>
		/// Create and add new entity to scene and assign its name
		/// </summary>
		/// <param name="name">name to set for new entity</param>
		/// <returns>pointer to new entity</returns>
		Entity* AddNewEntity(const std::string& name);
		/// <summary>
		/// Returns pointer to root entity of scene
		/// </summary>
		/// <returns>pointer to root entity</returns>
		Entity* GetRootEntity();
		/// <summary>
		/// Get count of entities in scene
		/// </summary>
		/// <returns></returns>
		uint32 GetEntitiesCount();
		/// <summary>
		/// Tries to find the entity with the given name in this entity hierarchy
		/// </summary>
		/// <param name="name"></param>
		/// <returns>pointer to entity</returns>
		Entity* GetEntityWithName(const std::string& name) const;
		/// <summary>
		/// Tries to find all entities with the given name in this entity hierarchy
		/// </summary>
		/// <param name="name">name to find</param>
		/// <returns>vector of entities</returns>
		std::vector<Entity*> GetAllEntitiesWithName(const std::string& name) const;
		/// <summary>
		/// Tries to find the entity with the given Guid in this entity hierarchy
		/// </summary>
		/// <param name="id">- guid to find</param>
		/// <returns>pointer to entity</returns>
		Entity* GetEntityWithGuid(const Guid& id);
		/// <summary>
		/// Add objects from binary prefab
		/// </summary>
		/// <param name="data">- prefab data</param>
		/// <param name="size">- prefab data size</param>
		Entity* AddFromPrefab(byte* data, uint32 size);
		/// <summary>
		/// Get AudioListener
		/// </summary>
		/// <param name="ent"></param>
		/// <returns></returns>
		AudioListenerComponent* GetAudioListener(Entity* ent = nullptr);
		/// <summary>
		/// Get environment settings of this scene
		/// </summary>
		/// <returns></returns>
		SceneEnvironmentSettings& GetEnvironmentSettings();

		PhysicsWorld* GetPhysicalWorld();
		/// <summary>
		/// Get all scene AABB
		/// </summary>
		/// <returns></returns>
		AABB GetSceneBoundingBox();
		/// <summary>
		/// Run this scene, if it is not running
		/// </summary>
		void Run();
		/// <summary>
		/// Pause scene execution, if it is currently running
		/// </summary>
		void Pause();
		/// <summary>
		/// Stop scene execution, if it is currently running
		/// Calls OnDestroy() on each Entity
		/// </summary>
		void Stop();
		/// <summary>
		/// Calls OnUpdate() on Each entity in tree if scene is running
		/// Also deletes from scene and destroys all Entities, queued for deletion by QueueEntityDestroy()
		/// </summary>
		void Update();
		/// <summary>
		/// Queue Entity for destroy in the end of this frame. (At the end of Update())
		/// </summary>
		/// <param name="entity">Pointer to entity to destroy</param>
		void QueueEntityDestroy(Entity* entity);

		bool IsSceneRunning();

		bool IsScenePaused();

		void setLoading(bool loading);

		bool isLoading();

		void GetEntitiesIntersects(const AABB& bb, std::vector<Entity*>& array, Entity* first = nullptr);
	};
}