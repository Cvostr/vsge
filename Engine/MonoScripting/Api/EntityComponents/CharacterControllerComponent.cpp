#include "../ApiBindings.hpp"
#include <Scene/EntityComponents/CharacterControllerComponent.hpp>
#include <MonoScripting/MonoScriptingLayer.hpp>

using namespace VSGE;

bool IsOnGround(CharacterControllerComponent* ptr) {
	return ptr->IsOnGround();
}

void Move(CharacterControllerComponent* ptr, Vec3 direction) {
	ptr->Move(direction);
}

static void GetSize(CharacterControllerComponent* ptr, Vec2* out) {
	*out = ptr->GetSize();
}

static Vec3 GetCenter(CharacterControllerComponent* ptr) {
	return ptr->GetCenter();
}

void VSGE::BindCharacterController() {
	MonoScriptingLayer::AddInternalCall("CharacterControllerComponent::i_IsOnGround(ulong)", IsOnGround);
	MonoScriptingLayer::AddInternalCall("CharacterControllerComponent::i_Move(ulong,Vec3)", Move);
	MonoScriptingLayer::AddInternalCall("CharacterControllerComponent::i_GetSize(ulong,Vec2&)", GetSize);
	MonoScriptingLayer::AddInternalCall("CharacterControllerComponent::i_GetCenter(ulong)", GetCenter);
}