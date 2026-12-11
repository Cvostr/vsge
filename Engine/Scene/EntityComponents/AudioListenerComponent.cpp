#include "AudioListenerComponent.hpp"
#include <Scene/Entity.hpp>
#include <Scene/Scene.hpp>
#include <Audio/AudioLayer.hpp>

using namespace VSGE;

void AudioListenerComponent::OnUpdate() 
{
	AudioLayer* audio = AudioLayer::Get();
	if (!audio)
		return;

	if (!IsWorking())
		return;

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

void AudioListenerComponent::OnDestroy() {
	AudioLayer* audio = AudioLayer::Get();

	if (!audio)
		return;

	audio->SetListenerPos(Vec3(0, 0, 0));
	audio->SetListenerOrientation(Vec3::forward, Vec3::up);
	audio->SetListenerVolume(1.f);
}

bool AudioListenerComponent::IsWorking() {
	AudioListenerComponent* listener = GetEntity()->GetScene()->GetAudioListener();
	return this == listener;
}