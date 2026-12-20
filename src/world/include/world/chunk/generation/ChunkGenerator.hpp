#pragma once

#include <world/chunk/ChunkInstance.hpp>
#include <world/chunk/math/PerlinNoise.hpp>
#include <memory>
#include <unordered_map>
#include <world/block/BlocksManager.hpp>

using PerlinNoise = siv::BasicPerlinNoise<double>;

class ChunkGenerator
{
    private:
    static PerlinNoise m_noise;
    static std::unordered_map<std::string, const BlockInfo*> m_blockCache;

    public:
    static void SetSeed(unsigned int seed = 0) { m_noise = PerlinNoise(seed); }
    static void InitializeBlocks();
    static void GenerateChunk(ChunkInstance& chunk);

    private:
    static void GenerateBedrockLayer(ChunkInstance& chunk);
    static void GenerateTerrain(ChunkInstance& chunk, int worldX, int worldZ);
    static void GenerateVegetation(ChunkInstance& chunk, int worldX, int worldZ);
    static void GenerateOres(ChunkInstance& chunk, int worldX, int worldZ);
    static void GenerateTree(ChunkInstance& chunk, int x, int baseY, int z, std::mt19937& rng);

    static const BlockInfo* GetBlockInfo(const std::string& name);
    static Block GetBlock(const std::string& name);
    static bool IsNaturalBlock(const std::string& name);
};
