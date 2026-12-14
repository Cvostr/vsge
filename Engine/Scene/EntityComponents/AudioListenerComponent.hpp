#pragma once

#include "../IEntityComponent.hpp"

namespace VSGE {
	class AudioListenerComponent : public IEntityComponent {
	private:
	public:
		AudioListenerComponent() {

		}

		bool TryAcquire();

		void OnUpdate();
		void OnDestroy();
		void OnDeactivate();

		DEFINE_ENTITY_COMPONENT(ENTITY_COMPONENT_AUDIO_LISTENER, "Audio Listener")
	};
}