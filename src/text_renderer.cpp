#include "text_renderer.h"
#include "texture_manager.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>


// Constructor
TextRenderer::TextRenderer(TextureManager& textureManager) : textVBO(0), textVAO(0), 
    vertices(0), textureManager(textureManager) {}

// Add text with given coordinates and size to the renderer to be rendered later 
void TextRenderer::addText(std::string text, float x, float y, float size)
{ 
    float xMin, xMax, yMin, yMax, uMin, uMax, vMin, vMax;

    for (int i = 0; i < text.length(); i++)
    {
        char character = text[i];
        int ASCIICode = static_cast<int>(character);
        // The cell number for each character in fontAtlas corresponds to its ASCII value
        glm::vec2 UVmin = textureManager.getTextureUV(ASCIICode);

        xMin = x + (size * i);
        xMax = xMin + size;
        yMin = y;
        yMax = yMin + size;
        uMin = UVmin.x;
        uMax = uMin + 0.0625f; // TODO: Get rid of these magic numbers!
        vMin = UVmin.y; 
        vMax = vMin + 0.0625f;

        std::vector<float> characterVertices = {
            xMin,   yMin,   uMin,   vMin,
            xMin,   yMax,   uMin,   vMax,
            xMax,   yMax,   uMax,   vMax,
            xMax,   yMax,   uMax,   vMax,
            xMax,   yMin,   uMax,   vMin,
            xMin,   yMin,   uMin,   vMin};
        vertices.insert(vertices.end(), characterVertices.begin(), characterVertices.end());
    }
}

// Generates necessary OpenGL nonsense for all added text so that text can be rendered
void TextRenderer::generateText()
{ 
    int vertVecSize = vertices.size(); 
    int verticesSize = sizeof(float) * vertVecSize;

    if (isGenerated == false)
    {
        glGenVertexArrays(1, &textVAO);
        glGenBuffers(1, &textVBO);
    }
    // Bind textVAO
    glBindVertexArray(textVAO);
    // Bind and fill textVBO
    glBindBuffer(GL_ARRAY_BUFFER, textVBO);
    glBufferData(GL_ARRAY_BUFFER, verticesSize, vertices.data(), GL_DYNAMIC_DRAW);
    // Vertex Attribute: position (vec2)
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // Vertex Attribute: texCoord (vec2)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // Unbind
    glBindVertexArray(0);

    isGenerated = true;
}

// Renders text given to the text renderer on screen
void TextRenderer::renderText(Shader& textShader, GLuint fontAtlas, Window& window)
{
    glm::mat4 ortho = glm::ortho(0.0f, static_cast<float>(window.getWidth()), static_cast<float>(window.getHeight()), 0.0f);
    textShader.use();
    unsigned int orthoLoc = glGetUniformLocation(textShader.program, "ortho");
    glUniformMatrix4fv(orthoLoc, 1, GL_FALSE, glm::value_ptr(ortho));  
    // Bind textures
    glBindVertexArray(textVAO);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND); // Enable blending
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // Standard alpha blending
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, fontAtlas); 
    glDrawArrays(GL_TRIANGLES, 0, vertices.size());
    glBindVertexArray(0);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);

    vertices.clear(); // Not very optimized for plain static text, just FYI
}

