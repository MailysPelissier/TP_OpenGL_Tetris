#ifndef SHADER_H
#define SHADER_H


#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <string>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>


class Shader
{
private:
    unsigned int m_rendererID;
    std::string m_VertexShaderFilePath;
    std::string FragmentShaderFilePath;
    std::map<std::string, int> m_UniformLocationCache;
public:
    Shader(std::string vertex_file_path, std::string fragment_file_path);
    ~Shader();
    GLuint LoadShaders(const std::string vertex_file_path, const std::string fragment_file_path);
    void Bind() const;
    void Unbind() const;
    void setUniform1i(std::string name, int value);
    void setUniform1f(std::string name, float value);
    void setUniform3f(std::string name, float value1, float value2, float value3);
    void setUniform4f(std::string name, float value1, float value2, float value3, float value4);
    void setUniform3fv(std::string name, glm::vec3 vect);
    void setUniformMat4f(std::string name, glm::mat4 mat);
    unsigned int GetUniformLocation(const std::string &name);
};


#endif // SHADER_H
