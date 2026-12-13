#include "IEntityComponent.hpp"

#include "EntityComponents/MeshComponent.hpp"
#include "EntityComponents/AnimatorComponent.hpp"
#include "EntityComponents/MaterialComponent.hpp"
#include "EntityComponents/LightComponent.hpp"
#include "EntityComponents/ParticleEmitterComponent.hpp"
#include "EntityComponents/AudioSourceComponent.hpp"
#include "EntityComponents/AudioListenerComponent.hpp"
#include "EntityComponents/RigidBodyComponent.hpp"
#include "EntityComponents/ColliderComponent.hpp"
#include "EntityComponents/LightProbeComponent.hpp"
#include "EntityComponents/TerrainComponent.hpp"
#include "EntityComponents/CharacterControllerComponent.hpp"

using namespace VSGE;

IEntityComponent::IEntityComponent() :
	_active(true), 
	_entity(nullptr)
{}

void IEntityComponent::SetActive(bool active) 
{
	bool entityActive = _entity->IsActive();

	if (active && !_active && entityActive) {
		OnActivate();
	}
	else if (!active && entityActive && _active) {
		OnDeactivate();
	}

	_active = active;
}

void IEntityComponent::OnRemove()
{
	bool entityActive = _entity->IsActive();

	if (_active && entityActive)
		OnDeactivate();

	OnDestroy();
}

void IEntityComponent::OnEntityStatusChange(bool old, bool actual)
{
	if (_active == false)
		return;

	if (old == false && actual == true) {
		OnActivate();
	}
	else if (old == true && actual == false) {
		OnDeactivate();
	}
}

bool IEntityComponent::IsActive() const { 
	return _active; 
}

void IEntityComponent::SetEntity(Entity* entity) { 
	_entity = entity; 
}

Entity* IEntityComponent::GetEntity() const {
	return _entity;
}

IEntityComponent* VSGE::CreateEntityComponent(EntityComponentType type) {
	IEntityComponent* component = nullptr;

	switch (type) {
		case ENTITY_COMPONENT_MESH:
			component = new MeshComponent;
			break;
		case ENTITY_COMPONENT_MATERIAL:
			component = new MaterialComponent;
			break;
		case ENTITY_COMPONENT_ANIMATOR:
			component = new AnimatorComponent;
			break;
		case ENTITY_COMPONENT_LIGHTSOURCE:
			component = new LightsourceComponent;
			break;
		case ENTITY_COMPONENT_PARTICLE_EMITTER:
			component = new ParticleEmitterComponent;
			break;
		case ENTITY_COMPONENT_AUDIO_SOURCE:
			component = new AudioSourceComponent;
			break;
		case ENTITY_COMPONENT_RIGIDBODY:
			component = new RigidBodyComponent;
			break;
		case ENTITY_COMPONENT_COLLIDER:
			component = new ColliderComponent;
			break;
		case ENTITY_COMPONENT_AUDIO_LISTENER:
			component = new AudioListenerComponent;
			break;
		case ENTITY_COMPONENT_CAMERA:
			component = new Camera;
			break;
		case ENTITY_COMPONENT_CHARACTER_CONTROLLER:
			component = new CharacterControllerComponent;
			break;
		case ENTITY_COMPONENT_ENV_PROBE:
			component = new LightProbeComponent;
			break;
		case ENTITY_COMPONENT_TERRAIN:
			component = new TerrainComponent;
			break;
	}

	return component;
}