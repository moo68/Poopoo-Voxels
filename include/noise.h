#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <array>


class Noise
{
private:
    // Variables
    std::array<glm::vec2, 32> gradientVectors;
    std::array<int, 512> permutationTable;

    // Methods
    void generateGradients();
    void generatePermutationTable(int seed);
    float dotGridGradient(float xSample, float zSample, int xCorner, int yCorner); 
    float fade(float t);
    float lerp(float a, float b, float t);

public:
    // Methods
    Noise(int seed);
    float samplePerlin(float x, float z);
    float samplePerlinOctaves(float x, float z, int octaves, float amplitude, 
                              float frequency, float persistence, float lacunarity);
};

