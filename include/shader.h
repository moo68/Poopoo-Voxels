#pragma once
#include <string>


class Shader 
{
private:
    unsigned int vertexShader;
    unsigned int fragmentShader;
    std::string vertexShaderSourceStr;
    std::string fragmentShaderSourceStr; 
    std::string vertexPath;
    std::string fragmentPath;

    std::string loadShaderSource(const std::string& filePath);
    void compileVertexShader();
    void compileFragmentShader();
    void linkShaderProgram();

public:
    unsigned int program;
    
    Shader(const std::string& vertexPath, const std::string& fragmentPath); 
    ~Shader();
    void use();
};

