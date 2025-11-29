#include "world/chunk/rendering/RayCaster.h"
#include "World.h"
#include <algorithm>
#include "chunk/generation/ChunkGenerator.h"
#include "block/Block.h"
#include <cmath>
#include <memory>
#include <unordered_set>
#include <utility>
#include <vector>
#include <GL/glew.h>
#include <glm/fwd.hpp>
#include <renderer/GraphicalDataBuffers/BlocksGraphicalDataBuffer.h>
#include "chunk/ChunkInstance.h"
#include "chunk/model/Chunk.h"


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

    std::vector<std::pair<int, int>> chunksToProcess;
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

    std::unordered_set<GLuint> solidBlocksMeshesToDelete{};
    std::unordered_set<GLuint> transparentBlocksMeshesToDelete{};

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
                    transparentBlocksMeshesToDelete.insert(left->GetTransparentBlocksMeshID());
                    solidBlocksMeshesToDelete.insert(left->GetSolidBlocksMeshID());
                    left->InvalidateMeshData();
                }
                if (right)
                {
                    transparentBlocksMeshesToDelete.insert(right->GetTransparentBlocksMeshID());
                    solidBlocksMeshesToDelete.insert(right->GetSolidBlocksMeshID());
                    right->InvalidateMeshData();
                }
                if (back)
                {
                    transparentBlocksMeshesToDelete.insert(back->GetTransparentBlocksMeshID());
                    solidBlocksMeshesToDelete.insert(back->GetSolidBlocksMeshID());
                    back->InvalidateMeshData();
                }
                if (front)
                {
                    transparentBlocksMeshesToDelete.insert(front->GetTransparentBlocksMeshID());
                    solidBlocksMeshesToDelete.insert(front->GetSolidBlocksMeshID());
                    front->InvalidateMeshData();
                }
            }
        }
    }

    std::vector<std::pair<int, int>> chunksToUpdate;
    for (const auto& [coords, chunk] : m_loadedChunks)
    {
        if (!chunk->IsMeshValid())
        {
            chunksToUpdate.emplace_back(coords);
            solidBlocksMeshesToDelete.insert(chunk->GetSolidBlocksMeshID());
            transparentBlocksMeshesToDelete.insert(chunk->GetTransparentBlocksMeshID());
        }
    }

    std::sort(chunksToUpdate.begin(), chunksToUpdate.end(),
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
        checkedChunk->GenerateGraphicalDataIfNeeded(left, right, front, back);

        auto& chunkGraphicalData = checkedChunk->GetGraphicalData();

        auto chunkSolidBlocksMeshID = m_solidBlocksGraphicalData.Write(chunkGraphicalData.solidBlocksMeshData, chunkGraphicalData.AABB);
        auto chunkTransparentBlocksMeshID = m_transparentBlocksGraphicalData.Write(chunkGraphicalData.transparentBlocksMeshData, chunkGraphicalData.AABB);
        checkedChunk->SetSolidBlocksMeshID(chunkSolidBlocksMeshID);
        checkedChunk->SetTransparentBlocksMeshID(chunkTransparentBlocksMeshID);
    }

    for (const auto meshID : transparentBlocksMeshesToDelete)
    {
        m_transparentBlocksGraphicalData.DeleteAt(meshID);
    }

    for (const auto meshID : solidBlocksMeshesToDelete)
    {
        m_solidBlocksGraphicalData.DeleteAt(meshID);
    }

    for (const auto& chunkPos : chunksToRemove)
    {
        m_solidBlocksGraphicalData.DeleteAt(m_loadedChunks.at(chunkPos)->GetSolidBlocksMeshID());
        m_transparentBlocksGraphicalData.DeleteAt(m_loadedChunks.at(chunkPos)->GetTransparentBlocksMeshID());
        m_loadedChunks.erase(chunkPos);
    }

    prevPlayerX = playerX;
    prevPlayerZ = playerZ;
}

Block* World::GetBlock(int x, int y, int z)
{
    auto chunkX = x >> 4; // делеение на 16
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
    auto chunkX = x >> 4; // делеение на 16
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

RayCastResult World::GetBlockPlayerLooksAt(glm::vec3 rayStart, glm::vec3 rayDir, GLfloat distance)
{
    return RayCaster::castRay(rayStart, rayDir, *this, distance);
}

BlocksGraphicalDataBuffer& World::GetSolidBlocksGraphicalData()
{
    return m_solidBlocksGraphicalData;
}

BlocksGraphicalDataBuffer& World::GetTransparentBlocksGraphicalData()
{
    return m_transparentBlocksGraphicalData;
}