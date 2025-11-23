#include <GL/glew.h>
#include "glm/gtx/transform.hpp"

#include "object.h"
#include "renderer.h"

Object::Object(std::vector<glm::vec3> coord_sommets,
               std::vector<glm::vec2> coord_2d,
               std::string path)
    : m_vb(nullptr), m_uvsb(nullptr), m_texture(nullptr),
    position(0,0,0), rotationAngles(0,0,0)
{
    // --- Creation des buffers ---
    m_vb = new VertexBuffer(coord_sommets);

    if (!coord_2d.empty())
        m_uvsb = new UVBuffer(coord_2d);

    if (!path.empty())
        m_texture = new Texture(path);

    vertexCount = coord_sommets.size();

    // --- VAO propre à l'objet ---
    vao.Bind();

    // Position
    m_vb->Bind(0);
    GLCall(glEnableVertexAttribArray(0));
    GLCall(glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0));

    // UV
    if (m_uvsb) {
        m_uvsb->Bind(1);
        GLCall(glEnableVertexAttribArray(1));
        GLCall(glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, (void*)0));
    }

    vao.Unbind();
}

Object::~Object()
{
    delete m_vb;
    if (m_uvsb) delete m_uvsb;
    if (m_texture) delete m_texture;
}

void Object::Bind() const
{
    vao.Bind();
    if (m_texture)
        m_texture->Bind(0);
}

void Object::Unbind() const
{
    vao.Unbind();
    if (m_texture)
        m_texture->Unbind();
}

void Object::Draw() const
{
    vao.Bind();
    GLCall(glDrawArrays(GL_TRIANGLES, 0, vertexCount));
    vao.Unbind();
}

glm::mat4 Object::GetModelMatrix()
{
    glm::mat4 m = glm::translate(glm::mat4(1), position);
    m = glm::rotate(m, rotationAngles.x, glm::vec3(1,0,0));
    m = glm::rotate(m, rotationAngles.y, glm::vec3(0,1,0));
    m = glm::rotate(m, rotationAngles.z, glm::vec3(0,0,1));
    return m;
}
