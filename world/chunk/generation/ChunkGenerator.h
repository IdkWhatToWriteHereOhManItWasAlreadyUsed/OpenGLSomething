#pragma once

#include <vector>
#include <world/chunk/math/PerlinNoise.h>
#include <world/chunk/ChunkInstance.h>

class ChunkGenerator
{
private:
    static PerlinNoise m_noise;
    ChunkGenerator(unsigned int seed = 0);
public:
    
    static void SetSeed(unsigned int seed = 0) { m_noise = PerlinNoise(seed); }
    static void GenerateChunk(ChunkInstance& chunk);
};