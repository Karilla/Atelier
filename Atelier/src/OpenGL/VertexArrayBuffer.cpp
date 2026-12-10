#include <Atelier/OpenGL/VertexArrayBuffer.hpp>
#include <glad/glad.h>
#include <utility>

namespace Atelier::OpenGL
{

    VertexArrayBuffer::VertexArrayBuffer()
    {
        glGenVertexArrays(1, &m_uid);
    }

    VertexArrayBuffer::~VertexArrayBuffer()
    {
        glDeleteVertexArrays(1, &m_uid);
    }

    VertexArrayBuffer::VertexArrayBuffer(VertexArrayBuffer &&other) noexcept : m_indice_count{std::exchange(other.m_indice_count, 0)},
                                                                               m_layout_count{std::exchange(other.m_layout_count, 0)},
                                                                               m_uid{std::exchange(other.m_uid, 0)}
    {
    }

    VertexArrayBuffer &VertexArrayBuffer::operator=(VertexArrayBuffer &&other) noexcept
    {
        if (this != &other)
        {
            glDeleteVertexArrays(1, &m_uid);
            m_indice_count = std::exchange(other.m_indice_count, 0);
            m_layout_count = std::exchange(other.m_layout_count, 0);
            m_uid = std::exchange(other.m_uid, 0);
        }
        return *this;
    }

    void VertexArrayBuffer::addVertexLayout(VertexLayout layouts, VertexBufferObject &vbo)
    {
        bind();
        vbo.bind();
        size_t offset = 0;
        for (auto attribute : layouts.getAttributes())
        {
            glEnableVertexAttribArray(m_layout_count);
            glVertexAttribPointer(m_layout_count, attribute, GL_FLOAT, GL_FALSE, layouts.getStride(), reinterpret_cast<const void *>(offset));
            offset += attribute * sizeof(float);
            m_layout_count++;
        }
    }

    void VertexArrayBuffer::setIndexBuffer(ElementBufferObject &ebo)
    {
        m_indice_count = ebo.getCount();
        bind();
        ebo.bind();
    }

    void VertexArrayBuffer::bind()
    {
        glBindVertexArray(m_uid);
    }

    void VertexArrayBuffer::unbind()
    {
        glBindVertexArray(0);
    }

    unsigned int VertexArrayBuffer::getIndiceCount()
    {
        return m_indice_count;
    }

}