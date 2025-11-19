#pragma once

#include <unordered_map>
#include <vector>
#include <memory>
#include <functional>
#include <iostream>

#include "chunk/ChunkInstance.h"
#include "chunk/generation/ChunkGenerator.h"
#include <renderer/MeshBuffers/MeshMapBuffer.h>


inline int WorldToChunkCoord(float coord)
{
    return static_cast<int>(std::floor(coord / 16.0f));
}

inline std::pair<int, int> WorldToChunkCoords(float worldX, float worldZ)
{
    return
    {
        static_cast<int>(std::floor(worldX / 16.0f)),
        static_cast<int>(std::floor(worldZ / 16.0f))
    };
}


class World
{
private:
    std::unordered_map<std::pair<int, int>, std::shared_ptr<ChunkInstance>, ChunkPositionHash> m_loadedChunks;
    int m_loadingDistance = 6;
    MeshMapBuffer m_meshBuffer;

public:
    World();
    World(int seed);
    ~World();
    void SetLoadingDistance(int distance) { m_loadingDistance = distance; }
    void SetSeed(int seed) { ChunkGenerator::SetSeed(seed); }
    void UpdateChunks(float playerX, float playerZ);
    std::unordered_map<std::pair<int, int>, Mesh, ChunkPositionHash>& GetWorldMesh();
};