#pragma once

#include <memory>
#include <functional>
#include <world/GraphicalDataBuffers/BlocksGraphicalDataBuffer.hpp>
#include <world/chunk/ChunkInstance.hpp>
#include <cmath>
#include <utility>
#include <glad/glad.h>
#include <glm/fwd.hpp>
#include <world/block/Block.hpp>
#include <array>
#include <world/chunk/rendering/ChunkGraphicalData.hpp>
#include <mutex>
#include <robin_hood.h>

struct RayCastResult;
class RayCaster;

struct PairHash 
{
    size_t operator()(const std::pair<int, int>& p) const noexcept 
    {
        return robin_hood::hash_int(p.first) ^ (robin_hood::hash_int(p.second) << 1);
    }
};

inline int WorldToChunkCoord(float coord) {
    return static_cast<int>(std::floor(coord / 16.0f));
}

inline std::pair<int, int> WorldToChunkCoords(float worldX, float worldZ) {
    return {
        static_cast<int>(std::floor(worldX / 16.0f)),
        static_cast<int>(std::floor(worldZ / 16.0f))
    };
}

class World 
{
private:
    robin_hood::unordered_flat_map<std::pair<int, int>, std::unique_ptr<ChunkInstance>, PairHash> m_loadedChunks;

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
