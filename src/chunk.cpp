#include "chunk.h"
#include "chunk_manager.h"


// Constructor
Chunk::Chunk(int x, int y, int z, std::array<uint16_t, CHUNK_SIZE * CHUNK_SIZE * CHUNK_SIZE> blockData)
 : xChunkCoord(x), yChunkCoord(y), zChunkCoord(z), blockData(blockData), vertices(0.0f), indices(0), 
    neighbors({nullptr, nullptr, nullptr, nullptr, nullptr, nullptr}) 
{
    vertices.reserve(262144);
    indices.reserve(262144);
}

// Generate a complete mesh for this chunk stored in indices and vertices
void Chunk::generateMesh(ChunkManager* chunkManager)
{
    // Ensure vertex and index data is fresh any time the mesh gets generated
    vertices.clear();
    indices.clear();

    // Initialize indices for neighbors array from Neighbor enum
    std::size_t frontNeighborIndex = static_cast<std::size_t>(Neighbor::FRONT);
    std::size_t backNeighborIndex = static_cast<std::size_t>(Neighbor::BACK);
    std::size_t leftNeighborIndex = static_cast<std::size_t>(Neighbor::LEFT);
    std::size_t rightNeighborIndex = static_cast<std::size_t>(Neighbor::RIGHT);
    std::size_t topNeighborIndex = static_cast<std::size_t>(Neighbor::TOP);
    std::size_t bottomNeighborIndex = static_cast<std::size_t>(Neighbor::BOTTOM);

    // Only actively grab pointers the very first time generating
    // After that, any pointers will be given to this chunk by other, newer, neighbors 
    if (!isMeshBuilt)
    {
        // Front neighbor
        if (neighbors[frontNeighborIndex] == nullptr)
        {
            Chunk* frontNeighbor = chunkManager->getChunk({xChunkCoord, yChunkCoord, zChunkCoord - 1}); 
            neighbors[frontNeighborIndex] = frontNeighbor;
        
            if(frontNeighbor != nullptr) 
            {
                frontNeighbor->neighbors[backNeighborIndex] = this;
                chunkManager->regenerateChunk({xChunkCoord, yChunkCoord, zChunkCoord - 1});
            }
        }
        // Back neighbor 
        if (neighbors[backNeighborIndex] == nullptr)
        {
            Chunk* backNeighbor = chunkManager->getChunk({xChunkCoord, yChunkCoord, zChunkCoord + 1});
            neighbors[backNeighborIndex] = backNeighbor;

            if(backNeighbor != nullptr)
            {
                backNeighbor->neighbors[frontNeighborIndex] = this;
                chunkManager->regenerateChunk({xChunkCoord, yChunkCoord, zChunkCoord + 1});
            }
        }
        // Left neighbor 
        if (neighbors[leftNeighborIndex] == nullptr)
        {
            Chunk* leftNeighbor = chunkManager->getChunk({xChunkCoord - 1, yChunkCoord, zChunkCoord});
            neighbors[leftNeighborIndex] = leftNeighbor;

            if(leftNeighbor != nullptr) 
            {
                leftNeighbor->neighbors[rightNeighborIndex] = this;
                chunkManager->regenerateChunk({xChunkCoord - 1, yChunkCoord, zChunkCoord});
            }
        }
        // Right neighbor 
        if (neighbors[rightNeighborIndex] == nullptr)
        {
            Chunk* rightNeighbor = chunkManager->getChunk({xChunkCoord + 1, yChunkCoord, zChunkCoord});
            neighbors[rightNeighborIndex] = rightNeighbor;

            if(rightNeighbor != nullptr)
            {
                rightNeighbor->neighbors[leftNeighborIndex] = this;
                chunkManager->regenerateChunk({xChunkCoord + 1, yChunkCoord, zChunkCoord});
            }
        }
        // Top neighbor 
        if (neighbors[topNeighborIndex] == nullptr)
        { 
            Chunk* topNeighbor = chunkManager->getChunk({xChunkCoord, yChunkCoord + 1, zChunkCoord}); 
            neighbors[topNeighborIndex] = topNeighbor;

            if(topNeighbor != nullptr)
            {
                topNeighbor->neighbors[bottomNeighborIndex] = this; 
                chunkManager->regenerateChunk({xChunkCoord, yChunkCoord + 1, zChunkCoord});
            }
        }
        // Bottom neighbor 
        if (neighbors[bottomNeighborIndex] == nullptr)
        {
            Chunk* bottomNeighbor = chunkManager->getChunk({xChunkCoord, yChunkCoord - 1, zChunkCoord}); 
            neighbors[bottomNeighborIndex] = bottomNeighbor;

            if(bottomNeighbor != nullptr) 
            { 
                bottomNeighbor->neighbors[topNeighborIndex] = this; 
                chunkManager->regenerateChunk({xChunkCoord, yChunkCoord - 1, zChunkCoord}); 
            }
        }
    }
 
    // Iterate through this chunk's block data
    for (int x = 0; x < CHUNK_SIZE; x++)
    {
        for (int y = 0; y < CHUNK_SIZE; y++)
        {
            for (int z = 0; z < CHUNK_SIZE; z++)
            { 
                // If a voxel is NOT empty
                if (blockData[toIndex(x, y, z)] != 0)
                {
                    // If forward is empty
                    bool frontIsEmpty = true;
                    if (isValidIndex(x, y, z - 1, CHUNK_SIZE))
                    {
                        frontIsEmpty = (blockData[toIndex(x, y, z - 1)] == 0);
                    }
                    else if (neighbors[frontNeighborIndex] != nullptr)
                    {
                        frontIsEmpty = (neighbors[frontNeighborIndex]->isBlockEmpty(x, y, CHUNK_SIZE - 1));
                    }
                    if (frontIsEmpty)
                    {
                        generateBlockFace(x, y, z, blockData[toIndex(x, y, z)], Face::FRONT, vertices, indices); 
                    }
                    // If backward is empty
                    bool backIsEmpty = true;
                    if (isValidIndex(x, y, z + 1, CHUNK_SIZE))
                    {
                        backIsEmpty = (blockData[toIndex(x, y, z + 1)] == 0);
                    }
                    else if (neighbors[backNeighborIndex] != nullptr)
                    {
                        backIsEmpty = (neighbors[backNeighborIndex]->isBlockEmpty(x, y, 0));
                    }
                    if (backIsEmpty)
                    {
                        generateBlockFace(x, y, z, blockData[toIndex(x, y, z)], Face::BACK, vertices, indices);
                    }
                    // If leftward is empty
                    bool leftIsEmpty = true;
                    if (isValidIndex(x - 1, y, z, CHUNK_SIZE))
                    {
                        leftIsEmpty = (blockData[toIndex(x - 1, y, z)] == 0);
                    }
                    else if (neighbors[leftNeighborIndex] != nullptr)
                    {
                        leftIsEmpty = (neighbors[leftNeighborIndex]->isBlockEmpty(CHUNK_SIZE - 1, y, z));
                    }
                    if (leftIsEmpty)
                    {
                        generateBlockFace(x, y, z, blockData[toIndex(x, y, z)], Face::LEFT, vertices, indices);
                    }
                    // If rightward is empty
                    bool rightIsEmpty = true;
                    if (isValidIndex(x + 1, y, z, CHUNK_SIZE))
                    {
                        rightIsEmpty = (blockData[toIndex(x + 1, y, z)] == 0);
                    }
                    else if (neighbors[rightNeighborIndex] != nullptr)
                    {
                        rightIsEmpty = (neighbors[rightNeighborIndex]->isBlockEmpty(0, y, z));
                    }
                    if (rightIsEmpty)
                    {
                        generateBlockFace(x, y, z, blockData[toIndex(x, y, z)], Face::RIGHT, vertices, indices);
                    }
                    // If upward is empty
                    bool upIsEmpty = true;
                    if (isValidIndex(x, y + 1, z, CHUNK_SIZE))
                    {
                        upIsEmpty = (blockData[toIndex(x, y + 1, z)] == 0);
                    }
                    else if (neighbors[topNeighborIndex] != nullptr)
                    { 
                        upIsEmpty = (neighbors[topNeighborIndex]->isBlockEmpty(x, 0, z));   
                    }
                    if (upIsEmpty)
                    {
                        generateBlockFace(x, y, z, blockData[toIndex(x, y, z)], Face::TOP, vertices, indices);
                    }
                    // If downward is empty
                    bool downIsEmpty = true;
                    if (isValidIndex(x, y - 1, z, CHUNK_SIZE))
                    {
                        downIsEmpty = (blockData[toIndex(x, y - 1, z)] == 0);
                    }
                    else if (neighbors[bottomNeighborIndex] != nullptr)
                    {
                        downIsEmpty = (neighbors[bottomNeighborIndex]->isBlockEmpty(x, CHUNK_SIZE - 1, z)); 
                    }
                    if (downIsEmpty)
                    {
                        generateBlockFace(x, y, z, blockData[toIndex(x, y, z)], Face::BOTTOM, vertices, indices);
                    }
                }
            }
        }
    }

    isMeshBuilt = true;
}

// Generate proper vertices and indices to draw a block to screen at a given point
// The coordinates given as input correspond to the front, bottom, left vertex
// TODO: get rid of the vertices and indices parameters
void Chunk::generateBlockFace(int x, int y, int z, uint16_t ID, Face face, std::vector<float>& vertices, std::vector<unsigned int>& indices)
{
    // Vertex coordinates
    // The VBO requires floats, not ints
    float xVertex = (float)x;
    float yVertex = (float)y;
    float zVertex = (float)z;
    // UV coordinates
    // Note that getFaceTexture returns a glm::vec2, hence the .x and .y
    // Note also that 0.0625 (1/16) is the length of one unit on the texture atlas
    float uMin = TextureManager::getFaceTexture(ID, face).x;
    float vMin = TextureManager::getFaceTexture(ID, face).y;
    float uMax = (TextureManager::getFaceTexture(ID, face).x) + 0.0625f;
    float vMax = (TextureManager::getFaceTexture(ID, face).y) + 0.0625f;

    // Based on the number of floats in each vertex
    unsigned int vertexOffset = vertices.size() / 5;

    switch (face)
    {
        case Face::FRONT:
        {
            // Vertices
            std::vector<float> frontFaceVertices = {
                xVertex,           yVertex,           zVertex,  uMax,  vMax,
                xVertex,           (yVertex + 1.0f),  zVertex,  uMax,  vMin,
                (xVertex + 1.0f),  (yVertex + 1.0f),  zVertex,  uMin,  vMin,
                (xVertex + 1.0f),  yVertex,           zVertex,  uMin,  vMax}; 
            // Indices
            std::vector<GLuint> frontFaceIndices = {
                vertexOffset, (vertexOffset + 1), (vertexOffset + 2), 
                (vertexOffset + 2), (vertexOffset + 3), vertexOffset};
            
            vertices.insert(vertices.end(), frontFaceVertices.begin(), frontFaceVertices.end());
            indices.insert(indices.end(), frontFaceIndices.begin(), frontFaceIndices.end()); 
            
            break;
        }
        case Face::BACK:
        {
            // Vertices
            std::vector<float> backFaceVertices = {
                (xVertex + 1.0f),  (yVertex + 1.0f),  (zVertex + 1.0f), uMax, vMin,
                xVertex,           (yVertex + 1.0f),  (zVertex + 1.0f), uMin, vMin,
                xVertex,           yVertex,           (zVertex + 1.0f), uMin, vMax,
                (xVertex + 1.0f),  yVertex,           (zVertex + 1.0f), uMax, vMax}; 
            // Indices
            std::vector<GLuint> backFaceIndices = {
                vertexOffset, (vertexOffset + 1), (vertexOffset + 2), 
                (vertexOffset + 2), (vertexOffset + 3), vertexOffset};

            vertices.insert(vertices.end(), backFaceVertices.begin(), backFaceVertices.end());
            indices.insert(indices.end(), backFaceIndices.begin(), backFaceIndices.end());
            
            break;
        }
        case Face::LEFT:
        {
            // Vertices
            std::vector<float> leftFaceVertices = {
                xVertex,  yVertex,           zVertex,           uMin,  vMax,
                xVertex,  yVertex,           (zVertex + 1.0f),  uMax,  vMax,
                xVertex,  (yVertex + 1.0f),  (zVertex + 1.0f),  uMax,  vMin,
                xVertex,  (yVertex + 1.0f),  zVertex,           uMin,  vMin}; 
            // Indices
            std::vector<GLuint> leftFaceIndices = {
                vertexOffset, (vertexOffset + 1), (vertexOffset + 2), 
                (vertexOffset + 2), (vertexOffset + 3), vertexOffset};

            vertices.insert(vertices.end(), leftFaceVertices.begin(), leftFaceVertices.end());
            indices.insert(indices.end(), leftFaceIndices.begin(), leftFaceIndices.end());

            break;
        }
        case Face::RIGHT:
        {
            // Vertices
            std::vector<float> rightFaceVertices = {
                (xVertex + 1.0f),  yVertex,           zVertex,           uMax, vMax,
                (xVertex + 1.0f),  (yVertex + 1.0f),  zVertex,           uMax, vMin,
                (xVertex + 1.0f),  (yVertex + 1.0f),  (zVertex + 1.0f),  uMin, vMin,
                (xVertex + 1.0f),  yVertex,           (zVertex + 1.0f),  uMin, vMax}; 
            // Indices
            std::vector<GLuint> rightFaceIndices = {
                vertexOffset, (vertexOffset + 1), (vertexOffset + 2), 
                (vertexOffset + 2), (vertexOffset + 3), vertexOffset};

            vertices.insert(vertices.end(), rightFaceVertices.begin(), rightFaceVertices.end());
            indices.insert(indices.end(), rightFaceIndices.begin(), rightFaceIndices.end());

            break;
        }
        case Face::TOP:
        {
            // Vertices
            std::vector<float> topFaceVertices = {
                xVertex,           (yVertex + 1.0f),  zVertex,           uMax,  vMin,
                xVertex,           (yVertex + 1.0f),  (zVertex + 1.0f),  uMax,  vMax,
                (xVertex + 1.0f),  (yVertex + 1.0f),  (zVertex + 1.0f),  uMin,  vMax,
                (xVertex + 1.0f),  (yVertex + 1.0f),  zVertex,           uMin,  vMin}; 
            // Indices
            std::vector<GLuint> topFaceIndices = {
                vertexOffset, (vertexOffset + 1), (vertexOffset + 2), 
                (vertexOffset + 2), (vertexOffset + 3), vertexOffset};

            vertices.insert(vertices.end(), topFaceVertices.begin(), topFaceVertices.end());
            indices.insert(indices.end(), topFaceIndices.begin(), topFaceIndices.end());

            break;
        }
        case Face::BOTTOM:
        {
            // Vertices
            std::vector<float> bottomFaceVertices = {
                (xVertex + 1.0f),  yVertex,  (zVertex + 1.0f),  uMin,  vMin,
                xVertex,           yVertex,  (zVertex + 1.0f),  uMax,  vMin,
                xVertex,           yVertex,  zVertex,           uMax,  vMax,
                (xVertex + 1.0f),  yVertex,  zVertex,           uMin,  vMax}; 
            // Indices
            std::vector<GLuint> bottomFaceIndices = {
                vertexOffset, (vertexOffset + 1), (vertexOffset + 2), 
                (vertexOffset + 2), (vertexOffset + 3), vertexOffset};

            vertices.insert(vertices.end(), bottomFaceVertices.begin(), bottomFaceVertices.end());
            indices.insert(indices.end(), bottomFaceIndices.begin(), bottomFaceIndices.end());

            break;
        }
        default:
        {
            return;
        }
    }
}

// Returns a reference to this chunk's list of vertices
std::vector<float>& Chunk::getVertices()
{
    return vertices;
}

// Returns a reference to this chunk's list of indices
std::vector<GLuint>& Chunk::getIndices()
{
    return indices;
}

// Returns whether a specified block in blockData is empty or not
bool Chunk::isBlockEmpty(int x, int y, int z)
{
    return (blockData[toIndex(x, y, z)] == 0);
}

// Returns whether an index inside of the blockData is actually valid
bool Chunk::isValidIndex(int x, int y, int z, int chunkSize)
{
     return x >= 0 && x < chunkSize && 
            y >= 0 && y < chunkSize && 
            z >= 0 && z < chunkSize;
}

// Returns the proper index for a 3D grid stored in a 1D array
inline constexpr int Chunk::toIndex(int x, int y, int z) {
    return x * CHUNK_SIZE * CHUNK_SIZE + y * CHUNK_SIZE + z;
}

