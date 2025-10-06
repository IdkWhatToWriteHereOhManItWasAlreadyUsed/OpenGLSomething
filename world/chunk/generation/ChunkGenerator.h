#pragma once

#include <vector>
#include <world/chunk/math/PerlinNoise.h>
#include <world/chunk/ChunkInstance.h>

class ChunkGenerator
{
private:
    PerlinNoise m_noise;

public:
    ChunkGenerator(unsigned int seed = 0);

    void GenerateChunk(ChunkInstance& chunk) const;
};