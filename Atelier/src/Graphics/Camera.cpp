#include <Atelier/Graphics/Camera.hpp>

namespace Atelier::Graphics
{

    Camera::Camera(glm::vec3 position, float fov, float aspectRatio, glm::vec3 worldUp) : m_position{position},
                                                                                          m_front{0.0f, 0.0f, -1.0f},
                                                                                          m_up{worldUp},
                                                                                          m_right{1.0f, 0.0f, 0.0f},
                                                                                          m_fov{fov},
                                                                                          m_yaw{-90.0f},
                                                                                          m_pitch{0.0f},
                                                                                          m_zoom{45.0f},
                                                                                          m_aspectRatio{aspectRatio},
                                                                                          m_worldUp{worldUp}
    {
        updateVector();
    }

    Camera::~Camera()
    {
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
        m_right = glm::normalize(glm::cross(m_front, m_worldUp));
        m_up = glm::normalize(glm::cross(m_right, m_front));
    }

    void Camera::setPosition(glm::vec3 position)
    {
        m_position = position;
        updateVector();
    }

    glm::vec3 Camera::getFront()
    {
        return m_front;
    }

    glm::vec3 Camera::getRight()
    {
        return m_right;
    }

    void Camera::setAspectRatio(float aspectRatio)
    {
        m_aspectRatio = aspectRatio;
    }
}
