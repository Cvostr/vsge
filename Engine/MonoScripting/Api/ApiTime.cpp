#include "ApiBindings.hpp"
#include <Core/Time.hpp>
#include <MonoScripting/MonoScriptingLayer.hpp>

using namespace VSGE;

static float GetDeltaTime() {
	return TimePerf::Get()->GetDeltaTime();
}

static void SetTimeScale(float timeScale) {
	TimePerf::Get()->SetTimeScale(timeScale);
}

void VSGE::BindTimeApi() {
	MonoScriptingLayer::AddInternalCall("Time::GetDeltaTime()", GetDeltaTime);
	MonoScriptingLayer::AddInternalCall("Time::SetTimeScale(single)", SetTimeScale);
}