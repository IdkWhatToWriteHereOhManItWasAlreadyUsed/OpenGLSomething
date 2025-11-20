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

        if (chunkX < minX || chunkX > maxX || chunkZ < minZ || chunkZ > maxZ)
            chunksToRemove.emplace_back(chunkX, chunkZ);
    }

    for (const auto& chunkPos : chunksToRemove)
    {
        m_meshBuffer.DeleteAt(m_loadedChunks.at(chunkPos)->meshIDinBuffer);
        m_loadedChunks.erase(chunkPos);
    }

    auto countNewChunks = 0;

    for (auto x = minX; x <= maxX; ++x)
    {
        for (auto z = minZ; z <= maxZ; ++z)
        {
            auto checkedChunkCoords = std::pair<int, int>{ x , z };
            if (m_loadedChunks.find(checkedChunkCoords) == m_loadedChunks.end())
            {
                auto newChunk = std::make_shared<ChunkInstance>(x, z);
                ChunkGenerator::GenerateChunk(*newChunk);
                newChunk->GenerateMeshDataIfNeeded();
                const auto& rawMeshData = newChunk->GetRawMeshData();
                newChunk->meshIDinBuffer = m_meshBuffer.Write(VertexDataPair(rawMeshData.first, rawMeshData.second));
                m_loadedChunks[checkedChunkCoords] = newChunk;
                countNewChunks++;
            }
        }
    }

    std::cout << "Player at chunk: (" << playerChunkCoords.first << ", " << playerChunkCoords.second << ")\n";
    std::cout << "Loaded chunks: " << m_loadedChunks.size() << "\n";
    std::cout << "Removed chunks: " << chunksToRemove.size() << "\n";
    std::cout << "Added chunks: " << countNewChunks << "\n";
}

std::vector <BufferItem>& World::GetWorldMesh()
{
    return m_meshBuffer.Read();
}