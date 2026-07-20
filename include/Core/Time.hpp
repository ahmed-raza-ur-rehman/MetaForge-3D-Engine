#pragma once

#include "Core/Types.hpp"
#include <chrono>

namespace MetaForge {

struct FrameTime {
    f32 deltaTime = 0.0f;        // Time since last frame in seconds
    f32 unscaledDeltaTime = 0.0f; // Delta time without time scale
    f64 totalTime = 0.0;         // Total elapsed time in seconds
    f64 applicationStartTime = 0.0;
    u64 frameCount = 0;
    f32 fps = 0.0f;
    f32 timeScale = 1.0f;
};

class Time {
public:
    static Time& getInstance();

    void initialize();
    void update();

    [[nodiscard]] f32 getDeltaTime() const { return m_frameTime.deltaTime; }
    [[nodiscard]] f32 getUnscaledDeltaTime() const { return m_frameTime.unscaledDeltaTime; }
    [[nodiscard]] f64 getTotalTime() const { return m_frameTime.totalTime; }
    [[nodiscard]] f64 getApplicationStartTime() const { return m_frameTime.applicationStartTime; }
    [[nodiscard]] u64 getFrameCount() const { return m_frameTime.frameCount; }
    [[nodiscard]] f32 getFPS() const { return m_frameTime.fps; }
    [[nodiscard]] f32 getTimeScale() const { return m_frameTime.timeScale; }
    [[nodiscard]] const FrameTime& getFrameTime() const { return m_frameTime; }

    void setTimeScale(f32 scale);

private:
    Time() = default;
    ~Time() = default;
    Time(const Time&) = delete;
    Time& operator=(const Time&) = delete;

    using Clock = std::chrono::high_resolution_clock;
    using TimePoint = std::chrono::time_point<Clock>;

    TimePoint m_lastFrameTime;
    TimePoint m_applicationStartTime;
    FrameTime m_frameTime;

    f32 m_fpsAccumulator = 0.0f;
    u32 m_fpsFrameCount = 0;
};

} // namespace MetaForge
