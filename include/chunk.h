#pragma once
#include "texture_manager.h"
#include <vector>
#include <array>

class ChunkManager;


enum class Neighbor 
{
    FRONT = 0,
    BACK = 1,
    LEFT = 2,
    RIGHT= 3,
    TOP = 4,
    BOTTOM = 5
};


/* The chunk class has 3 primary components that make up a single chunk:
 * Chunk coordinates (where the chunk exists in world space),
 * the blockData, which contains the blockID for each block in the chunk,
 * and a chunk's mesh (vertices and indices)
 *
 * It also contains an array of pointers that point to neighboring chunks,
 * which is useful for inter-chunk face culling
 */
class Chunk
{
private:
    // Variables
    static constexpr int CHUNK_SIZE = 32;

    // Since we're storing a 3D grid of blocks in a 1D array, we need a way to convert between the indices
    std::array<uint16_t, CHUNK_SIZE * CHUNK_SIZE * CHUNK_SIZE> blockData;

    std::vector<float> vertices;
    std::vector<GLuint> indices;
 
    bool isMeshBuilt = false; 

    // Methods 
    void generateBlockFace(int x, int y, int z, uint16_t ID, Face face, std::vector<float>& vertices, std::vector<GLuint>& indices);

    bool isValidIndex(int x, int y, int z, int chunkSize);
    inline constexpr int toIndex(int x, int y, int z); 

public:
    //Variables
    int xChunkCoord, yChunkCoord, zChunkCoord;
    std::array<Chunk*, 6> neighbors;
    bool isGenerated = false;

    // Methods
    Chunk(int x, int y, int z, std::array<uint16_t, CHUNK_SIZE * CHUNK_SIZE * CHUNK_SIZE> blockData);
    void generateMesh(ChunkManager* chunkManager);
    
    std::vector<float>& getVertices();
    std::vector<GLuint>& getIndices();
    bool isBlockEmpty(int x, int y, int z);
};

