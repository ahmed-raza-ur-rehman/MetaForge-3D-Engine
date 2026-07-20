#include "Renderer/Camera.hpp"

namespace MetaForge {

Camera::Camera(glm::vec3 position, glm::vec3 up, f32 yaw, f32 pitch)
    : m_position(position), m_worldUp(up), m_yaw(yaw), m_pitch(pitch) {
    updateCameraVectors();
}

glm::mat4 Camera::getViewMatrix() const {
    return glm::lookAt(m_position, m_position + m_front, m_up);
}

glm::mat4 Camera::getProjectionMatrix(f32 aspectRatio) const {
    return glm::perspective(glm::radians(m_zoom), aspectRatio, 0.1f, 1000.0f);
}

void Camera::processKeyboard(CameraMovement direction, f32 deltaTime) {
    f32 velocity = m_moveSpeed * deltaTime;

    switch (direction) {
        case CameraMovement::Forward:
            m_position += m_front * velocity;
            break;
        case CameraMovement::Backward:
            m_position -= m_front * velocity;
            break;
        case CameraMovement::Left:
            m_position -= m_right * velocity;
            break;
        case CameraMovement::Right:
            m_position += m_right * velocity;
            break;
        case CameraMovement::Up:
            m_position += m_worldUp * velocity;
            break;
        case CameraMovement::Down:
            m_position -= m_worldUp * velocity;
            break;
    }
}

void Camera::processMouseMovement(f32 xoffset, f32 yoffset, bool constrainPitch) {
    xoffset *= m_mouseSensitivity;
    yoffset *= m_mouseSensitivity;

    m_yaw += xoffset;
    m_pitch += yoffset;

    if (constrainPitch) {
        if (m_pitch > 89.0f) m_pitch = 89.0f;
        if (m_pitch < -89.0f) m_pitch = -89.0f;
    }

    updateCameraVectors();
}

void Camera::processScroll(f32 yoffset) {
    m_zoom -= yoffset;
    if (m_zoom < 1.0f) m_zoom = 1.0f;
    if (m_zoom > 90.0f) m_zoom = 90.0f;
}

void Camera::updateCameraVectors() {
    glm::vec3 front;
    front.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    front.y = sin(glm::radians(m_pitch));
    front.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    m_front = glm::normalize(front);

    m_right = glm::normalize(glm::cross(m_front, m_worldUp));
    m_up = glm::normalize(glm::cross(m_right, m_front));
}

} // namespace MetaForge
