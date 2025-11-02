   #include "World.h"

World::World()
{
}

World::World(int seed)
{
    ChunkGenerator::SetSeed(seed);
    m_chunkMeshes.reserve(50);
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

    if (!chunksToRemove.size() && m_loadedChunks.size())
        return;

    m_chunkMeshes.clear();

    for (const auto& chunkPos : chunksToRemove) 
        m_loadedChunks.erase(chunkPos);
    
    auto countNewChunks = 0;

    for (auto x = minX; x < maxX; ++x)
    {
        for (auto z = minZ; z < maxZ; ++z)
        {
            auto checkedChunkCoords = std::pair<int, int>{ x , z };
            if (m_loadedChunks.find(checkedChunkCoords) == m_loadedChunks.end())
            {
                auto newChunk = std::make_shared<ChunkInstance>(x, z);
                ChunkGenerator::GenerateChunk(*newChunk);
                m_loadedChunks[{x, z}] = newChunk;
                countNewChunks++;
            }
        }
    }

    //
    std::cout << "Player at chunk: (" << playerChunkCoords.first << ", " << playerChunkCoords.second << ")\n";
    std::cout << "Loaded chunks: " << m_loadedChunks.size() << "\n";
    std::cout << "Removed chunks: " << chunksToRemove.size() << "\n";
    std::cout << "Added chunks: " << countNewChunks << "\n";
}

std::vector<Mesh>& World::GetWorldMesh()
{
    /*
    Block block = { BlockType::Cube, 2, true };
    if (!m_chunkMeshes.size())
    {//
       // m_chunkMeshes.emplace_back(BlockMeshGenerator::GetBlockMesh(block, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr));  
    }*/
       
    return  m_chunkMeshes;

    /*
    if (!m_chunkMeshes.size())
    {
        m_chunkMeshes.reserve((size_t)m_loadingDistance * 2 + 1);
        for (auto& cnunk : m_loadedChunks)
        {
            m_chunkMeshes.push_back(cnunk.second->GetMesh());
        }      
    }
    return m_chunkMeshes;*/
}



