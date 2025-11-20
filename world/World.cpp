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
    using namespace std::chrono;
    auto totalStart = high_resolution_clock::now();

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

    auto removeStart = high_resolution_clock::now();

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
    auto removeEnd = high_resolution_clock::now();

    auto addStart = high_resolution_clock::now();
    auto countNewChunks = 0;

    for (auto x = minX; x <= maxX; ++x)
    {
        for (auto z = minZ; z <= maxZ; ++z)
        {
            auto checkedChunkCoords = std::pair<int, int>{ x, z };
            if (m_loadedChunks.find(checkedChunkCoords) == m_loadedChunks.end())
            {
                auto newChunk = std::make_shared<ChunkInstance>(x, z);
                ChunkGenerator::GenerateChunk(*newChunk);
                m_loadedChunks[checkedChunkCoords] = newChunk;
                countNewChunks++;
            }
        }
    }
    auto addEnd = high_resolution_clock::now();

    auto meshStart = high_resolution_clock::now();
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

        checkedChunk->GenerateMeshDataIfNeeded(left, right, front, back);
        const auto& rawMeshData = checkedChunk->GetRawMeshData();
        checkedChunk->meshIDinBuffer = m_meshBuffer.Write(VertexDataPair(rawMeshData.first, rawMeshData.second));
    }
    auto meshEnd = high_resolution_clock::now();
    auto totalEnd = high_resolution_clock::now();

    auto removeTime = duration_cast<microseconds>(removeEnd - removeStart).count();
    auto addTime = duration_cast<microseconds>(addEnd - addStart).count();
    auto meshTime = duration_cast<microseconds>(meshEnd - meshStart).count();
    auto totalTime = duration_cast<microseconds>(totalEnd - totalStart).count();

    std::cout << "Player at chunk: (" << playerChunkCoords.first << ", " << playerChunkCoords.second << ")\n";
    std::cout << "Loaded chunks: " << m_loadedChunks.size() << "\n";
    std::cout << "Removed chunks: " << chunksToRemove.size() << "\n";
    std::cout << "Added chunks: " << countNewChunks << "\n";
    std::cout << "Timing - Remove: " << removeTime << "µs, Add: " << addTime << "µs, Mesh: " << meshTime << "ms, Total: " << totalTime << "µs\n";
}

std::vector <BufferItem>& World::GetWorldMesh()
{
    return m_meshBuffer.Read();
}