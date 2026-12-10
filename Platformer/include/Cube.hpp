#pragma once

#include <Atelier/OpenGL/VertexArrayBuffer.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
namespace Platformer
{
    namespace gl = Atelier::OpenGL;
    class Cube
    {
    private:
        gl::VertexBufferObject m_vbo;
        gl::VertexArrayBuffer m_vao;
        gl::ElementBufferObject m_ebo;
        glm::vec3 m_position;

    public:
        Cube(glm::vec3 position);

        glm::mat4 getModelMatrix();

        gl::VertexArrayBuffer &getVao();
    };
}