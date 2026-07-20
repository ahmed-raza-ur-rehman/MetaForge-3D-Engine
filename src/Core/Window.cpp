#include "Core/Window.hpp"
#include "Utils/Logger.hpp"
#include <glad/glad.h>

namespace MetaForge {

Window::Window() = default;

Window::~Window() {
    shutdown();
}

bool Window::initialize(const WindowConfig& config) {
    m_config = config;

    if (!glfwInit()) {
        Logger::error("Failed to initialize GLFW");
        return false;
    }

    // Configure GLFW
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_SAMPLES, config.samples);
    glfwWindowHint(GLFW_RESIZABLE, config.resizable ? GL_TRUE : GL_FALSE);

    // Create window
    GLFWmonitor* monitor = config.fullscreen ? glfwGetPrimaryMonitor() : nullptr;
    m_window = glfwCreateWindow(config.width, config.height, config.title.c_str(), monitor, nullptr);

    if (!m_window) {
        Logger::error("Failed to create GLFW window");
        glfwTerminate();
        return false;
    }

    glfwGetFramebufferSize(m_window, &m_width, &m_height);
    glfwMakeContextCurrent(m_window);

    // Initialize GLAD
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        Logger::error("Failed to initialize GLAD");
        return false;
    }

    // Enable OpenGL debug output
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback([](GLenum source, GLenum type, GLuint id, GLenum severity, 
                              GLsizei length, const GLchar* message, const void* userParam) {
        if (type == GL_DEBUG_TYPE_ERROR || type == GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR) {
            Logger::error("[OpenGL] {}", message);
        } else if (type == GL_DEBUG_TYPE_WARNING || type == GL_DEBUG_TYPE_PERFORMANCE) {
            Logger::warn("[OpenGL] {}", message);
        } else {
            Logger::info("[OpenGL] {}", message);
        }
    }, nullptr);

    // Set VSync
    glfwSwapInterval(config.vsync ? 1 : 0);

    // Set callbacks
    glfwSetFramebufferSizeCallback(m_window, framebufferResizeCallback);
    glfwSetWindowCloseCallback(m_window, windowCloseCallback);
    glfwSetWindowUserPointer(m_window, this);

    Logger::info("Window created: {}x{}", m_width, m_height);
    Logger::info("OpenGL Version: {}", glGetString(GL_VERSION));
    Logger::info("GLSL Version: {}", glGetString(GL_SHADING_LANGUAGE_VERSION));

    return true;
}

void Window::shutdown() {
    if (m_window) {
        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }
    glfwTerminate();
    Logger::info("Window shutdown complete");
}

void Window::beginFrame() {
    glfwPollEvents();
}

void Window::endFrame() {
    glfwSwapBuffers(m_window);
}

void Window::setTitle(const std::string& title) {
    m_config.title = title;
    glfwSetWindowTitle(m_window, title.c_str());
}

void Window::setVSync(bool enabled) {
    m_config.vsync = enabled;
    glfwSwapInterval(enabled ? 1 : 0);
}

void Window::setFullscreen(bool enabled) {
    if (enabled == m_config.fullscreen) return;

    m_config.fullscreen = enabled;
    GLFWmonitor* monitor = enabled ? glfwGetPrimaryMonitor() : nullptr;

    if (enabled) {
        const GLFWvidmode* mode = glfwGetVideoMode(monitor);
        glfwSetWindowMonitor(m_window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
    } else {
        glfwSetWindowMonitor(m_window, nullptr, 100, 100, m_config.width, m_config.height, 0);
    }
}

void Window::framebufferResizeCallback(GLFWwindow* window, i32 width, i32 height) {
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (self) {
        self->m_width = width;
        self->m_height = height;
        glViewport(0, 0, width, height);
        if (self->m_resizeCallback) {
            self->m_resizeCallback(width, height);
        }
    }
}

void Window::windowCloseCallback(GLFWwindow* window) {
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (self) {
        self->m_shouldClose = true;
        if (self->m_closeCallback) {
            self->m_closeCallback();
        }
    }
}

} // namespace MetaForge
