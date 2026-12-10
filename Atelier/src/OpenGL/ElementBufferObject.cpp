#include <Atelier/OpenGL/ElementBufferObject.hpp>
#include <glad/glad.h>
#include <utility>

namespace Atelier::OpenGL
{
    ElementBufferObject::ElementBufferObject(const unsigned int *data, const unsigned int size) : m_count{size}
    {
        glGenBuffers(1, &m_uid);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_uid);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_count, data, GL_STATIC_DRAW);
    }

    ElementBufferObject::ElementBufferObject(ElementBufferObject &&other) noexcept : m_count{std::exchange(other.m_count, 0)},
                                                                                     m_uid{std::exchange(other.m_uid, 0)}
    {
    }

    ElementBufferObject &ElementBufferObject::operator=(ElementBufferObject &&other) noexcept
    {
        if (this != &other)
        {
            glDeleteBuffers(1, &m_uid);
            m_uid = std::exchange(other.m_uid, 0);
            m_count = std::exchange(other.m_count, 0);
        }
        return *this;
    }

    ElementBufferObject::~ElementBufferObject()
    {
        glDeleteBuffers(1, &m_uid);
    }

    void ElementBufferObject::bind()
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_uid);
    }

    void ElementBufferObject::unbind()
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    }

    unsigned int ElementBufferObject::getCount()
    {
        return m_count / sizeof(unsigned int);
    }
}