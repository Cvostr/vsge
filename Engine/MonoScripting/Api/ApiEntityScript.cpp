#include "ApiBindings.hpp"
#include <Scene/EntityComponents/EntityScriptComponent.hpp>
#include <MonoScripting/MonoScriptingLayer.hpp>

using namespace VSGE;

static void SetActive(EntityScriptComponent* ptr, bool active) {
	ptr->SetActive(active);
}

static bool IsActive(EntityScriptComponent* ptr) {
	return ptr->IsActive();
}

void VSGE::BindEntityScriptsApi()
{
	MonoScriptingLayer::AddInternalCall("EntityScript::i_SetActive(ulong,bool)", SetActive);
	MonoScriptingLayer::AddInternalCall("EntityScript::i_IsActive(ulong)", IsActive);
}