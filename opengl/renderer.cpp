#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "renderer.h"

void GLClearError()
{
    while (glGetError() != GL_NO_ERROR);
}

bool GLLogCall(const char* function, const char* file, int line)
{
    while (GLenum error = glGetError()) {
        std::cout << "[OpenGL error] " << error
                  << " : " << function
                  << " " << file << ":" << line << std::endl;
        return false;
    }
    return true;
}

Renderer::Renderer()
{
}

void Renderer::Draw(const Object* obj, const Shader* shader) const
{
    shader->Bind();
    obj->Bind();
    obj->Draw();
    obj->Unbind();
}

void Renderer::Clear() const
{
    GLCall(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));
}

