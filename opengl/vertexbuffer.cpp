#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <vector>

#include "vertexbuffer.h"
#include "renderer.h"


VertexBuffer::VertexBuffer(const std::vector<glm::vec3> &data)
    :m_Size(data.size()*sizeof(glm::vec3))
{
    m_Count = m_Size/sizeof(data[0]);
    GLCall(glGenBuffers(1, &m_rendererID));
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, m_rendererID));
    GLCall(glBufferData(GL_ARRAY_BUFFER, m_Size, &data[0], GL_STATIC_DRAW));
}

VertexBuffer::~VertexBuffer()
{
    GLCall(glDeleteBuffers(1, &m_rendererID));
}

void VertexBuffer::Bind(int index) const
{
    GLCall(glEnableVertexAttribArray(index));
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, m_rendererID));
    GLCall(glVertexAttribPointer(index, 3, GL_FLOAT, GL_FALSE, 0, (void*)0));
}

void VertexBuffer::Unbind() const
{
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, 0));
}

unsigned int VertexBuffer::GetSize() const
{
    return m_Size;
}

unsigned int VertexBuffer::GetCount() const
{
    return m_Count;
}
