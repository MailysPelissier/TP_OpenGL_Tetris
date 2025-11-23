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

#include "shader.h"
#include "renderer.h"


Shader::Shader(std::string vertex_file_path, std::string fragment_file_path)
    :m_VertexShaderFilePath(vertex_file_path), FragmentShaderFilePath(fragment_file_path), m_rendererID(0)
{
    m_rendererID = LoadShaders(m_VertexShaderFilePath, FragmentShaderFilePath);
}

Shader::~Shader()
{
    GLCall(glDeleteProgram(m_rendererID));
}

void Shader::Bind() const
{
    GLCall(glUseProgram(m_rendererID));
}

void Shader::Unbind() const
{
    GLCall(glUseProgram(0));
}

unsigned int Shader::GetUniformLocation(const std::string &name)
{
    if (m_UniformLocationCache.find(name)!= m_UniformLocationCache.end()){
        return m_UniformLocationCache[name];
    }
    int location = glGetUniformLocation(m_rendererID, name.c_str());
    if (location == -1){
        std::cout<<"Warning: uniform '"<< name << "' doesn't exist!"<<std::endl;
    }
    m_UniformLocationCache[name] = location;

    return location;
}

void Shader::setUniform1i(std::string name, int value)
{
    GLCall(glUniform1i(GetUniformLocation(name), value));
}

void Shader::setUniform1f(std::string name, float value)
{
    GLCall(glUniform1f(GetUniformLocation(name), value));
}

void Shader::setUniform3f(std::string name, float value1, float value2, float value3)
{
    GLCall(glUniform3f(GetUniformLocation(name), value1, value2, value3));
}

void Shader::setUniform4f(std::string name, float value1, float value2, float value3, float value4)
{
    GLCall(glUniform4f(GetUniformLocation(name), value1, value2, value3, value4));
}

void Shader::setUniform3fv(std::string name, glm::vec3 vect)
{
    GLCall(glUniform3fv(GetUniformLocation(name), 1, &vect[0]));
}

void Shader::setUniformMat4f(std::string name, glm::mat4 mat)
{
    GLCall(glUniformMatrix4fv(GetUniformLocation(name) ,1 ,GL_FALSE ,&mat[0][0]));
}

GLuint Shader::LoadShaders(const std::string vertex_file_path,const std::string fragment_file_path){

    // Create the shaders
    GLuint VertexShaderID = glCreateShader(GL_VERTEX_SHADER);
    GLuint FragmentShaderID = glCreateShader(GL_FRAGMENT_SHADER);

    // Read the Vertex Shader code from the file
    std::string VertexShaderCode;
    std::ifstream VertexShaderStream(vertex_file_path, std::ios::in);
    if(VertexShaderStream.is_open()){
        std::stringstream sstr;
        sstr << VertexShaderStream.rdbuf();
        VertexShaderCode = sstr.str();
        VertexShaderStream.close();
    }else{
        std::cout<<"Impossible to open "<< vertex_file_path <<std::endl;
        getchar();
        return 0;
    }

    // Read the Fragment Shader code from the file
    std::string FragmentShaderCode;
    std::ifstream FragmentShaderStream(fragment_file_path, std::ios::in);
    if(FragmentShaderStream.is_open()){
        std::stringstream sstr;
        sstr << FragmentShaderStream.rdbuf();
        FragmentShaderCode = sstr.str();
        FragmentShaderStream.close();
    }

    GLint Result = GL_FALSE;
    int InfoLogLength;


    // Compile Vertex Shader
    char const * VertexSourcePointer = VertexShaderCode.c_str();
    glShaderSource(VertexShaderID, 1, &VertexSourcePointer , NULL);
    glCompileShader(VertexShaderID);

    // Check Vertex Shader
    glGetShaderiv(VertexShaderID, GL_COMPILE_STATUS, &Result);
    glGetShaderiv(VertexShaderID, GL_INFO_LOG_LENGTH, &InfoLogLength);
    if ( InfoLogLength > 0 ){
        std::vector<char> VertexShaderErrorMessage(InfoLogLength+1);
        glGetShaderInfoLog(VertexShaderID, InfoLogLength, NULL, &VertexShaderErrorMessage[0]);
        printf("%s\n", &VertexShaderErrorMessage[0]);
    }



    // Compile Fragment Shader
    char const * FragmentSourcePointer = FragmentShaderCode.c_str();
    glShaderSource(FragmentShaderID, 1, &FragmentSourcePointer , NULL);
    glCompileShader(FragmentShaderID);

    // Check Fragment Shader
    glGetShaderiv(FragmentShaderID, GL_COMPILE_STATUS, &Result);
    glGetShaderiv(FragmentShaderID, GL_INFO_LOG_LENGTH, &InfoLogLength);
    if ( InfoLogLength > 0 ){
        std::vector<char> FragmentShaderErrorMessage(InfoLogLength+1);
        glGetShaderInfoLog(FragmentShaderID, InfoLogLength, NULL, &FragmentShaderErrorMessage[0]);
        printf("%s\n", &FragmentShaderErrorMessage[0]);
    }



    // Link the program
    printf("Linking program\n");
    GLuint ProgramID = glCreateProgram();
    glAttachShader(ProgramID, VertexShaderID);
    glAttachShader(ProgramID, FragmentShaderID);
    glLinkProgram(ProgramID);


    glValidateProgram(ProgramID);

    // Check the program
    glGetProgramiv(ProgramID, GL_LINK_STATUS, &Result);
    glGetProgramiv(ProgramID, GL_INFO_LOG_LENGTH, &InfoLogLength);
    if ( InfoLogLength > 0 ){
        std::vector<char> ProgramErrorMessage(InfoLogLength+1);
        glGetProgramInfoLog(ProgramID, InfoLogLength, NULL, &ProgramErrorMessage[0]);
        printf("%s\n", &ProgramErrorMessage[0]);
    }


    glDetachShader(ProgramID, VertexShaderID);
    glDetachShader(ProgramID, FragmentShaderID);

    glDeleteShader(VertexShaderID);
    glDeleteShader(FragmentShaderID);

    return ProgramID;
}
