#ifndef TERRAIN_H
#define TERRAIN_H

#include <vector>
#include "glm/glm.hpp"

#include "cube.h"
#include "object.h"
#include "shader.h"

class Terrain
{
private:
    std::vector<glm::vec2> liste_coordonnees;
    Object* objet;
    Shader* shader;
public:
    Terrain();
    ~Terrain();
    glm::vec3 color;
    std::vector<glm::vec3> createVertexBuffer();
    Object* getObjet();
    Shader* getShader();
};

#endif
