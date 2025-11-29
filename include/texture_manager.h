#pragma once
#include "glad/glad.h"
#include <glm/glm.hpp>


// Enum of the 6 possible faces of a block
// Since block faces are tied so closely to textures, this enum lives here
enum class Face
{
    FRONT,
    BACK,
    LEFT,
    RIGHT,
    TOP,
    BOTTOM
};


/* The Texture Manager is meant to load a texture atlas into OpenGL and
 * provide the necessary functions to retrieve specific textures in the atlas
 */
class TextureManager
{
private:
    // Variables 
    const int ATLAS_SIZE; // Pixel width/height of the atlas

public:
    // Methods
    TextureManager();

    void loadAtlas(GLuint& atlas, const char* atlasFilePath);
    
    static glm::vec2 getTextureUV(int textureID);
    static glm::vec2 getFaceTexture(uint16_t blockID, Face face); 
};

