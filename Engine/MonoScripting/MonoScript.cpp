#include "MonoScript.hpp"
#include <mono/metadata/assembly.h>
#include "MonoScriptingLayer.hpp"
#include "Core/Logger.hpp"
#include <stdexcept>

using namespace VSGE;

MonoScriptInstance::MonoScriptInstance() :
    _mono_class_desc(nullptr),
    _mono_class_instance(nullptr),
    _update_method(nullptr),
    _trigger_stay_method(nullptr),
    _gchandle(0)
{

}
MonoScriptInstance::~MonoScriptInstance() {
    Release();
}

MonoMethodDesc* MonoScriptInstance::GetMethodDesc(const std::string& method) {
    // Format request string as ClassName:MethodName
    std::string method_str = _class_name + ":" + method;
    return mono_method_desc_new(method_str.c_str(), false);
}

MonoMethod* MonoScriptInstance::GetMethod(const std::string& method) {
    MonoScriptBlob* blob = MonoScriptingLayer::Get()->GetScriptsBlob();
    //get description of method
    MonoMethodDesc* desc = GetMethodDesc(method);

    if (!desc)
        return nullptr;
    // Search the method in the image
    return blob->GetMethodByDescription(desc);
}

MonoObject* MonoScriptInstance::CallMethod(MonoMethod* method_desc, void** args)
{
    MonoObject* exception = nullptr;
    MonoObject* result = CallMethod(method_desc, args, &exception);

    if (exception != nullptr) 
    {
        // Invoke ToString() on the exception object to get the full error + stack trace
        MonoString* strObject = mono_object_to_string(exception, nullptr);
        if (strObject != nullptr)
        {
            char* exc_str = mono_string_to_utf8((MonoString*) strObject);
            std::string excStr = std::string(exc_str);
            mono_free(exc_str);

            Logger::Log(LogType::LOG_TYPE_ERROR) << "Exception in script " << _class_name << "\n" 
                << excStr << "\n";
            
            // TODO: Decide, should we interrupt scene execution?
            //throw std::runtime_error(excStr);

            return nullptr;
        }

        return nullptr;
    }

    return result;
}

MonoObject* MonoScriptInstance::CallMethod(MonoMethod* method_desc, void** args, MonoObject** exception)
{
    MonoObject* result = mono_runtime_invoke(method_desc, _mono_class_instance, args, exception);
    return result;
}

bool MonoScriptInstance::CreateClassByName(const std::string& class_name) 
{
    this->_class_name = class_name;
    MonoScriptBlob* blob = MonoScriptingLayer::Get()->GetScriptsBlob();
    _mono_class_desc = blob->GetMonoClassDesc(class_name);

    if (_mono_class_desc == nullptr) {
        Logger::Log(LogType::LOG_TYPE_ERROR) << "Can't find class " << class_name << " in mono script blob";
        throw std::runtime_error("No class in bundle");
    }

    _mono_class_instance = _mono_class_desc->CreateObjectInstance();

    _update_method = GetMethod("OnUpdate()");
    // this method can be called frequently
    _trigger_stay_method = GetMethod("OnTriggerStay(EntityComponent)");

    // Pin this object to forbid GC
    // Overwise, after GC, _mono_class_instance will point to invalid memory
    _gchandle = mono_gchandle_new(_mono_class_instance, 1);

    return true;
}

void MonoScriptInstance::CallDefaultConstructor() {
    mono_runtime_object_init(_mono_class_instance);
}

void MonoScriptInstance::SetValuePtrToField(const std::string& field, void* value) {
    MonoClassField* field_desc = mono_class_get_field_from_name(_mono_class_desc->GetMonoClass(), field.c_str());
    if (field_desc) {
        mono_field_set_value(_mono_class_instance, field_desc, value);
    }
}

void MonoScriptInstance::SetStringToField(const std::string& field, const String& str) {
    MonoString* mono_str = mono_string_new_utf32(MonoScriptingLayer::Get()->GetDomain(), str.c_str(), str.Length());
    SetValuePtrToField(field, mono_str);
}

void MonoScriptInstance::SetStringToField(const std::string& field, const std::string& str) {
    MonoString* mono_str = mono_string_new(MonoScriptingLayer::Get()->GetDomain(), str.c_str());
    SetValuePtrToField(field, mono_str);
}

void* MonoScriptInstance::GetValueOfField(const std::string& field) {
    void* result = nullptr;
    MonoClassField* field_desc = mono_class_get_field_from_name(_mono_class_desc->GetMonoClass(), field.c_str());
    mono_field_get_value(_mono_class_instance, field_desc, &result);
    return result;
}

void MonoScriptInstance::CallOnStart() {
    if (_mono_class_instance == nullptr)
        return;
        
    MonoMethod* method = GetMethod("OnStart()");
    if (method)
        CallMethod(method, nullptr);
}

void MonoScriptInstance::CallOnDestroy() {
    if (_mono_class_instance == nullptr)
        return;

    MonoMethod* method = GetMethod("OnDestroy()");
    if (method)
        CallMethod(method, nullptr);
}

void MonoScriptInstance::CallOnUpdate() {
    if (_mono_class_instance == nullptr)
        return;

    if (_update_method)
        CallMethod(_update_method, nullptr);
}

void MonoScriptInstance::CallOnActivate() {
    if (_mono_class_instance == nullptr)
        return;

    MonoMethod* method = GetMethod("OnActivate()");
    if (method)
        CallMethod(method, nullptr);
}

void MonoScriptInstance::CallOnDeactivate() {
    if (_mono_class_instance == nullptr)
        return;

    MonoMethod* method = GetMethod("OnDeactivate()");
    if (method)
        CallMethod(method, nullptr);
}

void MonoScriptInstance::CallOnTriggerStay(void* entity) {
    void* args[1];
    args[0] = entity;
    if (_trigger_stay_method)
        CallMethod(_trigger_stay_method, args);
}

void MonoScriptInstance::CallOnTriggerEnter(void* entity) {
    void* args[1];
    args[0] = entity;
    MonoMethod* method = GetMethod("OnTriggerEnter(EntityComponent)");
    if (method)
        CallMethod(method, args);
}

void MonoScriptInstance::CallOnTriggerExit(void* entity) {
    void* args[1];
    args[0] = entity;
    MonoMethod* method = GetMethod("OnTriggerLeave(EntityComponent)");
    if (method)
        CallMethod(method, args);
}

void MonoScriptInstance::Release() {

    // Releasing GC handle
    // Object will be destroyed automatically
    if (_gchandle != 0) {
        mono_gchandle_free(_gchandle);
    }

    /*if (_mono_class_instance) {
        mono_free(_mono_class_instance);
        _mono_class_instance = nullptr;
    }*/
}

const std::string& MonoScriptInstance::GetClassName() {
    return _class_name;
}
MonoClass* MonoScriptInstance::GetClassDesc() {
	return _mono_class_desc->GetMonoClass();
}
MonoObject* MonoScriptInstance::GetObject() {
    return _mono_class_instance;
}
MonoMethod* MonoScriptInstance::GetUpdateMethod() {
	return _update_method;
}