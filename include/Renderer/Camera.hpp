#pragma once

#include "Core/Types.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace MetaForge {

enum class CameraMovement {
    Forward,
    Backward,
    Left,
    Right,
    Up,
    Down
};

class Camera {
public:
    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f),
           glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f),
           f32 yaw = -90.0f,
           f32 pitch = 0.0f);

    [[nodiscard]] glm::mat4 getViewMatrix() const;
    [[nodiscard]] glm::mat4 getProjectionMatrix(f32 aspectRatio) const;

    void processKeyboard(CameraMovement direction, f32 deltaTime);
    void processMouseMovement(f32 xoffset, f32 yoffset, bool constrainPitch = true);
    void processScroll(f32 yoffset);

    [[nodiscard]] glm::vec3 getPosition() const { return m_position; }
    [[nodiscard]] glm::vec3 getFront() const { return m_front; }
    [[nodiscard]] f32 getZoom() const { return m_zoom; }
    [[nodiscard]] f32 getYaw() const { return m_yaw; }
    [[nodiscard]] f32 getPitch() const { return m_pitch; }

    void setPosition(const glm::vec3& position) { m_position = position; updateCameraVectors(); }
    void setFOV(f32 fov) { m_fov = fov; }

private:
    void updateCameraVectors();

    glm::vec3 m_position;
    glm::vec3 m_front;
    glm::vec3 m_up;
    glm::vec3 m_right;
    glm::vec3 m_worldUp;

    f32 m_yaw;
    f32 m_pitch;
    f32 m_moveSpeed = 5.0f;
    f32 m_mouseSensitivity = 0.1f;
    f32 m_zoom = 45.0f;
    f32 m_fov = 45.0f;
};

} // namespace MetaForge
