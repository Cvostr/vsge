#pragma once

#include <mono/metadata/appdomain.h>
#include <Engine/Display.hpp>

namespace VSGE {
	MonoObject* MakeDisplayObject(MonoClass* displayClass, const VSGE::Display& disp);
}