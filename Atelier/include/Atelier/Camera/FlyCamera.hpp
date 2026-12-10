#pragma once

#include <Atelier/Graphics/Camera.hpp>
#include <Atelier/Input/InputManager.hpp>

namespace Atelier::Camera
{
    class FlyCamera
    {
        Atelier::Graphics::Camera m_camera;
        // I do think its not that idiot to have it here because FlyController is made for debugging purpose
        Atelier::Input::InputManager &m_input;

        float m_yaw;
        float m_pitch;

        const float SPEED = 2.5f;
        const float MOUSE_SENSITIVITY = 0.1f;

        glm::vec3 m_position;

    private:
        void processInput(float deltaTime);

    public:
        FlyCamera(float fov, float aspectRatio, Atelier::Input::InputManager &input);
        ~FlyCamera();

        FlyCamera(const FlyCamera &) = delete;
        FlyCamera &operator=(const FlyCamera &) = delete;

        Atelier::Graphics::Camera &
        getCamera();

        void update(float deltaTime);
    };
}