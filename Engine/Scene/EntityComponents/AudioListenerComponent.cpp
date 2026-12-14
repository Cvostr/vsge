#include "AudioListenerComponent.hpp"
#include <Scene/Entity.hpp>
#include <Scene/Scene.hpp>
#include <Audio/AudioLayer.hpp>
#include <Core/Logger.hpp>

using namespace VSGE;

static AudioListenerComponent* __mainListener = nullptr;

void AudioListenerComponent::OnUpdate() 
{
	AudioLayer* audio = AudioLayer::Get();
	if (!audio)
		return;

	if (!TryAcquire()) {
		Logger::Log(LogType::LOG_TYPE_DEBUG) << "There are more than 1 AudioListeners in scene. Active = " + __mainListener->GetEntity()->GetName() + "\n";
		return;
	}

	// Base UP vector
	// TODO: calculate actual
	Vec3 up = Vec3::up;
	// position
	Vec3 pos = _entity->GetAbsolutePosition();
	// Calculate direction
	Quat rotation = _entity->GetAbsoluteRotation();
	// Z-axis is front for camera
	Vec3 front = ((rotation * Vec3::forward).GetNormalized());

	audio->SetListenerPos(pos);
	audio->SetListenerOrientation(front, up);
}

void AudioListenerComponent::OnDeactivate()
{
	OnDestroy();
}

void AudioListenerComponent::OnDestroy() 
{
	if (__mainListener != this)
		return;

	__mainListener = nullptr;

	AudioLayer* audio = AudioLayer::Get();
	if (!audio)
		return;

	audio->SetListenerPos(Vec3(0, 0, 0));
	audio->SetListenerOrientation(Vec3::forward, Vec3::up);
	audio->SetListenerVolume(1.f);
}

bool AudioListenerComponent::TryAcquire() {
	if (__mainListener == this)
		return true;

	if (__mainListener == nullptr) {
		__mainListener = this;
		return true;
	}

	return false;
}