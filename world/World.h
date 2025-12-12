#pragma once

#include <unordered_map>
#include <memory>
#include <functional>
#include <renderer/GraphicalDataBuffers/BlocksGraphicalDataBuffer.h>
#include "chunk/ChunkInstance.h"
#include <cmath>
#include <utility>
#include <GL/glew.h>
#include <glm/fwd.hpp>
#include "block/Block.h"
#include <array>
#include "chunk/rendering/ChunkGraphicalData.h"
#include <mutex>

struct RayCastResult;
class RayCaster;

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
    std::unordered_map<std::pair<int, int>, std::unique_ptr<ChunkInstance>, ChunkPositionHash> m_loadedChunks;
    std::array<BlocksGraphicalDataBuffer, static_cast<std::size_t>(GeometryType::Count)> m_blocksGraphicalData;
    std::mutex m_worldMutex;
    int m_loadingDistance = 6;
public:
    World();
    World(int seed);
    ~World();

    void SetLoadingDistance(int distance) { m_loadingDistance = distance; }
    int GetLoadingDistance() const { return m_loadingDistance; }
    void SetSeed(int seed);
    void Update(float playerX, float playerZ);
   
    const Block* GetBlock(int x, int y, int z) const;
    void SetBlock(int x, int y, int z, Block block);
    RayCastResult GetBlockPlayerLooksAt(glm::vec3 rayStart, glm::vec3 rayDir, GLfloat distance = 16.0f) const;

    std::array<BlocksGraphicalDataBuffer, static_cast<std::size_t>(GeometryType::Count)>& GetBlocksGraphicalData();

private:
    void UpdateChunks(float playerX, float playerZ);
};