#include <Atelier/Graphics/Camera.hpp>

namespace Atelier::Graphics
{

    Camera::Camera(glm::vec3 position, float fov, float aspectRatio, glm::vec3 worldUp) : m_position{position},
                                                                                          m_fov{fov},
                                                                                          m_aspectRatio{aspectRatio},
                                                                                          m_worldUp{worldUp}
    {
        updateVector();
    }

    glm::mat4 Camera::getViewMatrix()
    {
        return glm::lookAt(m_position, m_position + m_front, m_up);
    }

    glm::mat4 Camera::getProjectionMatrix()
    {
        return glm::perspective(glm::radians(m_fov), m_aspectRatio, 1.0f, 100.0f);
    }

    float Camera::getYaw()
    {
        return m_yaw;
    }
    float Camera::getPitch()
    {
        return m_pitch;
    }
    void Camera::setYaw(float yaw)
    {
        m_yaw = yaw;
        updateVector();
    }
    void Camera::setPitch(float pitch)
    {
        m_pitch = pitch;
        updateVector();
    }

    void Camera::updateVector()
    {
        glm::vec3 front;
        front.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
        front.y = sin(glm::radians(m_pitch));
        front.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
        m_front = glm::normalize(front);
        m_right = glm::normalize(glm::cross(m_up, m_front));
        m_up = glm::normalize(glm::cross(m_front, m_right));
    }

    void Camera::setPosition(glm::vec3 position)
    {
        m_position = position;
        updateVector();
    }
}
