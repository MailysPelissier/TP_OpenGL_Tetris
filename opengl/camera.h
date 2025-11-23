#ifndef CAMERA_H
#define CAMERA_H


#include "glm/glm.hpp"

#include "shader.h"


class Camera
{
private:
    float FoV;
    glm::mat4 viewMatrix;
    glm::mat4 projectionMatrix;
public:
    Camera(float width, float height);
    glm::vec3 position;
    float horizontalAngle;
    float verticalAngle;
    void computeMatrices(float width, float height);
    const glm::mat4 &getViewMatrix() const;
    const glm::mat4 &getProjectionMatrix() const;
    void setFoV(float fov);
    void Bind(Shader *shader);
};


#endif // CAMERA_H
