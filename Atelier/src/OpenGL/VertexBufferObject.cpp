#include <Atelier/OpenGL/VertexBufferObject.hpp>
#include <glad/glad.h>
#include <utility>

namespace Atelier::OpenGL
{

    VertexBufferObject::VertexBufferObject(const float *data, const unsigned int size) : m_size{size}
    {
        glGenBuffers(1, &m_uid);
        glBindBuffer(GL_ARRAY_BUFFER, m_uid);
        glBufferData(GL_ARRAY_BUFFER, m_size, data, GL_STATIC_DRAW);
    }

    VertexBufferObject::VertexBufferObject(VertexBufferObject &&other) noexcept : m_size{std::exchange(other.m_size, 0)},
                                                                                  m_uid{std::exchange(other.m_uid, 0)}
    {
    }

    VertexBufferObject &VertexBufferObject::operator=(VertexBufferObject &&other) noexcept
    {
        if (this != &other)
        {
            glDeleteBuffers(1, &m_uid);
            m_size = std::exchange(other.m_size, 0);
            m_uid = std::exchange(other.m_uid, 0);
        }

        return *this;
    }

    VertexBufferObject::~VertexBufferObject()
    {
        glDeleteBuffers(1, &m_uid);
    }

    void VertexBufferObject::bind()
    {
        glBindBuffer(GL_ARRAY_BUFFER, m_uid);
    }

    void VertexBufferObject::unbind()
    {
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }

    unsigned int VertexBufferObject::getSize()
    {
        return m_size;
    }
}