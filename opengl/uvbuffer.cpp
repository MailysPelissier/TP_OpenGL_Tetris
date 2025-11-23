#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/vec3.hpp>
#include <vector>

#include "uvbuffer.h"
#include "renderer.h"


UVBuffer::UVBuffer(const std::vector<glm::vec2> &coord_2d)
    :m_Size(coord_2d.size()*sizeof(glm::vec2))
{
    m_Count = m_Size/sizeof(coord_2d[0]);
    GLCall(glGenBuffers(1, &m_rendererID));
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, m_rendererID));
    GLCall(glBufferData(GL_ARRAY_BUFFER, m_Size, &coord_2d[0], GL_STATIC_DRAW));
}

UVBuffer::~UVBuffer()
{
    GLCall(glDeleteBuffers(1, &m_rendererID));
}

void UVBuffer::Bind(int index) const
{
    GLCall(glEnableVertexAttribArray(index));
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, m_rendererID));
    GLCall(glVertexAttribPointer(index, 2, GL_FLOAT, GL_FALSE, 0, (void*)0));
}

void UVBuffer::Unbind() const
{
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, 0));
}

unsigned int UVBuffer::GetSize() const
{
    return m_Size;
}

unsigned int UVBuffer::GetCount() const
{
    return m_Count;
}
