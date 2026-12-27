#include "EntityScriptComponent.hpp"
#include <MonoScripting/MonoScriptingLayer.hpp>
#include <MonoScripting/Api/ApiConstructors.hpp>

#include "string.h"

using namespace VSGE;

EntityScriptComponent::EntityScriptComponent() {
	_script_instance = new MonoScriptInstance;
}

EntityScriptComponent::~EntityScriptComponent() {
	SAFE_RELEASE(_script_instance)
}

void EntityScriptComponent::SetClassName(const std::string& class_name) {
	if (_class_name != class_name) {
		_class_name = class_name;
		LoadFields();
	}
}

void EntityScriptComponent::LoadFields() {
	_fields.clear();

	MonoScriptBlob* blob = MonoScriptingLayer::Get()->GetScriptsBlob();
	MonoClassDesc* class_desc = blob->GetMonoClassDesc(_class_name);

	if (class_desc == nullptr)
		return;

	for (auto& field_desc : class_desc->GetFields()) {
		if (field_desc->GetVisibility() == FIELD_PRIVATE)
			continue;
		MonoScriptField field(field_desc);
		_fields.push_back(field);
	}
}

const std::string& EntityScriptComponent::GetClassName() {
	return _class_name;
}

MonoScriptInstance* EntityScriptComponent::GetInstance() {
	return _script_instance;
}

std::vector<MonoScriptField>& EntityScriptComponent::GetFields() {
	return _fields;
}

MonoScriptField* EntityScriptComponent::GetFieldByNameType(const std::string& field_name, ValueType type) {
	for (auto& field : _fields) {
		if (field.GetDesc()->GetName() == field_name && field.GetDesc()->GetValueType() == type)
			return &field;
	}
	return nullptr;
}

void EntityScriptComponent::Init() 
{
	EntityScriptComponent* _this = this;
	_script_instance->CreateClassByName(_class_name);
	_script_instance->CallDefaultConstructor();
	_script_instance->SetValuePtrToField("entity_ptr", &_entity);
	_script_instance->SetValuePtrToField("script_ptr", &_this);

	for (auto& field : _fields) {
		MonoClassFieldDesc* desc = field.GetDesc();
		if (desc->GetValueType() != VALUE_TYPE_STRING) {
			Variant& val = field.GetValue();
			_script_instance->SetValuePtrToField(desc->GetName(), val.GetValuePtr());
		} else {
			MonoString* mono_string = MonoScriptingLayer::Get()->CreateMonoString(field.GetStringValue());
			_script_instance->SetValuePtrToField(desc->GetName(), mono_string);
		}
	}
}

void EntityScriptComponent::OnStart() {
	_script_instance->CallOnStart();
}

void EntityScriptComponent::OnDestroy() {
	_script_instance->CallOnDestroy();
}

void EntityScriptComponent::OnUpdate() {
	_script_instance->CallOnUpdate();
}

void EntityScriptComponent::OnActivate() {
	_script_instance->CallOnActivate();
}

void EntityScriptComponent::OnDeactivate() {
	_script_instance->CallOnDeactivate();
}

void EntityScriptComponent::OnTriggerStay(IEntityComponent* component) {
	if (IsActive()) {
		MonoObject* comp = MakeEntityComponent(component);
		_script_instance->CallOnTriggerStay(comp);
	}
}

void EntityScriptComponent::OnTriggerEnter(IEntityComponent* component) {
	if (IsActive()) {
		MonoObject* comp = MakeEntityComponent(component);
		_script_instance->CallOnTriggerEnter(comp);
	}
}

void EntityScriptComponent::OnTriggerExit(IEntityComponent* component) {
	if (IsActive()) {
		MonoObject* comp = MakeEntityComponent(component);
		_script_instance->CallOnTriggerExit(comp);
	}
}

void EntityScriptComponent::OnScriptChanged(int step) {
	if (step == 0) {
		// Save all field descriptions, because they will be destroyed next
		// THIS IS TOTAL SHIT
		for (auto& field : _fields) {
			MonoClassFieldDesc* temp_desc = new MonoClassFieldDesc(
				field.GetDesc()->GetName(), 
				field.GetDesc()->GetValueType());
			field.SetDesc(temp_desc);
		}
	}
	else {
		// Save all current field data
		std::vector<MonoScriptField> temp_fields;
		for (auto& field : _fields) {
			temp_fields.push_back(field);
		}

		// Clear all current fields data and reload from _class_name
		LoadFields();

		// Copy values for fields that not changed
		for (auto& field : temp_fields) {
			//find field with this name and type
			MonoScriptField* pfield = GetFieldByNameType(field.GetDesc()->GetName(), field.GetDesc()->GetValueType());
			if (pfield) {
				pfield->GetValue().SetData(
					field.GetDesc()->GetValueType(),
					*((MultitypeData*)field.GetValue().GetValuePtr())
				);
				pfield->GetStringValue() = field.GetStringValue();
			}
			delete field.GetDesc();
		}
	}
}

void EntityScriptComponent::Serialize(ByteSerialize& serializer) {
	serializer.Serialize(GetClassName());
	serializer.Serialize((uint32)_fields.size());
	for (auto& field : _fields) {
		serializer.Serialize(field.GetDesc()->GetName());
		serializer.Serialize(field.GetDesc()->GetValueType());
		if (field.GetDesc()->GetValueType() != VALUE_TYPE_STRING)
			serializer.WriteBytes(field.GetValue().GetValuePtr(), sizeof(MultitypeData));
		else
			serializer.Serialize(field.GetStringValue());
	}
}
void EntityScriptComponent::Deserialize(ByteSolver& solver) {
	SetClassName(solver.ReadNextString());
	uint32 fields_count = solver.GetValue<uint32>();
	for (uint32 i = 0; i < fields_count; i++) {
		std::string field_name = solver.ReadNextString();
		ValueType type = solver.GetValue<ValueType>();
		MonoScriptField* field = GetFieldByNameType(field_name, type);
		// We should read field value, even if field in class is absent
		if (type != VALUE_TYPE_STRING) {
			MultitypeData data = solver.GetValue<MultitypeData>();
			if (field)
				field->GetValue().SetData(type, data);
		}
		else {
			std::string strValue = solver.ReadNextString();
			if (field)
				field->GetStringValue() = strValue;
		}
	}
}