#pragma once
#include "chunk.h"
#include "noise.h"
#include <deque>
#include <vector>
#include <unordered_map>


// This is a lightweight, unique identifier for a specific chunk
struct chunkCoords // TODO: Just make this a tuple
{
    int x, y, z;

    // Comparison operation so hash collisions don't break everything 
    bool operator == (const chunkCoords& other) const
    {
        return x == other.x && y == other.y && z == other.z;
    }
};

// Custom hash function for chunkCoords, required for unordered map to work
namespace std
{
    template<> struct hash<chunkCoords>
    {
        size_t operator()(const chunkCoords& coords) const
        {
            return hash<int>()(coords.x) ^ (hash<int>()(coords.y) << 4) ^ 
                (hash<int>()(coords.z) << 8);
        }
    };
}

/* This is all of the data required in order to render a chunk on screen
 * Note the reference--we NEVER copy an entire chunk object just to access its data
 * The ONLY time we copy an entire chunk object is intitially during 
 * generation so the reference has something to point to
 */
struct chunkData
{
    Chunk& chunk;
    GLuint VAO, VBO, EBO;
};


/* The chunk manager determines what chunks should currently be generated
 * and generates/stores the necessary data of those chunks
 * It is also through the chunk manager that a chunk's mesh actually gets drawn on screen
 */
class ChunkManager
{
private:
    std::array<uint16_t, 32 * 32 * 32> getBlockData(chunkCoords chunkCoords, Noise& noise);
    
    // Variables
    static constexpr int CHUNK_SIZE = 32; 
    std::deque<Chunk> chunkStorage; // This is a deque, not vector, so no reallocation
    std::unordered_map<chunkCoords, chunkData> chunkMap;

public:
    // Variables
    std::vector<chunkCoords> currentChunks;
    
    // Methods
    ChunkManager();
    void renderWorld(unsigned int shaderProgram); 
    void generateChunk(chunkCoords chunkCoords);
    void regenerateChunk(chunkCoords chunkCoords);
    void addCurrentChunk(chunkCoords chunkCoords, Noise& noise);

    Chunk* getChunk(chunkCoords chunkCoords);
};

