#include "Core/Input.hpp"

namespace MetaForge {

Input& Input::getInstance() {
    static Input instance;
    return instance;
}

void Input::initialize(GLFWwindow* window) {
    m_window = window;

    glfwSetKeyCallback(window, keyCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPosCallback);
    glfwSetScrollCallback(window, scrollCallback);

    glfwSetWindowUserPointer(window, this);
}

void Input::update() {
    // Store previous state
    m_keysPrevious = m_keysCurrent;
    m_mouseButtonsPrevious = m_mouseButtonsCurrent;

    // Reset scroll delta (it's frame-specific)
    m_scrollDeltaX = 0.0f;
    m_scrollDeltaY = 0.0f;

    // Calculate mouse delta
    m_mouseDeltaX = m_mouseX - m_lastMouseX;
    m_mouseDeltaY = m_mouseY - m_lastMouseY;
    m_lastMouseX = m_mouseX;
    m_lastMouseY = m_mouseY;
}

bool Input::isKeyDown(KeyCode key) const {
    auto it = m_keysCurrent.find(static_cast<i32>(key));
    return it != m_keysCurrent.end() && it->second;
}

bool Input::isKeyPressed(KeyCode key) const {
    auto currentIt = m_keysCurrent.find(static_cast<i32>(key));
    auto prevIt = m_keysPrevious.find(static_cast<i32>(key));

    bool current = currentIt != m_keysCurrent.end() && currentIt->second;
    bool previous = prevIt != m_keysPrevious.end() && prevIt->second;

    return current && !previous;
}

bool Input::isKeyReleased(KeyCode key) const {
    auto currentIt = m_keysCurrent.find(static_cast<i32>(key));
    auto prevIt = m_keysPrevious.find(static_cast<i32>(key));

    bool current = currentIt != m_keysCurrent.end() && currentIt->second;
    bool previous = prevIt != m_keysPrevious.end() && prevIt->second;

    return !current && previous;
}

bool Input::isMouseButtonDown(MouseButton button) const {
    auto it = m_mouseButtonsCurrent.find(static_cast<i32>(button));
    return it != m_mouseButtonsCurrent.end() && it->second;
}

bool Input::isMouseButtonPressed(MouseButton button) const {
    auto currentIt = m_mouseButtonsCurrent.find(static_cast<i32>(button));
    auto prevIt = m_mouseButtonsPrevious.find(static_cast<i32>(button));

    bool current = currentIt != m_mouseButtonsCurrent.end() && currentIt->second;
    bool previous = prevIt != m_mouseButtonsPrevious.end() && prevIt->second;

    return current && !previous;
}

bool Input::isMouseButtonReleased(MouseButton button) const {
    auto currentIt = m_mouseButtonsCurrent.find(static_cast<i32>(button));
    auto prevIt = m_mouseButtonsPrevious.find(static_cast<i32>(button));

    bool current = currentIt != m_mouseButtonsCurrent.end() && currentIt->second;
    bool previous = prevIt != m_mouseButtonsPrevious.end() && prevIt->second;

    return !current && previous;
}

void Input::keyCallback(GLFWwindow* window, i32 key, i32 scancode, i32 action, i32 mods) {
    auto* self = static_cast<Input*>(glfwGetWindowUserPointer(window));
    if (self) {
        self->m_keysCurrent[key] = (action == GLFW_PRESS || action == GLFW_REPEAT);
    }
}

void Input::mouseButtonCallback(GLFWwindow* window, i32 button, i32 action, i32 mods) {
    auto* self = static_cast<Input*>(glfwGetWindowUserPointer(window));
    if (self) {
        self->m_mouseButtonsCurrent[button] = (action == GLFW_PRESS);
    }
}

void Input::cursorPosCallback(GLFWwindow* window, f64 xpos, f64 ypos) {
    auto* self = static_cast<Input*>(glfwGetWindowUserPointer(window));
    if (self) {
        self->m_mouseX = static_cast<f32>(xpos);
        self->m_mouseY = static_cast<f32>(ypos);
    }
}

void Input::scrollCallback(GLFWwindow* window, f64 xoffset, f64 yoffset) {
    auto* self = static_cast<Input*>(glfwGetWindowUserPointer(window));
    if (self) {
        self->m_scrollDeltaX = static_cast<f32>(xoffset);
        self->m_scrollDeltaY = static_cast<f32>(yoffset);
    }
}

} // namespace MetaForge
