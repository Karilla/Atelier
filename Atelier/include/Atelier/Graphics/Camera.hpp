#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace Atelier::Graphics
{
    class Camera
    {
    private:
        glm::vec3 m_position;
        glm::vec3 m_front;
        glm::vec3 m_up;
        glm::vec3 m_right;
        glm::vec3 m_worldUp;

        float m_yaw;
        float m_pitch;

        float m_zoom;

        float m_fov;
        float m_aspectRatio;

        void updateVector();

    public:
        Camera(glm::vec3 position, float fov, float aspectRatio, glm::vec3 worldUp);
        ~Camera();

        Camera(const Camera &) = delete;
        Camera &operator=(const Camera &) = delete;

        // Do we need movement operator (maybe i dont know but its weird we will use a vector of camera)

        float getYaw();
        float getPitch();
        void setYaw(float yaw);
        void setPitch(float pitch);

        void setPosition(glm::vec3 position);

        glm::vec3 getFront();
        glm::vec3 getRight();

        glm::mat4 getViewMatrix();
        glm::mat4 getProjectionMatrix();

        void setAspectRatio(float aspectRatio);
    };
}
