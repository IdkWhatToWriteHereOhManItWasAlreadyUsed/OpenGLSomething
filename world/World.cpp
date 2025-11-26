#include <chrono>
#include "World.h"
#include <algorithm>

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


void World::UpdateChunks(float playerX, float playerZ, bool forceUpdate)
{
    static float prevPlayerX = playerX;
    static float prevPlayerZ = playerZ;

    if (playerX == prevPlayerX && playerZ == prevPlayerZ && !forceUpdate)
        return;

    prevPlayerX = playerX;
    prevPlayerZ = playerZ;

    auto playerChunkCoords = WorldToChunkCoords(playerX, playerZ);

    auto minX = playerChunkCoords.first - m_loadingDistance;
    auto maxX = playerChunkCoords.first + m_loadingDistance;
    auto minZ = playerChunkCoords.second - m_loadingDistance;
    auto maxZ = playerChunkCoords.second + m_loadingDistance;

    // Собираем чанки для удаления (старая логика)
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

    std::unordered_set<GLuint> solidBlocksMeshesToDelete{};
    std::unordered_set<GLuint> transparentBlocksMeshesToDelete{};

    // Создаем список чанков для обработки, отсортированный по расстоянию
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

    // Сортируем чанки по расстоянию от игрока (от ближайших к дальним)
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

    // Обрабатываем чанки в порядке от ближайших к дальним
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

    // Также сортируем существующие чанки для обновления мешей по расстоянию
    std::vector<std::pair<int, int>> chunksToUpdate;
    for (const auto& [key, chunk] : m_loadedChunks)
    {
        if (!chunk->IsMeshValid())
        {
            chunksToUpdate.emplace_back(key);
        }
    }

    // Сортируем чанки для обновления по расстоянию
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

    // Обновляем меши чанков от ближайших к дальним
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

        auto chunkGraphicalData = checkedChunk->GetGraphicalData();
        auto chunkSolidBlocksMeshID = m_solidBlocksGraphicalData.Write(chunkGraphicalData.solidBlocksMeshData, chunkGraphicalData.AABB);
        auto chunkTransparentBlocksMeshID = m_transparentBlocksGraphicalData.Write(chunkGraphicalData.transparentBlocksMeshData, chunkGraphicalData.AABB);
        checkedChunk->SetSolidBlocksMeshID(chunkSolidBlocksMeshID);
        checkedChunk->SetTransparentBlocksMeshID(chunkTransparentBlocksMeshID);
    }

    // Удаляем старые меши и чанки (логика без изменений)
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
}

Block* World::GetBlockPlayerLooksAt(glm::vec3 rayStart, glm::vec3 rayDir, GLfloat distance = 32.0f)
{
    return nullptr;
}

BlocksGraphicalDataBuffer& World::GetSolidBlocksGraphicalData()
{
    return m_solidBlocksGraphicalData;
}

BlocksGraphicalDataBuffer& World::GetTransparentBlocksGraphicalData()
{
    return m_transparentBlocksGraphicalData;
}
