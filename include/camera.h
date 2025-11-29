#pragma once
#include <glm/glm.hpp>
#include "window.h"
#include "shader.h"


class Camera
{
private:
    // Variables
    glm::vec3 cameraPosition;
    glm::vec3 cameraFront;
    glm::vec3 cameraUp;
    bool firstMouse;
    float yaw;
    float pitch;
    float lastX;
    float lastY;
    float FOV;
    Window window;

public:
    // Methods
    Camera(Window window, glm::vec3 position, float FOV);
    void use(Shader shader);
};

