#pragma once

#include "Core/Types.hpp"
#include <GLFW/glfw3.h>
#include <unordered_map>
#include <vector>

namespace MetaForge {

enum class KeyCode : i32 {
    // Alpha keys
    A = GLFW_KEY_A,
    B = GLFW_KEY_B,
    C = GLFW_KEY_C,
    D = GLFW_KEY_D,
    E = GLFW_KEY_E,
    F = GLFW_KEY_F,
    G = GLFW_KEY_G,
    H = GLFW_KEY_H,
    I = GLFW_KEY_I,
    J = GLFW_KEY_J,
    K = GLFW_KEY_K,
    L = GLFW_KEY_L,
    M = GLFW_KEY_M,
    N = GLFW_KEY_N,
    O = GLFW_KEY_O,
    P = GLFW_KEY_P,
    Q = GLFW_KEY_Q,
    R = GLFW_KEY_R,
    S = GLFW_KEY_S,
    T = GLFW_KEY_T,
    U = GLFW_KEY_U,
    V = GLFW_KEY_V,
    W = GLFW_KEY_W,
    X = GLFW_KEY_X,
    Y = GLFW_KEY_Y,
    Z = GLFW_KEY_Z,

    // Number keys
    Num0 = GLFW_KEY_0,
    Num1 = GLFW_KEY_1,
    Num2 = GLFW_KEY_2,
    Num3 = GLFW_KEY_3,
    Num4 = GLFW_KEY_4,
    Num5 = GLFW_KEY_5,
    Num6 = GLFW_KEY_6,
    Num7 = GLFW_KEY_7,
    Num8 = GLFW_KEY_8,
    Num9 = GLFW_KEY_9,

    // Function keys
    F1 = GLFW_KEY_F1,
    F2 = GLFW_KEY_F2,
    F3 = GLFW_KEY_F3,
    F4 = GLFW_KEY_F4,
    F5 = GLFW_KEY_F5,
    F6 = GLFW_KEY_F6,
    F7 = GLFW_KEY_F7,
    F8 = GLFW_KEY_F8,
    F9 = GLFW_KEY_F9,
    F10 = GLFW_KEY_F10,
    F11 = GLFW_KEY_F11,
    F12 = GLFW_KEY_F12,

    // Special keys
    Space = GLFW_KEY_SPACE,
    Escape = GLFW_KEY_ESCAPE,
    Enter = GLFW_KEY_ENTER,
    Tab = GLFW_KEY_TAB,
    Backspace = GLFW_KEY_BACKSPACE,
    LeftShift = GLFW_KEY_LEFT_SHIFT,
    RightShift = GLFW_KEY_RIGHT_SHIFT,
    LeftControl = GLFW_KEY_LEFT_CONTROL,
    RightControl = GLFW_KEY_RIGHT_CONTROL,
    LeftAlt = GLFW_KEY_LEFT_ALT,
    RightAlt = GLFW_KEY_RIGHT_ALT,
    Up = GLFW_KEY_UP,
    Down = GLFW_KEY_DOWN,
    Left = GLFW_KEY_LEFT,
    Right = GLFW_KEY_RIGHT,
};

enum class MouseButton : i32 {
    Left = GLFW_MOUSE_BUTTON_LEFT,
    Right = GLFW_MOUSE_BUTTON_RIGHT,
    Middle = GLFW_MOUSE_BUTTON_MIDDLE,
};

class Input {
public:
    static Input& getInstance();

    void initialize(GLFWwindow* window);
    void update();

    // Keyboard
    [[nodiscard]] bool isKeyDown(KeyCode key) const;
    [[nodiscard]] bool isKeyPressed(KeyCode key) const;
    [[nodiscard]] bool isKeyReleased(KeyCode key) const;

    // Mouse
    [[nodiscard]] bool isMouseButtonDown(MouseButton button) const;
    [[nodiscard]] bool isMouseButtonPressed(MouseButton button) const;
    [[nodiscard]] bool isMouseButtonReleased(MouseButton button) const;
    [[nodiscard]] f32 getMouseX() const { return m_mouseX; }
    [[nodiscard]] f32 getMouseY() const { return m_mouseY; }
    [[nodiscard]] f32 getMouseDeltaX() const { return m_mouseDeltaX; }
    [[nodiscard]] f32 getMouseDeltaY() const { return m_mouseDeltaY; }
    [[nodiscard]] f32 getScrollDeltaX() const { return m_scrollDeltaX; }
    [[nodiscard]] f32 getScrollDeltaY() const { return m_scrollDeltaY; }

private:
    Input() = default;
    ~Input() = default;
    Input(const Input&) = delete;
    Input& operator=(const Input&) = delete;

    static void keyCallback(GLFWwindow* window, i32 key, i32 scancode, i32 action, i32 mods);
    static void mouseButtonCallback(GLFWwindow* window, i32 button, i32 action, i32 mods);
    static void cursorPosCallback(GLFWwindow* window, f64 xpos, f64 ypos);
    static void scrollCallback(GLFWwindow* window, f64 xoffset, f64 yoffset);

    GLFWwindow* m_window = nullptr;
    std::unordered_map<i32, bool> m_keysCurrent;
    std::unordered_map<i32, bool> m_keysPrevious;
    std::unordered_map<i32, bool> m_mouseButtonsCurrent;
    std::unordered_map<i32, bool> m_mouseButtonsPrevious;

    f32 m_mouseX = 0.0f;
    f32 m_mouseY = 0.0f;
    f32 m_mouseDeltaX = 0.0f;
    f32 m_mouseDeltaY = 0.0f;
    f32 m_lastMouseX = 0.0f;
    f32 m_lastMouseY = 0.0f;
    f32 m_scrollDeltaX = 0.0f;
    f32 m_scrollDeltaY = 0.0f;
};

} // namespace MetaForge
