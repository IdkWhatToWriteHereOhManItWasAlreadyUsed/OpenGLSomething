#include "World.h"

World::World()
{
}

World::World(int seed)
{
   // m_seed = seed;
    ChunkGenerator::SetSeed(seed);
}

World::~World()
{
}

void World::UpdateChunks(float playerX, float playerZ)
{
    auto playerChunkCoords = WorldToChunkCoords(playerX, playerZ);
    int minX = playerChunkCoords.first - m_loadingDistance;
    int maxX = playerChunkCoords.first + m_loadingDistance;
    int minZ = playerChunkCoords.second - m_loadingDistance;
    int maxZ = playerChunkCoords.second + m_loadingDistance;

    std::vector<std::pair<int, int>> chunksToRemove;
    for (const auto& [key, chunk] : m_loadedChunks) 
    {
        int chunkX = key.first;
        int chunkZ = key.second;

        if (chunkX < minX || chunkX > maxX || chunkZ < minZ || chunkZ > maxZ) 
            chunksToRemove.emplace_back(chunkX, chunkZ);       
    }

    if (!chunksToRemove.size() && m_loadedChunks.size())
        return;

    m_worldMesh.clear();

    for (const auto& chunkPos : chunksToRemove) 
        m_loadedChunks.erase(chunkPos);
    

    int countNewChunks = 0;

    for (int x = minX; x < maxX; ++x)
        for (int z = minZ; z < maxZ; ++z)
        {
            auto checkedChunkCoords = std::pair<int, int>{x , z};
            if (m_loadedChunks.find(checkedChunkCoords) == m_loadedChunks.end())
            {
                auto newChunk = std::make_shared<ChunkInstance>(x, z);
                ChunkGenerator::GenerateChunk(*newChunk);
              //  m_worldMesh.emplace_back(newChunk->GetMesh());
                m_loadedChunks[{x , z}] = newChunk;             
                countNewChunks++;
            }
        }

    std::cout << "Player at chunk: (" << playerChunkCoords.first << ", " << playerChunkCoords.second << ")\n";
    std::cout << "Loaded chunks: " << m_loadedChunks.size() << "\n";
    std::cout << "Removed chunks: " << chunksToRemove.size() << "\n";
    std::cout << "Added chunks: " << countNewChunks << "\n";
    std::cout << "Square size: " << (2 * m_loadingDistance + 1) << "x" << (2 * m_loadingDistance + 1) << "\n";
}

std::vector<std::shared_ptr<Mesh>> World::GetWorldMesh()
{
    if (!m_worldMesh.size())
        for (auto &key: m_loadedChunks)   
            m_worldMesh.emplace_back(key.second->GetMesh());
    return m_worldMesh;
}



