#include <chrono>
#include "World.h"

World::World()
{
}

World::World(int seed)
{
    ChunkGenerator::SetSeed(seed);
}

World::~World()
{
}


void World::UpdateChunks(float playerX, float playerZ)
{
    static float prevPlayerX = playerX;
    static float prevPlayerZ = playerZ;

    if (playerX == prevPlayerX && playerZ == prevPlayerZ)
        return;

    prevPlayerX = playerX;
    prevPlayerZ = playerZ;

    auto playerChunkCoords = WorldToChunkCoords(playerX, playerZ);

    auto minX = playerChunkCoords.first - m_loadingDistance;
    auto maxX = playerChunkCoords.first + m_loadingDistance;
    auto minZ = playerChunkCoords.second - m_loadingDistance;
    auto maxZ = playerChunkCoords.second + m_loadingDistance;

    std::vector<std::pair<int, int>> chunksToRemove;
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

    std::unordered_set<GLuint> chunkMeshesToDelete;

    for (const auto& chunkPos : chunksToRemove)
    {
        m_solidBlocksGraphicalData.DeleteAt(m_loadedChunks.at(chunkPos)->GetMeshID());
        m_loadedChunks.erase(chunkPos);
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
                        chunkMeshesToDelete.insert(left->GetMeshID());
                        left->InvalidateMeshData();
                    }                    
                    if (right)
                    {
                        chunkMeshesToDelete.insert(right->GetMeshID());
                        right->InvalidateMeshData();
                    }
                    if (back)
                    {
                        chunkMeshesToDelete.insert(back->GetMeshID());
                        back->InvalidateMeshData();
                    }
                    if (front)
                    {
                        chunkMeshesToDelete.insert(front->GetMeshID());
                        front->InvalidateMeshData();
                    }
                }
            }
        }
    }

    for (const auto& [key, chunk] : m_loadedChunks)
    {
        if (chunk->IsMeshValid())
            continue;

        ChunkInstance* left = nullptr;
        ChunkInstance* right = nullptr;
        ChunkInstance* front = nullptr;
        ChunkInstance* back = nullptr;

        auto x = key.first;
        auto z = key.second;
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

        auto chunkGraphicalData = checkedChunk->GetGraphicalData();
        auto chunkSolidBlocksMeshID = m_solidBlocksGraphicalData.Write(chunkGraphicalData.solidBlocksMeshData, chunkGraphicalData.AABB);
        auto chunkTransparentBlocksMeshID = m_transparentBlocksGraphicalData.Write(chunkGraphicalData.transparentBlocksMeshData, chunkGraphicalData.AABB);
        checkedChunk->SetSolidBlocksMeshID(chunkSolidBlocksMeshID);
        checkedChunk->SetTransparentBlocksMeshID(chunkSolidBlocksMeshID);
    }

    for (const auto meshID : chunkMeshesToDelete)
    {
        m_solidBlocksGraphicalData.DeleteAt(meshID);
    }
}

BlocksGraphicalDataBuffer& World::GetSolidBlocksGraphicalData()
{
    return m_solidBlocksGraphicalData;
}

BlocksGraphicalDataBuffer& World::GetTransparentBlocksGraphicalData()
{
    return m_transparentBlocksGraphicalData;
}
