#include <Application.hpp>
#include <Atelier/OpenGL/VertexLayout.hpp>
#include <Atelier/Graphics/TextureData.hpp>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace Platformer
{
    Application::Application(const int width, const int height, std::string title) : window(width, height, title),
                                                                                     shader("assets/shaders/basic.vert", "assets/shaders/basic.frag"),
                                                                                     texture1(Atelier::Graphics::TextureData("assets/texture/container.jpg")),
                                                                                     input(),
                                                                                     flyCamera(90, (float)window.getWidth() / (float)window.getHeight(), input)

    {

        cubes.push_back(Cube(glm::vec3(1.0f, 0.0f, 2.0f)));
        cubes.push_back(Cube(glm::vec3(3.0f, 2.0f, 1.0f)));
        cubes.push_back(Cube(glm::vec3(1.0f, 5.0f, 2.0f)));
        cubes.push_back(Cube(glm::vec3(1.0f, 0.0f, 7.0f)));

        window.setCursorLocked(true);
        window.setResizeCallback([this](int w, int h)
                                 { renderer.setViewport(w, h); 
                                if(h > 0){
                                    flyCamera.getCamera().setAspectRatio((float) w / (float)h);
                                } });

        window.setKeyCallback([this](int key, bool pressed)
                              { input.onKey(key, pressed); });

        window.setScrollCallback([this](double xoffset, double yoffset)
                                 { input.onScroll(xoffset, yoffset); });

        window.setMouseButtonCallback([this](int key, bool pressed)
                                      { input.onMouseButton(key, pressed); });
        window.setMouseCallback([this](double xoffset, double yoffset)
                                { input.onMouseMovement(xoffset, yoffset); });
    }

    Application::~Application()
    {
    }

    void Application::run()
    {
        double lastTime = window.getTime();
        while (!window.shouldClose())
        {
            double now = window.getTime();
            float deltaTime = static_cast<float>(now - lastTime);
            lastTime = now;

            input.update();
            window.pollEvents();
            flyCamera.update(deltaTime);

            renderer.clear(0.2f, 0.3f, 0.3f, 1.0f);
            for (int i = 0; i < cubes.size(); i++)
            {
                renderer.draw(cubes[i].getVao(), shader, texture1, cubes[i].getModelMatrix(), flyCamera.getCamera());
            }

            window.swapBuffers();
        }
    }
}