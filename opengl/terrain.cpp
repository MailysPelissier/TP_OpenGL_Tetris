#include "terrain.h"

Terrain::Terrain()
{
    liste_coordonnees = {
        glm::vec2(0.0f,0.0f),
        glm::vec2(0.0f,1.0f),
        glm::vec2(0.0f,2.0f),
        glm::vec2(0.0f,3.0f),
        glm::vec2(0.0f,4.0f),
        glm::vec2(0.0f,5.0f),
        glm::vec2(0.0f,6.0f),
        glm::vec2(0.0f,7.0f),
        glm::vec2(0.0f,8.0f),
        glm::vec2(0.0f,9.0f),
        glm::vec2(0.0f,10.0f),
        glm::vec2(0.0f,11.0f),
        glm::vec2(0.0f,12.0f),
        glm::vec2(11.0f,0.0f),
        glm::vec2(11.0f,1.0f),
        glm::vec2(11.0f,2.0f),
        glm::vec2(11.0f,3.0f),
        glm::vec2(11.0f,4.0f),
        glm::vec2(11.0f,5.0f),
        glm::vec2(11.0f,6.0f),
        glm::vec2(11.0f,7.0f),
        glm::vec2(11.0f,8.0f),
        glm::vec2(11.0f,9.0f),
        glm::vec2(11.0f,10.0f),
        glm::vec2(11.0f,11.0f),
        glm::vec2(11.0f,12.0f),
        glm::vec2(1.0f,0.0f),
        glm::vec2(2.0f,0.0f),
        glm::vec2(3.0f,0.0f),
        glm::vec2(4.0f,0.0f),
        glm::vec2(5.0f,0.0f),
        glm::vec2(6.0f,0.0f),
        glm::vec2(7.0f,0.0f),
        glm::vec2(8.0f,0.0f),
        glm::vec2(9.0f,0.0f),
        glm::vec2(10.0f,0.0f),
    };

    color = glm::vec3(0.2f, 0.2f, 0.2f);

    std::vector<glm::vec3> vertex_buffer = createVertexBuffer();
    std::vector<glm::vec2> empty_uvs(vertex_buffer.size(), glm::vec2(0.0f));
    objet = new Object(vertex_buffer, empty_uvs, "");

    std::string path = "/home/mailys/mailys/ENSG/TSI/5_opengl/TP_OpenGL_Tetris/opengl/";
    shader = new Shader(path + "shaders/SimpleVertexShader.vertexshader", path + "shaders/SimpleFragmentShader.fragmentshader");
    shader->Bind();
    shader->setUniform3f("objectColor", color.x, color.y, color.z);
}

Terrain::~Terrain() {
    delete objet;
    delete shader;
}

std::vector<glm::vec3> Terrain::createVertexBuffer() {
    std::vector<glm::vec3> vertex_buffer;
    for (const auto &coord : liste_coordonnees) {
        Cube cube(coord.x, coord.y, color);
        std::vector<glm::vec3> vb_cube = cube.getVertexBufferCube();
        vertex_buffer.insert(vertex_buffer.end(), vb_cube.begin(), vb_cube.end());
    }
    return vertex_buffer;
}

Object* Terrain::getObjet() {
    return objet;
}

Shader* Terrain::getShader() {
    return shader;
}
