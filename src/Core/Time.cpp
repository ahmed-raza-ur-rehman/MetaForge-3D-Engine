#include "Core/Time.hpp"

namespace MetaForge {

Time& Time::getInstance() {
    static Time instance;
    return instance;
}

void Time::initialize() {
    m_applicationStartTime = Clock::now();
    m_lastFrameTime = m_applicationStartTime;
    m_frameTime.applicationStartTime = std::chrono::duration<f64>(
        m_applicationStartTime.time_since_epoch()).count();
    m_frameTime.totalTime = 0.0;
    m_frameTime.deltaTime = 0.0f;
    m_frameTime.unscaledDeltaTime = 0.0f;
    m_frameTime.frameCount = 0;
    m_frameTime.fps = 0.0f;
    m_frameTime.timeScale = 1.0f;
}

void Time::update() {
    const TimePoint currentTime = Clock::now();
    
    // Calculate delta time
    const f64 elapsedSeconds = std::chrono::duration<f64>(
        currentTime - m_lastFrameTime).count();
    
    m_frameTime.unscaledDeltaTime = static_cast<f32>(elapsedSeconds);
    m_frameTime.deltaTime = m_frameTime.unscaledDeltaTime * m_frameTime.timeScale;
    m_frameTime.totalTime += m_frameTime.unscaledDeltaTime;
    m_frameTime.frameCount++;
    
    m_lastFrameTime = currentTime;
    
    // Calculate FPS
    m_fpsAccumulator += m_frameTime.unscaledDeltaTime;
    m_fpsFrameCount++;
    
    if (m_fpsAccumulator >= 0.5f) {  // Update FPS every half second
        m_frameTime.fps = static_cast<f32>(m_fpsFrameCount / m_fpsAccumulator);
        m_fpsAccumulator = 0.0f;
        m_fpsFrameCount = 0;
    }
}

void Time::setTimeScale(f32 scale) {
    m_frameTime.timeScale = (scale > 0.0f) ? scale : 0.0f;
}

} // namespace MetaForge
