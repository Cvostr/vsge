#pragma once

#include "VarTypes/Base.hpp"

namespace VSGE {
	class TimePerf {
	private:

		static TimePerf* _this;

		uint64 mLast;
		uint64 mNow;
		uint64 mFramesCount;
		float mTimeScale;
		float DeltaTime;
	public:
		TimePerf();
		static TimePerf* Get();
		/// <summary>
		/// Update time
		/// </summary>
		void Tick();
		/// <summary>
		/// Time in seconds, spent to draw last frame
		/// </summary>
		/// <returns></returns>
		float GetDeltaTime();
		/// <summary>
		/// Sets the global time scale of the application.
		/// </summary>
		/// <param name="timeScale">The scale at which time passes (1.0 is normal speed, 0.5 is half speed, 0 is paused)</param>
		void SetTimeScale(float timeScale);
		/// <summary>
		/// Count of drawn frames
		/// </summary>
		/// <returns></returns>
		uint64 GetFramesCount();
		uint64 GetCurrentTime();
		uint64 GetTicks();
	};
}