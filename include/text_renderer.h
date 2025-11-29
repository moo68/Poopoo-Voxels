#pragma once
#include "texture_manager.h"
#include "shader.h"
#include "window.h"
#include <glad/glad.h>
#include <vector>
#include <string>


class TextRenderer
{
private:
    // Variables
    GLuint textVBO, textVAO;
    std::vector<float> vertices;
    TextureManager& textureManager;
    bool isGenerated = false;

public:
    //Methods
    TextRenderer(TextureManager& textureManager);
    void addText(std::string text, float x, float y, float size);
    void addDynamicText(std::string text, float x, float y, float size);
    void generateText();
    void renderText(Shader& textShader, GLuint fontAtlas, Window& window);
};

