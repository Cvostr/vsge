#include "ApiConstructors.hpp"
#include "ApiBindings.hpp"
#include <MonoScripting/MonoScriptingLayer.hpp>
#include <Scene/EntityComponents/MeshComponent.hpp>
#include <Scene/EntityComponents/MaterialComponent.hpp>
#include <Scene/EntityComponents/LightComponent.hpp>
#include <Scene/EntityComponents/AudioSourceComponent.hpp>
#include <Scene/EntityComponents/RigidBodyComponent.hpp>
#include <Scene/EntityComponents/ColliderComponent.hpp>
#include <Scene/EntityComponents/AnimatorComponent.hpp>
#include <Scene/EntityComponents/ParticleEmitterComponent.hpp>
#include <Scene/EntityComponents/CharacterControllerComponent.hpp>
#include <Scene/EntityComponents/TerrainComponent.hpp>
#include <Scene/EntityComponents/LightProbeComponent.hpp>

#include <Core/Logger.hpp>

using namespace VSGE;

MonoObject* VSGE::MakeEntity(MonoClass* entityClass, Entity* entity)
{
	MonoObject* obj = mono_object_new(MonoScriptingLayer::Get()->GetDomain(), entityClass);
	MonoClassField* fieldDesc = mono_class_get_field_from_name(entityClass, "handle");
	mono_field_set_value(obj, fieldDesc, &entity);

	return obj;
}

static void* GetParent(Entity* ptr) {
	return ptr->GetParent();
}

static void AddChild(Entity* ptr, Entity* child) {
	ptr->AddChild(child);
}

static MonoArray* GetChildren(Entity* ent) 
{
	MonoClass* entityClass = MonoScriptingLayer::Get()->GetScriptsBlob()->GetApiClass("Entity");
	
	MonoArray* result = mono_array_new(MonoScriptingLayer::Get()->GetDomain(), entityClass, ent->GetChildrenCount());

	for (int32 c_i = 0; c_i < (int32) ent->GetChildrenCount(); c_i ++) 
	{
		Entity* child = ent->GetChildren()[c_i];
		MonoObject* entityObject = MakeEntity(entityClass, child);
		mono_array_setref(result, c_i, entityObject);
	}

	return result;
}

static AABB GetAABB(Entity* ptr) {
	return ptr->GetAABB();
}

static void* GetScene(Entity* ptr) {
	return ptr->GetScene();
}

static void SetActive(Entity* ptr, bool active) {
	ptr->SetActive(active);
}

static bool IsActive(Entity* ptr) {
	return ptr->IsActive();
}

static void SetName(Entity* ptr, MonoString* name) 
{
	if (ptr->GetParent() != nullptr) 
	{
		char* pName = mono_string_to_utf8(name);
		ptr->SetName(std::string(pName));
		mono_free(pName);
	}
}

static MonoString* GetName(Entity* ptr) {
	MonoScriptingLayer* layer = MonoScriptingLayer::Get();
	return mono_string_new(layer->GetDomain(), ptr->GetName().c_str());
}

static void SetPosition(Entity* ptr, Vec3 position) {
	ptr->SetPosition(position);
}

static Vec3 GetPosition(Entity* ptr) {
	return ptr->GetPosition();
}

static void SetScale(Entity* ptr, Vec3 scale) {
	ptr->SetScale(scale);
}

static Vec3 GetScale(Entity* ptr) {
	return ptr->GetScale();
}

static void SetRotation(Entity* ptr, Quat rotation) {
	ptr->SetRotation(rotation);
}

static Quat GetRotation(Entity* ptr) {
	return ptr->GetRotation();
}

static Entity* Duplicate(Entity* ptr) {
	return ptr->Duplicate();
}

static IEntityComponent* GetComponent(Entity* ent, EntityComponentType type)
{
	for (uint32 i = 0; i < ent->GetComponentsCount(); i++)
	{
		IEntityComponent* component = ent->GetComponents()[i];
		if (component->GetType() == type)
			return component;
	}

	return nullptr;
}

static IEntityComponent* AddComponent(Entity* ent, EntityComponentType type)
{
	IEntityComponent* component = CreateEntityComponent(type);
	if (component == nullptr) {
		Logger::Log(LogType::LOG_TYPE_ERROR) << "Error creating EntityComponent with typeID " << type << "\n";
		return nullptr;
	}

	ent->AddComponent(component);
	return component;
}

static void RemoveComponent(Entity* ent, EntityComponentType type)
{
	for (uint32 i = 0; i < ent->GetComponentsCount(); i++)
	{
		IEntityComponent* component = ent->GetComponents()[i];
		if (component->GetType() == type)
		{
			ent->RemoveComponent(component);
			delete component;
		}
	}
}

MonoObject* GetScript(Entity* ptr, MonoString* scriptClassName) 
{
	char* pName = mono_string_to_utf8(scriptClassName);
	std::string name = std::string(pName);
	mono_free(pName);

	for (uint32 i = 0; i < ptr->GetScriptsCount(); i++) 
	{
		EntityScriptComponent* script = ptr->GetScripts()[i];

		if (script->GetClassName() == name) 
		{
			return script->GetInstance()->GetObject();
		}
	}

	return nullptr;
}

MonoObject* AddScript(Entity* ptr, MonoString* scriptClassName)
{
	char* pName = mono_string_to_utf8(scriptClassName);
	std::string className = std::string(pName);
	mono_free(pName);

	// Check, if this class exists
	MonoScriptBlob* blob = MonoScriptingLayer::Get()->GetScriptsBlob();
	MonoClassDesc* classDesc = blob->GetMonoClassDesc(className);
	if (classDesc == nullptr)
		return nullptr;

	// Class exists, we can construct script component
	EntityScriptComponent* scriptComponent = new EntityScriptComponent;
	scriptComponent->SetClassName(className);
	ptr->AddScript(scriptComponent);

	// Create EntityScript instance
	scriptComponent->Init();
	// Call OnStart() on it
	scriptComponent->OnStart();

	return scriptComponent->GetInstance()->GetObject();
}

void VSGE::BindEntityApi() {
	MonoScriptingLayer::AddInternalCall("Entity::i_GetParent(ulong)", GetParent);
	MonoScriptingLayer::AddInternalCall("Entity::i_AddChild(ulong,ulong)", AddChild);
	MonoScriptingLayer::AddInternalCall("Entity::i_GetChildren(ulong)", GetChildren);
	MonoScriptingLayer::AddInternalCall("Entity::i_GetScene(ulong)", GetScene);
	MonoScriptingLayer::AddInternalCall("Entity::i_GetAABB(ulong)", GetAABB);

	MonoScriptingLayer::AddInternalCall("Entity::i_SetActive(ulong,bool)", SetActive);
	MonoScriptingLayer::AddInternalCall("Entity::i_IsActive(ulong)", IsActive);
	MonoScriptingLayer::AddInternalCall("Entity::i_SetName(ulong,string)", SetName);
	MonoScriptingLayer::AddInternalCall("Entity::i_GetName(ulong)", GetName);

	MonoScriptingLayer::AddInternalCall("Entity::i_SetPosition(ulong,Vec3)", SetPosition);
	MonoScriptingLayer::AddInternalCall("Entity::i_GetPosition(ulong)", GetPosition);
	MonoScriptingLayer::AddInternalCall("Entity::i_SetScale(ulong,Vec3)", SetScale);
	MonoScriptingLayer::AddInternalCall("Entity::i_GetScale(ulong)", GetScale);
	MonoScriptingLayer::AddInternalCall("Entity::i_SetRotation(ulong,Quat)", SetRotation);
	MonoScriptingLayer::AddInternalCall("Entity::i_GetRotation(ulong)", GetRotation);

	MonoScriptingLayer::AddInternalCall("Entity::i_Duplicate(ulong)", Duplicate);

	MonoScriptingLayer::AddInternalCall("Entity::i_RemoveComponent(ulong,int)", RemoveComponent);
	MonoScriptingLayer::AddInternalCall("Entity::i_GetComponent(ulong,int)", GetComponent);
	MonoScriptingLayer::AddInternalCall("Entity::i_AddComponent(ulong,int)", AddComponent);

	MonoScriptingLayer::AddInternalCall("Entity::i_GetScript(ulong,string)", GetScript);
	MonoScriptingLayer::AddInternalCall("Entity::i_AddScript(ulong,string)", AddScript);
}