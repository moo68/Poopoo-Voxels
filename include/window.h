#pragma once
#include <GLFW/glfw3.h>


class Window {
private:
    const char* name;
    int windowWidth;
    int windowHeight;
    GLFWwindow* outputWindow;

public:
    Window(const char* name);
    ~Window();
    int getWidth();
    int getHeight();
    GLFWwindow* getWindow();
};

