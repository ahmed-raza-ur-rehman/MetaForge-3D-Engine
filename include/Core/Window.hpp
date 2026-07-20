#pragma once

#include "Core/Types.hpp"
#include <GLFW/glfw3.h>
#include <string>

namespace MetaForge {

struct WindowConfig {
    std::string title = "MetaForge Engine";
    i32 width = 1920;
    i32 height = 1080;
    bool fullscreen = false;
    bool vsync = true;
    bool resizable = true;
    i32 samples = 4;  // MSAA samples
};

class Window {
public:
    Window();
    ~Window();

    bool initialize(const WindowConfig& config);
    void shutdown();

    void beginFrame();
    void endFrame();

    [[nodiscard]] bool shouldClose() const { return m_shouldClose; }
    [[nodiscard]] GLFWwindow* getHandle() const { return m_window; }
    [[nodiscard]] i32 getWidth() const { return m_width; }
    [[nodiscard]] i32 getHeight() const { return m_height; }
    [[nodiscard]] f32 getAspectRatio() const { return static_cast<f32>(m_width) / static_cast<f32>(m_height); }
    [[nodiscard]] const WindowConfig& getConfig() const { return m_config; }

    void setTitle(const std::string& title);
    void setVSync(bool enabled);
    void setFullscreen(bool enabled);

    // Callbacks
    using ResizeCallback = Callback<void, i32, i32>;
    using CloseCallback = Callback<void>;

    void setResizeCallback(ResizeCallback callback) { m_resizeCallback = std::move(callback); }
    void setCloseCallback(CloseCallback callback) { m_closeCallback = std::move(callback); }

private:
    static void framebufferResizeCallback(GLFWwindow* window, i32 width, i32 height);
    static void windowCloseCallback(GLFWwindow* window);

    GLFWwindow* m_window = nullptr;
    WindowConfig m_config;
    i32 m_width = 0;
    i32 m_height = 0;
    bool m_shouldClose = false;

    ResizeCallback m_resizeCallback;
    CloseCallback m_closeCallback;
};

} // namespace MetaForge
