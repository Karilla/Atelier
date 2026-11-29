#include <Atelier/Camera/FlyCamera.hpp>
#include <Atelier/Input/InputKey.hpp>

namespace Atelier::Camera
{
    FlyCamera::FlyCamera(float fov, float aspectRatio) : m_pitch{0},
                                                         m_yaw{90},
                                                         m_camera{{0.0f, 0.0f, 0.0f}, fov, aspectRatio, {0.0f, 1.0f, 0.0f}}

    {
        using Atelier::Input::InputKey;
        m_input.setAction("up", InputKey::KEY_SPACE);
        m_input.setAction("w", InputKey::KEY_W);
        m_input.setAction("a", InputKey::KEY_A);
        m_input.setAction("s", InputKey::KEY_S);
        m_input.setAction("d", InputKey::KEY_D);
        m_camera.setPosition(position);
        m_camera.setPitch(m_pitch);
        m_camera.setYaw(m_yaw);
    }
}