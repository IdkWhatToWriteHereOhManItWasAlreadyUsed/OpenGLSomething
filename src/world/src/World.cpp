#include <world/World.hpp>
#include <cstdint>
#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <mutex>
#include <unordered_set>
#include <utility>
#include <vector>
#include <glad/glad.h>
#include <glm/fwd.hpp>
#include <world/GraphicalDataBuffers/BlocksGraphicalDataBuffer.hpp>
#include <world/chunk/rendering/ChunkGraphicalData.hpp>
#include <world/block/Block.hpp>
#include <world/chunk/ChunkInstance.hpp>
#include <world/chunk/generation/ChunkGenerator.hpp>
#include <world/chunk/model/Chunk.hpp>
#include <world/chunk/rendering/RayCaster.hpp>

#define ADFSDF 0


World::World()
{
}

World::World(int seed)
{
    ChunkGenerator::SetSeed(seed);
}

void World::SetSeed(int seed)
{
    ChunkGenerator::SetSeed(seed);
}

World::~World()
{
}

void World::Update(float playerX, float playerZ)
{
    UpdateChunks(playerX, playerZ);
}

void World::UpdateChunks(float playerX, float playerZ)
{
    static float prevPlayerX = playerX;
    static float prevPlayerZ = playerZ;

    auto playerChunkCoords = WorldToChunkCoords(playerX, playerZ);

    auto minX = playerChunkCoords.first - m_loadingDistance;
    auto maxX = playerChunkCoords.first + m_loadingDistance;
    auto minZ = playerChunkCoords.second - m_loadingDistance;
    auto maxZ = playerChunkCoords.second + m_loadingDistance;

    std::vector<std::pair<int, int>> chunksToRemove;
    std::vector<std::pair<int, int>> chunksToUpdate;
    std::vector<std::pair<int, int>> chunksToProcess;
    std::array<std::unordered_set<std::uint32_t>, static_cast<int>(GeometryType::Count)> meshesToDelete;

    if (playerX != prevPlayerX || playerZ != prevPlayerZ)
    {   
        for (const auto& [key, chunk] : m_loadedChunks)
        {
            auto chunkX = key.first;
            auto chunkZ = key.second;

            float distance = std::sqrt(
                std::pow(chunkX - playerChunkCoords.first, 2) +
                std::pow(chunkZ - playerChunkCoords.second, 2)
            );

            if (distance > m_loadingDistance)
                chunksToRemove.emplace_back(chunkX, chunkZ);
        }
    }

    for (const auto& chunk : chunksToRemove)
    {
        for (auto i = 0; i < static_cast<int>(GeometryType::Count); i++)
            m_blocksGraphicalData[i].DeleteAt(m_loadedChunks.at(chunk)->GetMeshID(i));
        m_loadedChunks.erase(chunk);
    }

    for (auto x = minX; x <= maxX; ++x)
    {
        for (auto z = minZ; z <= maxZ; ++z)
        {
            float distance = std::sqrt(
                std::pow(x - playerChunkCoords.first, 2) +
                std::pow(z - playerChunkCoords.second, 2)
            );

            if (distance <= m_loadingDistance)
            {
                chunksToProcess.emplace_back(x, z);
            }
        }
    }

    std::sort(chunksToProcess.begin(), chunksToProcess.end(),
        [&playerChunkCoords](const auto& a, const auto& b) {
            float distA = std::sqrt(
                std::pow(a.first - playerChunkCoords.first, 2) +
                std::pow(a.second - playerChunkCoords.second, 2)
            );
            float distB = std::sqrt(
                std::pow(b.first - playerChunkCoords.first, 2) +
                std::pow(b.second - playerChunkCoords.second, 2)
            );
            return distA < distB;
        });

    if (playerX != prevPlayerX || playerZ != prevPlayerZ)
    {
        for (const auto& coords : chunksToProcess)
        {
            auto x = coords.first;
            auto z = coords.second;

            auto checkedChunkCoords = std::pair<int, int>{ x, z };
            if (m_loadedChunks.find(checkedChunkCoords) == m_loadedChunks.end())
            {
                auto newChunk = std::make_unique<ChunkInstance>(x, z);
                ChunkGenerator::GenerateChunk(*newChunk);
                newChunk->InvalidateMeshData();
                m_loadedChunks[checkedChunkCoords] = std::move(newChunk);

                ChunkInstance* left = nullptr;
                ChunkInstance* right = nullptr;
                ChunkInstance* front = nullptr;
                ChunkInstance* back = nullptr;

                auto leftCoords = std::pair<int, int>{ x - 1, z };
                auto rightCoords = std::pair<int, int>{ x + 1, z };
                auto frontCoords = std::pair<int, int>{ x, z + 1 };
                auto backCoords = std::pair<int, int>{ x, z - 1 };

                if (m_loadedChunks.find(leftCoords) != m_loadedChunks.end())
                    left = m_loadedChunks[leftCoords].get();
                if (m_loadedChunks.find(rightCoords) != m_loadedChunks.end())
                    right = m_loadedChunks[rightCoords].get();
                if (m_loadedChunks.find(frontCoords) != m_loadedChunks.end())
                    front = m_loadedChunks[frontCoords].get();
                if (m_loadedChunks.find(backCoords) != m_loadedChunks.end())
                    back = m_loadedChunks[backCoords].get();

                if (left)
                {
                    left->InvalidateMeshData();
                }
                if (right)
                {
                    right->InvalidateMeshData();
                }
                if (back)
                {
                    back->InvalidateMeshData();
                }
                if (front)
                {
                    front->InvalidateMeshData();
                }
            }
        }
    }

    for (const auto& [coords, chunk] : m_loadedChunks)
    {
        if (!chunk->IsMeshValid())
        {
            chunksToUpdate.emplace_back(coords);
            for (auto i = 0; i < static_cast<int>(GeometryType::Count); i++)
                meshesToDelete[i].insert(chunk->GetMeshID(i));
        }
    }

    std::sort(chunksToUpdate.begin(), chunksToUpdate.end(),
        [&playerChunkCoords](const auto& a, const auto& b) 
        {
            float distA = std::sqrt(
                std::pow(a.first - playerChunkCoords.first, 2) +
                std::pow(a.second - playerChunkCoords.second, 2)
            );
            float distB = std::sqrt(
                std::pow(b.first - playerChunkCoords.first, 2) +
                std::pow(b.second - playerChunkCoords.second, 2)
            );
            return distA < distB;
        });

    for (const auto& key : chunksToUpdate)
    {
        auto x = key.first;
        auto z = key.second;

        ChunkInstance* left = nullptr;
        ChunkInstance* right = nullptr;
        ChunkInstance* front = nullptr;
        ChunkInstance* back = nullptr;

        auto checkedChunkCoords = std::pair<int, int>{ x, z };
        auto leftCoords = std::pair<int, int>{ x - 1, z };
        auto rightCoords = std::pair<int, int>{ x + 1, z };
        auto frontCoords = std::pair<int, int>{ x, z + 1 };
        auto backCoords = std::pair<int, int>{ x, z - 1 };

        if (m_loadedChunks.find(leftCoords) != m_loadedChunks.end())
            left = m_loadedChunks[leftCoords].get();
        if (m_loadedChunks.find(rightCoords) != m_loadedChunks.end())
            right = m_loadedChunks[rightCoords].get();
        if (m_loadedChunks.find(frontCoords) != m_loadedChunks.end())
            front = m_loadedChunks[frontCoords].get();
        if (m_loadedChunks.find(backCoords) != m_loadedChunks.end())
            back = m_loadedChunks[backCoords].get();

        auto& checkedChunk = m_loadedChunks[checkedChunkCoords];
        auto& chunkGraphicalData = checkedChunk->GetGraphicalData();
        checkedChunk->GenerateGraphicalDataIfNeeded(left, right, front, back);

        for (auto i = 0; i < static_cast<int>(GeometryType::Count); i++)
        {
            m_blocksGraphicalData[i].DeleteAt(checkedChunk->GetMeshID(i));
            checkedChunk->SetMeshID(i, m_blocksGraphicalData[i].Write(chunkGraphicalData.allBlockTypesMeshData[i].Data, chunkGraphicalData.aabb));
 
        }
      
    }
    
    for (auto i = 0; i < static_cast<int>(GeometryType::Count); i++)
        for (auto meshID : meshesToDelete[i])
            m_blocksGraphicalData[i].DeleteAt(meshID);     

    prevPlayerX = playerX;
    prevPlayerZ = playerZ;
}

const Block* World::GetBlock(int x, int y, int z) const
{
    auto chunkX = x >> 4; // деление на 16
    auto chunkZ = z >> 4;
    auto chunk = m_loadedChunks.find({ chunkX, chunkZ });

    return
        chunk == m_loadedChunks.end()
        ? nullptr
        : chunk->second->GetBlock(
            (x & 0xF),
            y,
            (z & 0xF)
        );
}


void World::SetBlock(int x, int y, int z, Block block)
{
    auto chunkX = x >> 4; // деление на 16
    auto chunkZ = z >> 4;
    auto chunk = m_loadedChunks.find({ chunkX, chunkZ });
    if (chunk == m_loadedChunks.end())
        return;
    chunk->second->SetBlock(
        (x & 0xF),
        y,
        (z & 0xF),
        block
    );

    ChunkInstance* left = nullptr;
    ChunkInstance* right = nullptr;
    ChunkInstance* front = nullptr;
    ChunkInstance* back = nullptr;

    auto leftCoords = std::pair<int, int>{ chunkX - 1, chunkZ };
    auto rightCoords = std::pair<int, int>{ chunkX + 1, chunkZ };
    auto frontCoords = std::pair<int, int>{ chunkX, chunkZ + 1 };
    auto backCoords = std::pair<int, int>{ chunkX, chunkZ - 1 };

    if (m_loadedChunks.find(leftCoords) != m_loadedChunks.end())
        left = m_loadedChunks[leftCoords].get();
    if (m_loadedChunks.find(rightCoords) != m_loadedChunks.end())
        right = m_loadedChunks[rightCoords].get();
    if (m_loadedChunks.find(frontCoords) != m_loadedChunks.end())
        front = m_loadedChunks[frontCoords].get();
    if (m_loadedChunks.find(backCoords) != m_loadedChunks.end())
        back = m_loadedChunks[backCoords].get();

    if (left)
    {
        left->InvalidateMeshData();
    }
    if (right)
    {
        right->InvalidateMeshData();
    }
    if (back)
    {
        back->InvalidateMeshData();
    }
    if (front)
    {
        front->InvalidateMeshData();
    }
}

RayCastResult World::GetBlockPlayerLooksAt(glm::vec3 rayStart, glm::vec3 rayDir, float distance) const
{
    return RayCaster::castRay(rayStart, rayDir, this, distance);
}

std::array<BlocksGraphicalDataBuffer, static_cast<std::size_t>(GeometryType::Count)>& World::GetBlocksGraphicalData()
{
    return m_blocksGraphicalData;
}

