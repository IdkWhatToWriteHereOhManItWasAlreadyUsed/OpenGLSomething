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

        float distance = std::sqrt(
            std::pow(chunkX - playerChunkCoords.first, 2) +
            std::pow(chunkZ - playerChunkCoords.second, 2)
        );

        if (distance > m_loadingDistance)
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
                    countNewChunks++;
                }
            }
        }
    }
    auto addEnd = high_resolution_clock::now();

    auto meshStart = high_resolution_clock::now();

    double generateMeshTime = 0.0;
    double getRawMeshDataTime = 0.0;
    double writeMeshTime = 0.0;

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

        auto start1 = std::chrono::high_resolution_clock::now();
        checkedChunk->GenerateMeshDataIfNeeded(left, right, front, back);
        auto end1 = std::chrono::high_resolution_clock::now();
        generateMeshTime += std::chrono::duration<double, std::milli>(end1 - start1).count();

        auto start2 = std::chrono::high_resolution_clock::now();
        const auto& rawMeshData = checkedChunk->GetRawMeshData();
        auto end2 = std::chrono::high_resolution_clock::now();
        getRawMeshDataTime += std::chrono::duration<double, std::milli>(end2 - start2).count();

        auto start3 = std::chrono::high_resolution_clock::now();
        checkedChunk->meshIDinBuffer = m_meshBuffer.Write(VertexDataPair(rawMeshData.first, rawMeshData.second));
        auto end3 = std::chrono::high_resolution_clock::now();
        writeMeshTime += std::chrono::duration<double, std::milli>(end3 - start3).count();
    }

    auto meshEnd = high_resolution_clock::now();
    auto totalEnd = high_resolution_clock::now();

   /* std::cout << "GenerateMeshDataIfNeeded: " << generateMeshTime << " ms" << std::endl;
    std::cout << "GetRawMeshData: " << getRawMeshDataTime << " ms" << std::endl;
    std::cout << "Write: " << writeMeshTime << " ms" << std::endl;
    std::cout << "Total: " << (generateMeshTime + getRawMeshDataTime + writeMeshTime) << " ms" << std::endl;

    */
    auto removeTime = duration_cast<milliseconds>(removeEnd - removeStart).count();
    auto addTime = duration_cast<milliseconds>(addEnd - addStart).count();
    auto meshTime = duration_cast<milliseconds>(meshEnd - meshStart).count();
    auto totalTime = duration_cast<milliseconds>(totalEnd - totalStart).count();
    /*
    std::cout << "Player at chunk: (" << playerChunkCoords.first << ", " << playerChunkCoords.second << ")\n";
    std::cout << "Loaded chunks: " << m_loadedChunks.size() << "\n";
    std::cout << "Removed chunks: " << chunksToRemove.size() << "\n";
    std::cout << "Added chunks: " << countNewChunks << "\n";
    std::cout << "Timing - Remove: " << removeTime << "ms, Add: " << addTime << "ms, Mesh: " << meshTime << "ms, Total: " << totalTime << "ms\n";*/
}

std::vector <BufferItem>& World::GetWorldMesh()
{
    return m_meshBuffer.Read();
}