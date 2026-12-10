#include <Atelier/Camera/FlyCamera.hpp>
#include <Atelier/Input/InputKey.hpp>

namespace Atelier::Camera
{
    FlyCamera::FlyCamera(float fov, float aspectRatio, Atelier::Input::InputManager &input) : m_pitch{0},
                                                                                              m_yaw{-90},
                                                                                              m_camera{{0.0f, 0.0f, 0.0f}, fov, aspectRatio, {0.0f, 1.0f, 0.0f}},
                                                                                              m_position{glm::vec3{0.0f, 0.0f, 3.0f}},
                                                                                              m_input{input}

    {
        using Atelier::Input::InputKey;
        m_input.setAction("up", InputKey::KEY_SPACE);
        m_input.setAction("w", InputKey::KEY_W);
        m_input.setAction("a", InputKey::KEY_A);
        m_input.setAction("s", InputKey::KEY_S);
        m_input.setAction("d", InputKey::KEY_D);
        m_input.setAction("down", InputKey::KEY_CTRL_L);
        m_camera.setPosition(m_position);
        m_camera.setPitch(m_pitch);
        m_camera.setYaw(m_yaw);
    }

    void FlyCamera::update(float deltaTime)
    {
        processInput(deltaTime);
        m_camera.setPitch(m_pitch);
        m_camera.setYaw(m_yaw);
        m_camera.setPosition(m_position);
    }

    FlyCamera::~FlyCamera()
    {
    }

    void FlyCamera::processInput(float deltaTime)
    {
        const glm::vec3 WORLD_UP = {0.0f, 1.0f, 0.0f};
        float velocity = SPEED * deltaTime;
        if (m_input.isDown("w"))
            m_position += m_camera.getFront() * velocity;
        if (m_input.isDown("s"))
            m_position -= m_camera.getFront() * velocity;
        if (m_input.isDown("a"))
            m_position -= m_camera.getRight() * velocity;
        if (m_input.isDown("d"))
            m_position += m_camera.getRight() * velocity;
        if (m_input.isDown("up"))
            m_position += WORLD_UP * velocity;
        if (m_input.isDown("down"))
            m_position -= WORLD_UP * velocity;

        float xoffset = m_input.getMouseMovement().x;
        float yoffset = m_input.getMouseMovement().y;

        xoffset *= MOUSE_SENSITIVITY;
        yoffset *= MOUSE_SENSITIVITY;

        m_yaw += xoffset;
        m_pitch -= yoffset;

        // make sure that when pitch is out of bounds, screen doesn't get flipped

        if (m_pitch > 89.0f)
            m_pitch = 89.0f;
        if (m_pitch < -89.0f)
            m_pitch = -89.0f;
    }

    Atelier::Graphics::Camera &FlyCamera::getCamera()
    {
        return m_camera;
    }
}