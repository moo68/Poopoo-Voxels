#include "window.h"
#include <GLFW/glfw3.h>
#include <iostream>


// Constructor
Window::Window(const char* name) : name("Get a better window, loser"),
windowWidth(1920), windowHeight(1080), outputWindow(nullptr)
{
    // Get the primary monitor
    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    if (!monitor)
    {
        std::cerr << "ERROR! FAILED TO GET MONITOR!" << std::endl;
        glfwTerminate(); 
    }

    // Get the video mode
    const GLFWvidmode* videoMode = glfwGetVideoMode(monitor);
    if (!videoMode)
    {
        std::cerr << "ERROR! FAILED TO GET VIDEO MODE!" << std::endl;
        glfwTerminate(); 
    }

    // Assign window width and height based on screen resolution
    windowWidth = videoMode->width;
    windowHeight = videoMode->height;

    // Create a window
    outputWindow = glfwCreateWindow(windowWidth, windowHeight, name, monitor, NULL);
    if (!outputWindow)
    {
        std::cerr << "ERROR! FAILED TO CREATE WINDOW!" << std::endl;
        glfwTerminate(); 
    }
}

int Window::getWidth()
{
    return windowWidth;
}

int Window::getHeight()
{
    return windowHeight;
}

GLFWwindow* Window::getWindow()
{
    return outputWindow;
}

// Destructor
Window::~Window()
{
    glfwDestroyWindow(outputWindow);
}

