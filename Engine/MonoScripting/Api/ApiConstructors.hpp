#pragma once

#include <mono/metadata/appdomain.h>
#include <Engine/Display.hpp>
#include <Scene/Entity.hpp>

namespace VSGE {
	MonoObject* MakeDisplayObject(MonoClass* displayClass, const VSGE::Display& disp);
	MonoObject* MakeEntity(MonoClass* entityClass, Entity* entity);

	// Generic method to create instance of EntityComponent by entityComponentClass
	MonoObject* MakeEntityComponent(MonoClass* entityComponentClass, IEntityComponent* component);

	MonoObject* MakeEntityComponent(IEntityComponent* component);
}