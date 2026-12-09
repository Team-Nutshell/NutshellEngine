#pragma once
#include "../Common/frame_manager/ntshengn_frame_manager_interface.h"

namespace NtshEngn {

	class FrameManager : public FrameManagerInterface {
	public:
		void update(float dt);

		void wait(double frameStart);

		void setMaxFPS(uint32_t maxFPS);
		uint32_t getMaxFPS();

		uint32_t getFPS();

	private:
		uint32_t m_maxFPS = 0;

		uint32_t m_fps = 0;
		uint32_t m_fpsCount = 0;
		float m_fpsTimer = 0.0f;
	};

}