#pragma once

#include <world/chunk/ChunkInstance.h>
#include <world/chunk/math/PerlinNoise.h>

class ChunkGenerator
{
private:
    static PerlinNoise m_noise;
    static const BlockInfo* m_dirtBlock;
    static const BlockInfo* m_dernBlock;
    static const BlockInfo* m_stoneBlock;
    static const BlockInfo* m_airBlock;
    static const BlockInfo* m_grassBlock;
public:
    static void SetSeed(unsigned int seed = 0) { m_noise = PerlinNoise(seed); }
    static void InitializeBlocks();
    static void GenerateChunk(ChunkInstance& chunk);
};