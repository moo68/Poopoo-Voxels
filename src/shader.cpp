#include "shader.h"
#include <glad/glad.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>


// Constructor
Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath) : 
program(0), vertexShader(0), fragmentShader(0), vertexShaderSourceStr(loadShaderSource(vertexPath)),
fragmentShaderSourceStr(loadShaderSource(fragmentPath))
{
    compileVertexShader();
    compileFragmentShader();
    linkShaderProgram();

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

// Read a .glsl file and return the contents of the file
std::string Shader::loadShaderSource(const std::string& filePath) 
{
    std::ifstream inputFile(filePath);
    if (!inputFile.is_open()) 
    {
        std::cerr << "ERROR! COULDN'T OPEN SHADER FILE AT " << filePath << std::endl;
    }

    std::stringstream buffer;
    buffer << inputFile.rdbuf();
    inputFile.close();

    std::string shaderSource = buffer.str();
    return shaderSource;
}

// Create and compile a vertex shader
void Shader::compileVertexShader()
{ 
    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    const char* source = vertexShaderSourceStr.c_str();
    glShaderSource(vertexShader, 1, &source, NULL);
    glCompileShader(vertexShader);
    // Throw an error if vertex shader can't compile
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) 
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog 
            << std::endl;
    }
}

// Create and compile a fragment shader
void Shader::compileFragmentShader()
{
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    const char* source = fragmentShaderSourceStr.c_str();
    glShaderSource(fragmentShader, 1, &source, NULL);
    glCompileShader(fragmentShader);
    // Throw an error if fragment shader can't compile
    int success;
    char infoLog[512];
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) 
    {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog 
            << std::endl;
    }
}

// Create a shader program and link a vertex and fragment shader to it
void Shader::linkShaderProgram()
{
    program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);
    // Throw an error if shaders fail to link together
    int success;
    char infoLog[512];       
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) 
    {
        glGetProgramInfoLog(program, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }
}

// Actually use the shader program while rendering
void Shader::use()
{
    glUseProgram(program);
}

Shader::~Shader()
{
    glDeleteProgram(program);
}

