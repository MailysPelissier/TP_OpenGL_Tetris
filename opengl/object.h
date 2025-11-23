#ifndef OBJECT_H
#define OBJECT_H

#include <glm/glm.hpp>
#include <iostream>
#include <vector>

#include "vertexbuffer.h"
#include "vertexarray.h"
#include "uvbuffer.h"
#include "texture.h"


class Object
{
private:
    VertexArray vao;
    size_t vertexCount;
    VertexBuffer *m_vb;
    UVBuffer *m_uvsb;
    Texture *m_texture;
public:
    Object(std::vector<glm::vec3> coord_sommets, std::vector<glm::vec2> coord_2d, std::string path);
    ~Object();
    void Bind() const;
    void Unbind() const;
    void Draw() const;
    glm::vec3 position;
    glm::vec3 rotationAngles;
    glm::mat4 GetModelMatrix();
};


#endif // OBJECT_H
