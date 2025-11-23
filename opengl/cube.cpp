#include "cube.h"

std::vector<glm::vec3> Cube::vertex_buffer_cube_base = {
    glm::vec3(0.0f,0.0f,0.0f),
    glm::vec3(0.0f,0.0f,1.0f),
    glm::vec3(0.0f,1.0f,1.0f),
    glm::vec3(1.0f,1.0f,0.0f),
    glm::vec3(0.0f,0.0f,0.0f),
    glm::vec3(0.0f,1.0f,0.0f),
    glm::vec3(1.0f,0.0f,1.0f),
    glm::vec3(0.0f,0.0f,0.0f),
    glm::vec3(1.0f,0.0f,0.0f),
    glm::vec3(1.0f,1.0f,0.0f),
    glm::vec3(1.0f,0.0f,0.0f),
    glm::vec3(0.0f,0.0f,0.0f),
    glm::vec3(0.0f,0.0f,0.0f),
    glm::vec3(0.0f,1.0f,1.0f),
    glm::vec3(0.0f,1.0f,0.0f),
    glm::vec3(1.0f,0.0f,1.0f),
    glm::vec3(0.0f,0.0f,1.0f),
    glm::vec3(0.0f,0.0f,0.0f),
    glm::vec3(0.0f,1.0f,1.0f),
    glm::vec3(0.0f,0.0f,1.0f),
    glm::vec3(1.0f,0.0f,1.0f),
    glm::vec3(1.0f,1.0f,1.0f),
    glm::vec3(1.0f,0.0f,0.0f),
    glm::vec3(1.0f,1.0f,0.0f),
    glm::vec3(1.0f,0.0f,0.0f),
    glm::vec3(1.0f,1.0f,1.0f),
    glm::vec3(1.0f,0.0f,1.0f),
    glm::vec3(1.0f,1.0f,1.0f),
    glm::vec3(1.0f,1.0f,0.0f),
    glm::vec3(0.0f,1.0f,0.0f),
    glm::vec3(1.0f,1.0f,1.0f),
    glm::vec3(0.0f,1.0f,0.0f),
    glm::vec3(0.0f,1.0f,1.0f),
    glm::vec3(1.0f,1.0f,1.0f),
    glm::vec3(0.0f,1.0f,1.0f),
    glm::vec3(1.0f,0.0f,1.0f)
};

Cube::Cube(float _x, float _y, glm::vec3 _color)
{
    x = _x;
    y = _y;
    color = _color;
    vertex_buffer_cube = translateCube(x, y, vertex_buffer_cube_base);
    std::vector<glm::vec2> empty_uvs(vertex_buffer_cube.size(), glm::vec2(0.0f));
    objet = new Object(vertex_buffer_cube, empty_uvs, "");
    std::string path = "/home/mailys/mailys/ENSG/TSI/5_opengl/TP_OpenGL_Tetris/opengl/";
    shader = new Shader(path + "shaders/SimpleVertexShader.vertexshader", path + "shaders/SimpleFragmentShader.fragmentshader");
    shader->Bind();
    shader->setUniform3f("objectColor", color.x, color.y, color.z);
}

Cube::~Cube() {
    delete objet;
    delete shader;
}

std::vector<glm::vec3> Cube::translateCube(float x, float y, const std::vector<glm::vec3> &base)
{
    glm::vec3 offset(x, y, 0.0f);
    std::vector<glm::vec3> result;
    result.reserve(base.size());
    for (const auto &v : base)
        result.push_back(v + offset);
    return result;
}

std::vector<glm::vec3> Cube::getVertexBufferCube()
{
    return vertex_buffer_cube;
}

Object* Cube::getObjet() {
    return objet;
}

Shader* Cube::getShader() {
    return shader;
}
