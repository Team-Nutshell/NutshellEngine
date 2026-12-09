#include "ntshengn_frame_manager.h"
#include <thread>
#include <chrono>
#include <cstdint>

void NtshEngn::FrameManager::update(float dt) {
	m_fpsTimer += dt;
	m_fpsCount++;
	if (m_fpsTimer >= 1.0f) {
		m_fps = m_fpsCount;
		m_fpsCount = 0;
		m_fpsTimer -= 1.0f;
	}
}

void NtshEngn::FrameManager::wait(double frameStart) {
	using namespace std::chrono_literals;

	if (m_maxFPS != 0) {
		const double currentTime = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count();
		const double maxFPSToMilliseconds = 1000.0 / static_cast<double>(m_maxFPS);
		const double deltaTime = currentTime - frameStart;
		if (deltaTime < maxFPSToMilliseconds) {
			if ((maxFPSToMilliseconds - deltaTime) > 2.0) {
				std::chrono::duration<double, std::milli> sleepTime = (maxFPSToMilliseconds - deltaTime - 3.0) * 1ms;
				std::this_thread::sleep_for(sleepTime);
			}
			while ((std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count() - frameStart) < maxFPSToMilliseconds);
		}
	}
}

void NtshEngn::FrameManager::setMaxFPS(uint32_t maxFPS) {
	m_maxFPS = maxFPS;
}

uint32_t NtshEngn::FrameManager::getMaxFPS() {
	return m_maxFPS;
}

uint32_t NtshEngn::FrameManager::getFPS() {
	return m_fps;
}
