#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "vertexarray.h"
#include "renderer.h"


VertexArray::VertexArray()
{
    GLCall(glGenVertexArrays(1, &m_rendererID));
}

VertexArray::~VertexArray()
{
    GLCall(glDeleteVertexArrays(1, &m_rendererID));
}

void VertexArray::Bind() const
{
    GLCall(glBindVertexArray(m_rendererID));
}

void VertexArray::Unbind() const
{
    GLCall(glBindVertexArray(0));
}
