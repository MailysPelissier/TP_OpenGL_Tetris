#ifndef FORME_H
#define FORME_H

#include <vector>
#include "glm/glm.hpp"

#include "cube.h"
#include "object.h"
#include "shader.h"

class Forme
{
private:
    std::vector<glm::vec2> liste_coordonnees;
    Shader* shader;
    Object* objet;
public:
    Forme();
    ~Forme();
    glm::vec3 color;
    glm::ivec2 positionForme;
    std::vector<glm::vec3> createVertexBuffer();
    Object* getObjet();
    Shader* getShader();
    std::vector<glm::ivec2> getPositionsCubes();
};

#endif
