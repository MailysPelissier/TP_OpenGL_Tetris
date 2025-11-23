#ifndef CUBE_H
#define CUBE_H

#include <vector>
#include "glm/glm.hpp"

#include "object.h"
#include "shader.h"

class Cube
{
private:
    std::vector<glm::vec3> vertex_buffer_cube;
    static std::vector<glm::vec3> vertex_buffer_cube_base;
    Object* objet;
    Shader* shader;
public:
    Cube(float _x, float _y, glm::vec3 _color);
    ~Cube();
    float x;
    float y;
    glm::vec3 color;
    std::vector<glm::vec3> translateCube(float x, float y, const std::vector<glm::vec3> &base);
    std::vector<glm::vec3> getVertexBufferCube();
    Object* getObjet();
    Shader* getShader();
};

#endif // CUBE_H
