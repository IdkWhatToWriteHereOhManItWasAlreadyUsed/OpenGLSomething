#pragma once

#include <world/chunk/ChunkInstance.h>
#include <world/chunk/math/PerlinNoise.h>

class ChunkGenerator
{
private:
    static PerlinNoise m_noise;
public:
    static void SetSeed(unsigned int seed = 0) { m_noise = PerlinNoise(seed); }
    static void InitializeBlocks();
    static void GenerateChunk(ChunkInstance& chunk);
};