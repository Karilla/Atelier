#pragma once
#include <Atelier/Window.hpp>
#include <Atelier/OpenGL/ElementBufferObject.hpp>
#include <Atelier/OpenGL/VertexArrayBuffer.hpp>
#include <Atelier/OpenGL/VertexBufferObject.hpp>
#include <Atelier/OpenGL/Shader.hpp>
#include <Atelier/OpenGL/Texture.hpp>
#include <Atelier/Graphics/Renderer.hpp>
#include <Atelier/Input/InputManager.hpp>
#include <Atelier/Camera/FlyCamera.hpp>
#include <vector>
#include <Cube.hpp>
#include <string>
namespace Platformer
{
    class Application
    {
    private:
        Atelier::Window window;
        Atelier::OpenGL::Shader shader;
        Atelier::OpenGL::Texture texture1;
        Atelier::Graphics::Renderer renderer;
        Atelier::Input::InputManager input;
        Atelier::Camera::FlyCamera flyCamera;
        std::vector<Cube> cubes;

    public:
        Application(const int width, const int height, std::string title);
        ~Application();

        void run();
    };
}