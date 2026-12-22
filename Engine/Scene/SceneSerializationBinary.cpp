#include "SceneSerialization.hpp"
#include <string>
#include <fstream>
#include <stdexcept>
#include <Core/Memory.hpp>
#include <Core/FileLoader.hpp>

using namespace VSGE;

SceneSerializer::SceneSerializer() :
	_scene(nullptr),
	_permanentScene(nullptr)
{}

void SceneSerializer::SetScene(Scene* scn) {
	_scene = scn;
}
void SceneSerializer::SetPermanentScene(Scene* scn) {
	_permanentScene = scn;
}

void SceneSerializer::SerializeBinary(const std::string& path) {
	byte* data = nullptr;
	uint32 size = 0;

	SerializeBinary(&data, size);

	std::ofstream fout(path, std::ios_base::binary);
	fout.write((const char*)data, size);
	fout.close();
}

void SceneSerializer::SerializeBinary(byte** data, uint32& size) {
	ByteSerialize serializer;

	serializer.WriteBytes("vsgebscene", 11);
	//Store environment settings
	SceneEnvironmentSettings& settings = _scene->GetEnvironmentSettings();
	serializer.Serialize(settings.GetAmbientColor());
	serializer.Serialize(settings._skybox_material.GetId());
	
	uint32 entities_count = _scene->GetEntitiesCount() + 1;
	serializer.Serialize(entities_count);

	SerializeEntityBinary(_scene->GetRootEntity(), serializer);

	size = serializer.GetSerializedSize();
	*data = new byte[size];
	Memcpy(*data, serializer.GetBytes(), size);
}

void SceneSerializer::SerializeEntityBinary(Entity* ent, ByteSerialize& serializer) {
	serializer.Serialize(ent->GetName());
	serializer.Serialize(ent->GetGuid());
	serializer.Serialize(ent->IsActiveSelf());
	serializer.Serialize(ent->IsStatic());
	serializer.Serialize(ent->GetViewMask());
	//Write parent guid
	if(ent->GetParent())
		serializer.Serialize(ent->GetParent()->GetGuid());
	else
		serializer.Serialize(ent->GetGuid());

	serializer.Serialize(ent->GetPosition());
	serializer.Serialize(ent->GetScale());
	serializer.Serialize(ent->GetRotation());
	uint32 components_count = ent->GetComponentsCount();
	uint32 scripts_count = ent->GetScriptsCount();
	uint32 children_count = ent->GetChildrenCount();
	serializer.Serialize(components_count);
	serializer.Serialize(scripts_count);
	//Serialize components
	for (uint32 comp_i = 0; comp_i < ent->GetComponentsCount(); comp_i++) {
		SerializeEntityComponentBinary(ent->GetComponents()[comp_i], serializer);
	}
	//serialize scripts
	for (uint32 script_i = 0; script_i < scripts_count; script_i++) {
		ent->GetScripts()[script_i]->Serialize(serializer);
	}
	//Serialize children
	for (uint32 child_i = 0; child_i < ent->GetChildrenCount(); child_i++) {
		SerializeEntityBinary(ent->GetChildren()[child_i], serializer);
	}
}

void SceneSerializer::SerializeEntityComponentBinary(IEntityComponent* component, ByteSerialize& serializer) {
	EntityComponentType type = component->GetType();
	serializer.Serialize(type);
	component->Serialize(serializer);
}

//DESERIALIZE

void SceneSerializer::DeserializeBinary(const std::string& path)
{
	byte* file_data = nullptr;
	uint64 file_size = 0;
	bool result = LoadFile(path, (char**)&file_data, &file_size);

	if (!result)
	{
		throw std::runtime_error("Error reading file " + path);
	}

	DeserializeBinary(file_data, file_size);
}

void SceneSerializer::DeserializeBinary(byte* data, uint32 size) 
{
	ByteSolver solver(data, size);

	std::string header = solver.ReadNextString();

	if (header != "vsgebscene") 
	{
		throw std::runtime_error("Incorrect scene header");
	}

	SceneEnvironmentSettings& settings = _scene->GetEnvironmentSettings();
	settings.SetAmbientColor(solver.GetValue<Color>());
	settings._skybox_material.SetResource(solver.GetGuid());

	uint32 entity_count = solver.GetValue<uint32>();

	if (entity_count == 0) {
		throw std::runtime_error("Zero entities in scene");
	}

	// If We have permanent scene, the _scene acts as a temporary container
	Scene* entityScene = _permanentScene ? _permanentScene : _scene;

	// Load root entity, that always first in file
	Entity* ent = new Entity;
	DeserializeEntityBinary(ent, solver);
	_scene->GetRootEntity()->RemoveChild(ent);
	delete ent;

	// Read all entities except first
	for (uint32 entity_i = 1; entity_i < entity_count; entity_i++) 
	{
		Entity* ent = new Entity;
		DeserializeEntityBinary(ent, solver);
		ent->SetScene(entityScene);
	}
}

void SceneSerializer::DeserializeEntityBinary(Entity* ent, ByteSolver& solver, Guid* parent_id, bool addToParent)
{
	ent->SetName(solver.ReadNextString());
	ent->SetGuid(solver.GetValue<Guid>());
	ent->SetActive(solver.GetValue<bool>());
	ent->SetStatic(solver.GetValue<bool>());
	ent->SetViewMask(solver.GetValue<ViewMask>());
	Guid parent = solver.GetValue<Guid>();
	ent->SetPosition(solver.GetValue<Vec3>());
	ent->SetScale(solver.GetValue<Vec3>());
	ent->SetRotation(solver.GetValue<Quat>());

	uint32 components_count = solver.GetValue<uint32>();
	uint32 scripts_count = solver.GetValue<uint32>();
	
	// Deserialize components
	for (uint32 comp_i = 0; comp_i < components_count; comp_i++) {
		DeserializeEntityComponentBinary(ent, solver);
	}

	// Deserialize scripts
	for (uint32 script_i = 0; script_i < scripts_count; script_i++) {
		EntityScriptComponent* script_ptr = new EntityScriptComponent;
		script_ptr->Deserialize(solver);
		ent->AddScript(script_ptr);
	}

	if (parent_id != nullptr) {
		*parent_id = parent;
	}

	if (addToParent) {
		// Find parent
		Entity* parent_ent = _scene->GetEntityWithGuid(parent);
		// Add child to parent without retransforming
		if (parent_ent != nullptr)
			parent_ent->AddChild(ent, false);
	}

	// Calculate local and global transform matrices after setting parent Entity
	// Overwise, they would be zero
	ent->UpdateTransformMatrices();
}

void SceneSerializer::DeserializeEntityComponentBinary(Entity* ent, ByteSolver& solver) {
	EntityComponentType component_id = solver.GetValue<EntityComponentType>();

	IEntityComponent* component = CreateEntityComponent(component_id);
	
	if (component == nullptr)
		throw std::runtime_error("CreateEntityComponent not implemented for componentId = " + std::to_string(component_id));

	component->SetEntity(ent);
	component->Deserialize(solver);

	ent->AddComponent(component);
}
