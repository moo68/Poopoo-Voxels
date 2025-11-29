#include "camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


// Constructor
Camera::Camera(Window window, glm::vec3 position, float FOV) : cameraPosition(position), 
    cameraFront({0.0f, 0.0f, -1.0f}), cameraUp({0.0f, 1.0f, 0.0f}), firstMouse(true),
    yaw(-90.0f), pitch(0.0f), FOV(FOV), window(window) 
{
    lastX = window.getWidth() / 2;
    lastY = window.getHeight() / 2;
}

// Actually use the camera in the render loop
void Camera::use(Shader shader)
{
    // Matrix transformations (camera)
        glm::mat4 view = glm::lookAt(cameraPosition, cameraPosition + cameraFront, cameraUp);
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), 
            (float)window.getWidth() / (float)window.getHeight(), 0.1f, 512.0f); 
        shader.use();
        unsigned int viewLoc = glGetUniformLocation(shader.program, "view");
        unsigned int projectionLoc = glGetUniformLocation(shader.program, "projection"); 
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
}

