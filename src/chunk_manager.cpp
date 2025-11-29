#include "chunk_manager.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>


// Constructor
ChunkManager::ChunkManager() 
{ 
    chunkMap.reserve(1024);
    currentChunks.reserve(2048);
}

// Apply model matrix transformations on every active chunk based on chunk coords
// This needs to be called every single frame
void ChunkManager::renderWorld(unsigned int shaderProgram)
{
    for (int i = 0; i < currentChunks.size(); i++)
    {
        // Store the reference to the current chunk in currentChunk
        Chunk& currentChunk = chunkMap.at(currentChunks[i]).chunk;

        // Translate currentChunk's world position with model matrix 
        glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(
            currentChunk.xChunkCoord * CHUNK_SIZE, 
            currentChunk.yChunkCoord * CHUNK_SIZE, 
            currentChunk.zChunkCoord * CHUNK_SIZE));
        unsigned int modelLoc = glGetUniformLocation(shaderProgram, "model");
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

        // Bind currentChunk's VAO
        GLuint VAO = chunkMap.at(currentChunks[i]).VAO;
        glBindVertexArray(VAO);

        // Draw the chunk to the screen!!!
        glDrawElements(GL_TRIANGLES, currentChunk.getIndices().size(), GL_UNSIGNED_INT, 0);

        // Clear the VAO
        glBindVertexArray(0);
    }
}

// Take a chunk's mesh and coordinates and give it unique OpenGL buffers and objects 
void ChunkManager::generateChunk(chunkCoords chunkCoords)
{
    // If the chunk exists in chunkMap/chunkStorage
    if (chunkMap.find(chunkCoords) != chunkMap.end())
    {
        // Store the reference to the chunk in currentChunk
        Chunk& currentChunk = chunkMap.at(chunkCoords).chunk;

        // Get the size (in bytes) of vertices and indices
        int vertVecSize = currentChunk.getVertices().size();
        int verticesSize = sizeof(float) * vertVecSize;
        int indexVecSize = currentChunk.getIndices().size();
        int indicesSize = sizeof(int) * indexVecSize; 

        // Generate buffers directly into the chunkData stored in chunkMap 
        chunkData& data = chunkMap.at(chunkCoords);
        // Only generate new buffers if the chunk hasn't been generated yet
        if (currentChunk.isGenerated == false)
        {
            glGenVertexArrays(1, &data.VAO);
            glGenBuffers(1, &data.VBO);
            glGenBuffers(1, &data.EBO);
        }
        // Bind VBO, EBO and VAO
        glBindVertexArray(data.VAO);
        glBindBuffer(GL_ARRAY_BUFFER, data.VBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, data.EBO);
        // Define VBO and EBO data
        glBufferData(GL_ARRAY_BUFFER, verticesSize, currentChunk.getVertices().data(), GL_STATIC_DRAW);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicesSize, currentChunk.getIndices().data(), GL_STATIC_DRAW);
        // Define vertex attributes
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
    }
}

// Regenerate an already existing chunk's mesh, then add its updated data into OpenGL
void ChunkManager::regenerateChunk(chunkCoords chunkCoords)
{  
    Chunk& chunk = chunkMap.at(chunkCoords).chunk;
    chunk.generateMesh(this);
    generateChunk(chunkCoords);
}

// Add a chunk coordinate to the list of currently active chunks
// If the chunk isn't already in the chunkMap/chunkStorage, also add it
// Note that this is also when a chunk's mesh gets generated
void ChunkManager::addCurrentChunk(chunkCoords chunkCoords, Noise& noise)
{
    currentChunks.push_back(chunkCoords);

    // If the chunk isn't in chunkMap/chunkStorage, add it
    if (chunkMap.find(chunkCoords) == chunkMap.end())
    {
        // Add an entire chunk object into chunkStorage
        // This should only ever happen the first time its generated
        // TODO: Just use a single chunkCoords struct? Make it a tuple?
        Chunk currentChunk(chunkCoords.x, chunkCoords.y, chunkCoords.z, getBlockData(chunkCoords, noise));  
        chunkStorage.emplace_back(currentChunk); 

        // Now that the new chunk is in chunkStorage, create a reference to it
        // and add its data into the unordered_map
        Chunk& chunkRef = chunkStorage.back();
        chunkData currentChunkData = {chunkRef, 0, 0, 0};
        chunkMap.emplace(chunkCoords, currentChunkData);

        // Generate the chunk's mesh using the reference
        chunkRef.generateMesh(this);
    }
}

// Returns a pointer to the specified chunk
Chunk* ChunkManager::getChunk(chunkCoords chunkCoords)
{
    // If the chunk exists
    if (chunkMap.find(chunkCoords) != chunkMap.end())
    {
        return &chunkMap.at(chunkCoords).chunk; // Reference casted into pointer
    }

    // If it doesn't exist, return null
    return nullptr;
}

// Generate the approprite block data for a given chunk 
std::array<uint16_t, 32 * 32 * 32> ChunkManager::getBlockData(chunkCoords chunkCoords, Noise& noise)
{
    const int CHUNK_SIZE = 32; 
 
    // Create a 3D array of voxel structs with a size of CHUNK_SIZE^3
    std::array<uint16_t, CHUNK_SIZE * CHUNK_SIZE * CHUNK_SIZE> blockData;
    // Populate blockData with voxels of type 1
    for (int x = 0; x < CHUNK_SIZE; x++)
    {
        for (int y = 0; y < CHUNK_SIZE; y++)
        {    
            for (int z = 0; z < CHUNK_SIZE; z++)
            {
                // Get global block coordinates--required for proper generation
                int worldX = (chunkCoords.x * CHUNK_SIZE) + x;
                int worldY = (chunkCoords.y * CHUNK_SIZE) + y;
                int worldZ = (chunkCoords.z * CHUNK_SIZE) + z;

                // Get the index that needs to be accessed in the 1D array based on 3D coords
                int index = x * CHUNK_SIZE * CHUNK_SIZE + y * CHUNK_SIZE + z;
               
                // Sample perlin noise at the given x and z coordinates
                // This returns a value between -1 and 1
                float scale = 0.01f;
                float perlinSample = noise.samplePerlinOctaves((float)worldX, (float)worldZ, 4, 1.0f, 0.01f, 0.5f, 2.0f); 
                // Convert that perlin sample into a useful y-axis coordinate
                float normalizedSample = (perlinSample + 1.0f) / 2.0f;
                int terrainHeight = normalizedSample * 64; 

                // If the y coordinate is greater than the height sampled by the
                // terrain noise, no block is generated
                if (worldY > terrainHeight)
                {
                    blockData[index] = 0;
                }
                // If the y coordinate is less than or equal to the height
                // sampled by the terrain noise, we know there must be a block there
                else
                {
                    // If the y coordinate is exactly equal to the terrain noise
                    // (i.e. the top layer of the terrain), generate grass
                    if (worldY == terrainHeight)
                    {
                        blockData[index] = 1;
                    }
                    // If the y coordinate is 1-4 blocks beneath the surface,
                    // generate dirt
                    else if (worldY <= (terrainHeight - 1) && worldY >= (terrainHeight - 4))
                    {
                        blockData[index] = 2;
                    }
                    // Otherwise, generate stone
                    else
                    {
                        blockData[index] = 3;
                    }
                } 
            }
        }
    }

    return blockData;
}
