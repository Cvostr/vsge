#include "Entity.hpp"
#include "Scene.hpp"
#include <algorithm>
#include "EntityComponents/MeshComponent.hpp"
#include "EntityComponents/TerrainComponent.hpp"
#include "EntityComponents/AnimatorComponent.hpp"
#include <Math/MatrixTransform.hpp>
#include "SceneSerialization.hpp"
#include "string.h"

using namespace VSGE;

const Guid& Entity::GetGuid() const {
	return _id; 
}

void Entity::SetGuid(const Guid& id) { 
	_id = id; 
}

void Entity::SetScene(Scene* scene) {
	_scene = scene;
}

Scene* Entity::GetScene() const{
	return _scene;
}

void Entity::SetParent(Entity* parent) {
	_parent = parent; 
}

Entity* Entity::GetParent() const {
	return _parent; 
}

bool Entity::IsDescedant(Entity* entity) const {

	Entity* current = GetParent();

	while (current != nullptr) {

		if (current == entity) {
			return true;
		}

		current = current->GetParent();
	}

	return false;
}

void Entity::SetActive(bool active) 
{
	bool parentActive = _parent != nullptr ? _parent->IsActive() : true;
	bool oldActive = _active;

	_active = active; 

	HandleActiveStatusChange(oldActive && parentActive, active && parentActive);
}

bool Entity::IsActive() const {
	if (!GetParent())
		return _active;
	return _active && GetParent()->IsActive();
}

bool Entity::IsActiveSelf() const {
	return _active;
}

void Entity::SetStatic(bool _static) {
	this->_static = _static; 
}

bool Entity::IsStatic() const {
	return _static; 
}

ViewMask Entity::GetViewMask() const {
	return _viewMask;
}

void Entity::SetViewMask(ViewMask viewMask) {
	_viewMask = viewMask;
}

uint32 Entity::GetChildrenCount() const {
	return static_cast<uint32>(_children.size()); 
}

uint32 Entity::GetTotalChildrenCount() const {
	uint32 result = GetChildrenCount();

	for (auto child : _children) {
		result += child->GetTotalChildrenCount();
	}

	return result;
}

void Entity::RemoveChild(Entity* entityToRemove) {
	if (entityToRemove) {
		if (HasChild(entityToRemove)) {
			tEntityList::iterator it = std::remove(_children.begin(), _children.end(), entityToRemove);
			_children.erase(it, _children.end());
			entityToRemove->SetParent(nullptr);

			UpdateTransformMatrices();
			entityToRemove->UpdateTransformMatrices();

			Mat4 new_transform_mat = entityToRemove->GetLocalTransform() * _worldTransform;
			entityToRemove->SetPosition(new_transform_mat.GetPosition());
			entityToRemove->SetScale(new_transform_mat.GetScale());
			entityToRemove->SetRotation(GetRotationFromQuat(new_transform_mat));
		}
	}
}

void Entity::AddChild(Entity* entityToAdd, bool retransform)
{
	bool oldParentActive = true;
	bool newParentActive = IsActive();

	if (entityToAdd)
	{
		if (!HasChild(entityToAdd))
		{
			Entity* oldParent = entityToAdd->GetParent();
			// Check, if child already has parent
			if (oldParent) {
				// make entity orphan
				oldParent->RemoveChild(entityToAdd);
				oldParentActive = oldParent->IsActive();
			}
			// Add entity to new parent
			_children.push_back(entityToAdd);
			entityToAdd->SetParent(this);
			// Retransform entity
			if (retransform) {
				UpdateTransformMatrices();
				entityToAdd->UpdateTransformMatrices();

				Mat4 new_transform_mat = entityToAdd->GetLocalTransform() * _worldTransform.invert();
				entityToAdd->SetPosition(new_transform_mat.GetPosition());
				entityToAdd->SetScale(new_transform_mat.GetScale());
				entityToAdd->SetRotation(GetRotationFromQuat(new_transform_mat));
			}
		}

		// Perform actions on Components & Scripts after possible Active status change
		entityToAdd->HandleActiveStatusChange(oldParentActive && entityToAdd->IsActiveSelf(), entityToAdd->IsActiveSelf() && newParentActive);
	}
}

bool Entity::HasChild(Entity* entity) {
	for (auto child : _children) {
		if (entity == child)
			return true;
	}
	return false;
}

Entity* Entity::GetEntityWithName(const std::string& name) {
	for (auto child : _children) {
		if (child->GetName() == name)
			return child;
		Entity* result_from_child = child->GetEntityWithName(name);
		if (result_from_child)
			return result_from_child;
	}
	return nullptr;
}

void Entity::GetEntitiesWithName(const std::string& name, std::vector<Entity*>& vec) {
	for (auto child : _children) {
		if (child->GetName() == name)
			vec.push_back(child);
		child->GetEntitiesWithName(name, vec);
	}
}

Entity* Entity::GetEntityWithGuid(const Guid& id) {
	if (_id == id)
		return this;
	for (auto child : _children) {
		Guid g = child->GetGuid();
		if (g == id)
			return child;
		Entity* result_from_child = child->GetEntityWithGuid(id);
		if (result_from_child)
			return result_from_child;
	}
	return nullptr;
}

void Entity::SetName(const std::string& name) {
	_name = name;
}

const std::string& Entity::GetName() const {
	return _name; 
}

void Entity::Destroy() {
	// Remove child from entity's parent
	if (_parent) {
		_parent->RemoveChild(this);
	}
	// Call Destroy() on each child
	while (GetChildrenCount() > 0) {
		_children[0]->Destroy();
	}

	// Destroy all entity components
	RemoveAllComponents();

	// Destroy all scripts
	while (_scripts.size() > 0)
	{
		auto script = _scripts[0];
		auto it = std::remove(_scripts.begin(), _scripts.end(), script);
		_scripts.pop_back();

		script->OnRemove();
		SAFE_RELEASE(script)
	}

	delete this;
}

uint32 Entity::GetComponentsCount() {
	return static_cast<uint32>(_components.size()); 
}

uint32 Entity::GetScriptsCount() {
	return static_cast<uint32>(_scripts.size());
}

void Entity::AddComponent(IEntityComponent* component) {
	component->SetEntity(this);
	_components.push_back(component);
}

bool Entity::HasComponent(IEntityComponent* component) {
	for (auto _component : _components) {
		if (component == _component)
			return true;
	}
	return false;
}

void Entity::RemoveComponent(IEntityComponent* component) 
{
	if (component) {
		if (HasComponent(component)) {
			tComponentList::iterator it = std::remove(_components.begin(), _components.end(), component);
			_components.pop_back();
			component->OnRemove();
		}
	}
}

void Entity::RemoveAllComponents() 
{
	while (GetComponentsCount() > 0)
	{
		auto component = _components[0];
		RemoveComponent(component);
		SAFE_RELEASE(component)
	}
}

void Entity::AddScript(EntityScriptComponent* script) {
	script->SetEntity(this);
	_scripts.push_back(script);
}

void Entity::RemoveScript(EntityScriptComponent* script) {
	if (!script)
		return;

	auto it = std::remove(_scripts.begin(), _scripts.end(), script);
	if (it != _scripts.end()) {
		_scripts.pop_back();
		script->OnRemove();
	}
}

const Vec3& Entity::GetPosition() const { 
	return _position; 
}

const Vec3& Entity::GetScale() const {
	return _scale; 
}

const Quat& Entity::GetRotation() const {
	return _rotation; 
}

Vec3 Entity::GetRotationEuler() const {
	return _rotation.GetEulerAngles(); 
}

void Entity::SetPosition(const Vec3& position) {
	_position = position;
}
void Entity::SetScale(const Vec3& scale) {
	_scale = scale;
}
void Entity::SetRotation(const Quat& rotation) {
	_rotation = rotation;
}

const AABB& Entity::GetAABB(bool extendChildren) 
{
	MeshComponent* mesh = GetComponent<MeshComponent>();
	TerrainComponent* terrain;

	if (mesh) 
	{
		_boundingBox = mesh->GetAABB();
	}
	else if ((terrain = GetComponent<TerrainComponent>()) != nullptr) 
	{
		_boundingBox = terrain->GetAABB();
	}
	else
		_boundingBox.SetZero();

	_boundingBox.ApplyTransform(_worldTransform);
	if (extendChildren) {
		for (auto child : _children) {
			child->GetAABB();
			_boundingBox.Extend(child->GetAABB());
		}
	}

	return _boundingBox;
}

const Mat4& Entity::GetWorldTransform() const { 
	return _worldTransform; 
}

void Entity::SetWorldTransform(const Mat4& transform) { 
	_worldTransform = transform;
}

const Mat4& Entity::GetLocalTransform() const {
	return _localTransform; 
}

void Entity::SetLocalTransform(const Mat4& transform) {
	_localTransform = transform;
}

void Entity::CallOnStart() {
	for (auto component : _components) {
		if(component->IsActive())
			component->OnStart();
	}

	for (auto script : _scripts) {
		if (script->IsActive())
			script->Init();
	}

	for (auto script : _scripts) {
		if (script->IsActive())
			script->OnStart();
	}
}

void Entity::CallOnUpdate() 
{
	// We can just check self active flag, because this function is recursive
	if (_active == false)
		return; 

	for (auto component : _components) {
		if (component->IsActive())
			component->OnUpdate();
	}

	for (auto script : _scripts) {
		if (script->IsActive())
			script->OnUpdate();
	}

	for (Entity* child : _children) {
		child->CallOnUpdate();
	}
}

void Entity::CallOnStop() {
	for (auto component : _components) {
		if (component->IsActive())
			component->OnDestroy();
	}
}
void Entity::CallOnPreRender() {
	for (auto component : _components) {
		if (component->IsActive())
			component->OnPreRender();
	}
	for (auto script : _scripts) {
		if (script->IsActive())
			script->OnPreRender();
	}
}
void Entity::CallOnTriggerStay(IEntityComponent* component) {
	for (auto script : _scripts) {
		script->OnTriggerStay(component);
	}
}
void Entity::CallOnTriggerEnter(IEntityComponent* component) {
	for (auto script : _scripts) {
		script->OnTriggerEnter(component);
	}
}
void Entity::CallOnTriggerExit(IEntityComponent* component) {
	for (auto script : _scripts) {
		script->OnTriggerExit(component);
	}
}
void Entity::CallOnScriptChanged(int step) {
	for (auto script : _scripts) {
		script->OnScriptChanged(step);
	}
	for (auto child : _children) {
		child->CallOnScriptChanged(step);
	}
}

Vec3 Entity::GetAbsolutePosition() const {
	return _worldTransform.GetPosition();
}
Vec3 Entity::GetAbsoluteScale() const {
	return _worldTransform.GetScale();
}
Quat Entity::GetAbsoluteRotation() const {
	return GetRotationFromQuat(_worldTransform);
}

void Entity::SetRotationEuler(const Vec3& rotation) {
	Vec3 current = GetRotationEuler();
	if ((rotation - current).Length() < 0.5f)
		return;
	Quat q;
	q.CreateFromEulerAngles(rotation);
	SetRotation(q);
}

void Entity::UpdateTransformMatrices() {
	//Calculate local transformation matrix
	Mat4 localTransform = GetTransform(GetPosition(), GetScale(), GetRotation());
	//Set local transform matrix to entity
	SetLocalTransform(localTransform);

	Mat4 worldTransform = localTransform;
	if (GetParent()) {
		worldTransform = worldTransform * GetParent()->GetWorldTransform();
	}

	//Update entity absolute transform matrix
	SetWorldTransform(worldTransform);
}

Entity* Entity::GetRootSkinningEntity() {
	if (HasComponent<AnimatorComponent>())
		return this;

	if (_parent == nullptr)
		return nullptr;

	return _parent->GetRootSkinningEntity();
}

Entity* Entity::GetChildEntityWithLabel(const std::string& label) {
	if (label == GetName()) {
		return this;
	}
	else {
		for (auto child : _children) {
			Entity* out = child->GetChildEntityWithLabel(label);
			if (out)
				return out;
		}
	}
	return nullptr;
}

IEntityComponent** Entity::GetComponents() {
	return _components.data();
}

EntityScriptComponent** Entity::GetScripts() {
	return _scripts.data();
}

Entity* Entity::Duplicate()
{
	Entity* entity = DuplicateInternal();
	GetParent()->AddChild(entity, false);
	return entity;
}

Entity* Entity::DuplicateInternal() 
{
	Entity* new_entity = new Entity;
	new_entity->SetName(GetName());
	new_entity->SetScene(_scene);


	new_entity->SetPosition(GetPosition());
	new_entity->SetScale(GetScale());
	new_entity->SetRotation(GetRotation());

	new_entity->SetActive(_active);
	new_entity->SetStatic(_static);
	new_entity->SetViewMask(GetViewMask());

	SceneSerializer serializer;
	serializer.SetScene(_scene);

	// Copy components
	for (auto component : _components) {
		ByteSerialize ser;
		serializer.SerializeEntityComponentBinary(component, ser);
		
		ByteSolver solver(ser.GetBytes(), ser.GetSerializedSize());
		serializer.DeserializeEntityComponentBinary(new_entity, solver);
	}

	// Copy scripts
	for (auto script : _scripts) {
		ByteSerialize ser;
		script->Serialize(ser);

		ByteSolver solver(ser.GetBytes(), ser.GetSerializedSize());
		EntityScriptComponent* script_ptr = new EntityScriptComponent;
		script_ptr->Deserialize(solver);
		new_entity->AddScript(script_ptr);
	}

	// Duplicate children
	for (auto child : _children) {
		Entity* new_child = child->DuplicateInternal();
		new_entity->AddChild(new_child, false);
	}

	return new_entity;
}

void Entity::HandleActiveStatusChange(bool old, bool current)
{
	if (old == current)
		return;

	for (auto component : _components) {
		component->OnEntityStatusChange(old, current);
	}

	for (auto script : _scripts) {
		script->OnEntityStatusChange(old, current);
	}

	for (auto child : _children) {
		child->HandleActiveStatusChange(old, current);
	}
}

void Entity::ToPrefab(byte** out, uint32& size) {
	ByteSerialize serializer;
	//Write amount of objects
	uint32 objects_count = GetTotalChildrenCount() + 1;
	serializer.Serialize(objects_count);
	//Serialize objects
	SceneSerializer s_serializer;
	s_serializer.SetScene(GetScene());
	s_serializer.SerializeEntityBinary(this, serializer);
	//Copy results to buffer
	size = serializer.GetSerializedSize();
	*out = new byte[size];
	memcpy(*out, serializer.GetBytes(), size);
}