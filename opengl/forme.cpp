#include "forme.h"

Forme::Forme()
{
    std::vector<glm::vec2> liste_forme_1 = {
        glm::vec2(0.0f,0.0f),
        glm::vec2(0.0f,1.0f),
        glm::vec2(1.0f,0.0f),
        glm::vec2(-1.0f,0.0f),
    };
    std::vector<glm::vec2> liste_forme_2 = {
        glm::vec2(0.0f,0.0f),
        glm::vec2(0.0f,1.0f),
        glm::vec2(0.0f,2.0f),
        glm::vec2(-1.0f,0.0f),
    };
    std::vector<glm::vec2> liste_forme_3 = {
        glm::vec2(0.0f,0.0f),
        glm::vec2(0.0f,1.0f),
        glm::vec2(0.0f,2.0f),
        glm::vec2(1.0f,0.0f),
    };
    std::vector<glm::vec2> liste_forme_4 = {
        glm::vec2(0.0f,0.0f),
        glm::vec2(0.0f,1.0f),
        glm::vec2(1.0f,1.0f),
        glm::vec2(1.0f,2.0f),
    };
    std::vector<glm::vec2> liste_forme_5 = {
        glm::vec2(0.0f,0.0f),
        glm::vec2(0.0f,1.0f),
        glm::vec2(-1.0f,1.0f),
        glm::vec2(-1.0f,2.0f),
    };
    std::vector<glm::vec2> liste_forme_6 = {
        glm::vec2(-1.0f,0.0f),
        glm::vec2(0.0f,0.0f),
        glm::vec2(1.0f,0.0f),
        glm::vec2(2.0f,0.0f),
    };
    std::vector<std::vector<glm::vec2>> liste_coordonnees_forme = {
        liste_forme_1,
        liste_forme_2,
        liste_forme_3,
        liste_forme_4,
        liste_forme_5,
        liste_forme_6
    };
    int randomNum = rand() % liste_coordonnees_forme.size();
    liste_coordonnees = liste_coordonnees_forme[randomNum];

    color = glm::vec3(
        (float)rand() / RAND_MAX,
        (float)rand() / RAND_MAX,
        (float)rand() / RAND_MAX
    );

    positionForme = glm::ivec2(5, 13);

    std::vector<glm::vec3> vertex_buffer = createVertexBuffer();
    std::vector<glm::vec2> empty_uvs(vertex_buffer.size(), glm::vec2(0.0f));
    objet = new Object(vertex_buffer, empty_uvs, "");
    objet->position = glm::vec3(positionForme.x, positionForme.y, 0.0f);

    std::string path = "/home/mailys/mailys/ENSG/TSI/5_opengl/TP_OpenGL_Tetris/opengl/";
    shader = new Shader(path + "shaders/SimpleVertexShader.vertexshader", path + "shaders/SimpleFragmentShader.fragmentshader");
    shader->Bind();
    shader->setUniform3f("objectColor", color.x, color.y, color.z);
}

Forme::~Forme() {
    delete objet;
    delete shader;
}

std::vector<glm::vec3> Forme::createVertexBuffer() {
    std::vector<glm::vec3> vertex_buffer;
    for (const auto &coord : liste_coordonnees) {
        Cube cube(coord.x, coord.y, color);
        std::vector<glm::vec3> vb_cube = cube.getVertexBufferCube();
        vertex_buffer.insert(vertex_buffer.end(), vb_cube.begin(), vb_cube.end());
    }
    return vertex_buffer;
}

Object* Forme::getObjet() {
    return objet;
}

Shader* Forme::getShader() {
    return shader;
}

std::vector<glm::ivec2> Forme::getPositionsCubes() {
    std::vector<glm::ivec2> cubes;
    for (auto &local : liste_coordonnees) {
        cubes.push_back(glm::ivec2(
            positionForme.x + local.x,
            positionForme.y + local.y
        ));
    }
    return cubes;
}
