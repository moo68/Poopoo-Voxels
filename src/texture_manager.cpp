#include "texture_manager.h"
#include "stb_image.h"
#include <iostream>


// Constructor
TextureManager::TextureManager() : ATLAS_SIZE(256) {}

// Loads a texture atlas into OpenGL based on the given filepath
// This should be a .png file
void TextureManager::loadAtlas(GLuint &atlas, const char* atlasFilePath)
{
    // Bind the atlas to OpenGL
    glGenTextures(1, &atlas);
    glBindTexture(GL_TEXTURE_2D, atlas);
    // Texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // Texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    int width, height, nrChannels;
    unsigned char *data = stbi_load(atlasFilePath, &width, &height, &nrChannels, 4); // RGBA
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D); 
    }
    else
    {
        std::cerr << "ERROR! FAILED TO LOAD TEXTURES!" << std::endl;
    }
    stbi_image_free(data);
}

// Returns the UVmin coordinate of a texture in the atlas based on that texture's ID
glm::vec2 TextureManager::getTextureUV(int textureID) // TODO: get rid of those magic numbers and use an ATLAS_SIZE variable
{
    if (textureID >= 0 && textureID < 256)
    {
        float uMin = (textureID % 16) * 0.0625f;
        float vMin = (std::floor(textureID / 16)) * 0.0625f;

        return glm::vec2(uMin, vMin);
    }

    // If textureID is invalid, return the undefined texture
    return glm::vec2(0.9375, 0.9375);
}

// Retruns the UVmin coordinate of a texture in the atlas based on a blockID and face
glm::vec2 TextureManager::getFaceTexture(uint16_t blockID, Face face)
{
    switch (blockID)
    {
        // Grass block
        case 1:
            if (face == Face::FRONT) return getTextureUV(1); // Grass side
            if (face == Face::BACK) return getTextureUV(1);
            if (face == Face::LEFT) return getTextureUV(1);
            if (face == Face::RIGHT) return getTextureUV(1);
            if (face == Face::BOTTOM) return getTextureUV(0); // Dirt
            if (face == Face::TOP) return getTextureUV(2); // Grass top
        // Dirt block
        case 2:
            if (face == Face::FRONT) return getTextureUV(0); // Dirt 
            if (face == Face::BACK) return getTextureUV(0);
            if (face == Face::LEFT) return getTextureUV(0);
            if (face == Face::RIGHT) return getTextureUV(0);
            if (face == Face::BOTTOM) return getTextureUV(0); 
            if (face == Face::TOP) return getTextureUV(0);
        // Stone block
        case 3:
            if (face == Face::FRONT) return getTextureUV(3); // Stone
            if (face == Face::BACK) return getTextureUV(3);
            if (face == Face::LEFT) return getTextureUV(3);
            if (face == Face::RIGHT) return getTextureUV(3);
            if (face == Face::BOTTOM) return getTextureUV(3);
            if (face == Face::TOP) return getTextureUV(3);
    }

    // If block type is invalid, return the undefined texture
    return getTextureUV(255);
}

