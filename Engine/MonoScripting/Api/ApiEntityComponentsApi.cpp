#include "ApiBindings.hpp"
#include <Scene/IEntityComponent.hpp>
#include <MonoScripting/MonoScriptingLayer.hpp>
#include "ApiConstructors.hpp"

using namespace VSGE;

static void SetActive(void* ptr, bool active) {
	((IEntityComponent*)ptr)->SetActive(active);
}

static bool IsActive(void* ptr) {
	return ((IEntityComponent*)ptr)->IsActive();
}

static void* GetEntity(void* ptr) {
	return ((IEntityComponent*)ptr)->GetEntity();
}

static EntityComponentType GetType(void* ptr) {
	return ((IEntityComponent*)ptr)->GetType();
}

MonoObject* VSGE::MakeEntityComponent(MonoClass* entityComponentClass, IEntityComponent* component)
{
	MonoObject* obj = mono_object_new(MonoScriptingLayer::Get()->GetDomain(), entityComponentClass);
	MonoClassField* fieldDesc = mono_class_get_field_from_name(entityComponentClass, "handle");
	mono_field_set_value(obj, fieldDesc, &component);
	return obj;
}

MonoObject* VSGE::MakeEntityComponent(IEntityComponent* component)
{
	MonoClass* entityClass;
	switch (component->GetType())
	{
	case ENTITY_COMPONENT_RIGIDBODY:
		entityClass = MonoScriptingLayer::Get()->GetScriptsBlob()->GetApiClass("RigidBodyComponent");
		return MakeEntityComponent(entityClass, component);
	case ENTITY_COMPONENT_COLLIDER:
		entityClass = MonoScriptingLayer::Get()->GetScriptsBlob()->GetApiClass("ColliderComponent");
		return MakeEntityComponent(entityClass, component);
	case ENTITY_COMPONENT_CHARACTER_CONTROLLER:
		entityClass = MonoScriptingLayer::Get()->GetScriptsBlob()->GetApiClass("CharacterControllerComponent");
		return MakeEntityComponent(entityClass, component);
	}

	return nullptr;
}

void VSGE::BindEntityComponentsApi() {
	MonoScriptingLayer::AddInternalCall("EntityComponent::i_SetActive(ulong,bool)", SetActive);
	MonoScriptingLayer::AddInternalCall("EntityComponent::i_IsActive(ulong)", IsActive);
	MonoScriptingLayer::AddInternalCall("EntityComponent::i_GetEntity(ulong)", GetEntity);
	MonoScriptingLayer::AddInternalCall("EntityComponent::i_GetType(ulong)", GetType);

	BindLightsource();
	BindAudiosource();
	BindAnimator();
	BindRigidbody();
	BindCollider();
	BindCamera();
	BindMaterial();
	BindMesh();
	BindCharacterController();
	BindParticleEmitter();
	BindEnvProbe();
}