#pragma once

#include <unordered_map>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <atomic>
#include <glm/glm.hpp>
#include <memory>
#include <functional>
#include <iostream>

#include "chunk/ChunkInstance.h"
#include "chunk/generation/ChunkGenerator.h"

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

struct ChunkPositionHash 
{
    std::size_t operator()(const std::pair<int, int>& pos) const 
    {
        auto hash1 = std::hash<int>{}(pos.first);
        auto hash2 = std::hash<int>{}(pos.second);
        if (hash1 != hash2) 
            return hash1 ^ (hash2 << 1);
        
        return hash1;
    }
};


class World
{
private:
    std::unordered_map<std::pair<int, int>, std::shared_ptr<ChunkInstance>, ChunkPositionHash> m_loadedChunks;
    int m_loadingDistance = 6;
    std::vector< std::shared_ptr<Mesh>> m_worldMesh;
private:
    //int m_seed;
public:
    World();
    World(int seed);
    ~World();
    void SetLoadingDistance(int distance) { m_loadingDistance = distance; }
    void UpdateChunks(float playerX, float playerZ);

    // пока тут побудеть
    std::vector<std::shared_ptr<Mesh>> GetWorldMesh();
};