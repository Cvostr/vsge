#include "ApiBindings.hpp"
#include "ApiConstructors.hpp"
#include <Engine/Application.hpp>
#include <MonoScripting/MonoScriptingLayer.hpp>
#include <Engine/Display.hpp>

using namespace VSGE;

MonoObject* VSGE::MakeDisplayObject(MonoClass* displayClass, const VSGE::Display& disp)
{
	MonoClassField* fieldDesc = nullptr;
	MonoObject* obj = mono_object_new(MonoScriptingLayer::Get()->GetDomain(), displayClass);

	// ID
	DisplayId id = disp.GetId();
	fieldDesc = mono_class_get_field_from_name(displayClass, "_id");
	mono_field_set_value(obj, fieldDesc, &id);

	// name
	MonoString* nameStr = mono_string_new(MonoScriptingLayer::Get()->GetDomain(), disp.GetName().c_str());
	fieldDesc = mono_class_get_field_from_name(displayClass, "_name");
	mono_field_set_value(obj, fieldDesc, nameStr);

	return obj;
}

static MonoObject* MakeDisplayModeObject(MonoClass* displayModeClass, const VSGE::DisplayMode& mode)
{
	MonoClassField* fieldDesc = nullptr;
	MonoObject* obj = mono_object_new(MonoScriptingLayer::Get()->GetDomain(), displayModeClass);

	// Width
	int width = mode.GetWidth();
	fieldDesc = mono_class_get_field_from_name(displayModeClass, "_width");
	mono_field_set_value(obj, fieldDesc, &width);

	// Height
	int height = mode.GetHeight();
	fieldDesc = mono_class_get_field_from_name(displayModeClass, "_height");
	mono_field_set_value(obj, fieldDesc, &height);

	// Refresh Rate
	double rate = mode.GetRefreshRate();
	fieldDesc = mono_class_get_field_from_name(displayModeClass, "_refreshRate");
	mono_field_set_value(obj, fieldDesc, &rate);

	return obj;
}

static MonoArray* GetAllDisplays()
{
	MonoImage* image = MonoScriptingLayer::Get()->GetScriptsBlob()->GetApiImage();
	MonoClass* displayClass = mono_class_from_name(image, "", "Display");

	auto displays = VSGE::Display::GetAll();

	MonoArray* result = mono_array_new(MonoScriptingLayer::Get()->GetDomain(),
		displayClass, displays.size());

	for (uint32 i = 0; i < displays.size(); i++) 
	{
		auto& display = displays[i];
		MonoObject* monoDisplay = MakeDisplayObject(displayClass, display);
		mono_array_setref(result, i, monoDisplay);
	}

	return result;
}

static MonoArray* GetAllModes(DisplayId id)
{
	MonoImage* image = MonoScriptingLayer::Get()->GetScriptsBlob()->GetApiImage();
	MonoClass* displayModeClass = mono_class_from_name(image, "", "DisplayMode");

	auto modes = VSGE::Display::GetById(id).GetModes();

	MonoArray* result = mono_array_new(MonoScriptingLayer::Get()->GetDomain(),
		displayModeClass, modes.size());

	for (uint32 i = 0; i < modes.size(); i++) 
	{
		auto& mode = modes[i];
		MonoObject* monoDisplayMode = MakeDisplayModeObject(displayModeClass, mode);
		mono_array_setref(result, i, monoDisplayMode);
	}

	return result;
}

static MonoObject* GetCurrentMode(DisplayId id)
{
	MonoImage* image = MonoScriptingLayer::Get()->GetScriptsBlob()->GetApiImage();
	MonoClass* displayModeClass = mono_class_from_name(image, "", "DisplayMode");

	auto mode = VSGE::Display::GetById(id).GetCurrentMode();
	return MakeDisplayModeObject(displayModeClass, mode);
}

void VSGE::BindDisplayApi()
{
	MonoScriptingLayer::AddInternalCall("Display::i_GetAll()", GetAllDisplays);
	MonoScriptingLayer::AddInternalCall("Display::i_GetModes(ulong)", GetAllModes);
	MonoScriptingLayer::AddInternalCall("Display::i_GetCurrentMode(ulong)", GetCurrentMode);
}