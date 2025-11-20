#include "ChunkMeshGenerator.h"

std::pair<std::vector<Vertex>, std::vector<GLuint>> ChunkMeshGenerator::GetChunkMeshData(const Chunk& chunk, const Chunk* left, const Chunk* right, const Chunk* front, const Chunk* back)
{
    std::vector<Vertex> allVertices;
    std::vector<unsigned int> allIndices;

    allVertices.reserve(12000);
    allIndices.reserve(20000);

    unsigned baseIndex = 0;

    for (int x = 0; x < 16; ++x)
    {
        for (int z = 0; z < 16; ++z)
        {
            for (int y = 0; y < 64; ++y)
            {
                auto block = chunk.GetBlock(x, z, y);

                if (!block->isSolid)
                    continue;

                // Функции для получения соседних блоков с учетом соседних чанков
                auto getBackBlock = [&]() -> const Block* {
                    if (z - 1 >= 0) return chunk.GetBlock(x, z - 1, y);
                    if (back) return back->GetBlock(x, 15, y); // Блок из заднего чанка
                    return nullptr; // Если чанка нет, считаем что нет блока
                    };

                auto getFrontBlock = [&]() -> const Block* {
                    if (z + 1 < 16) return chunk.GetBlock(x, z + 1, y);
                    if (front) return front->GetBlock(x, 0, y); // Блок из переднего чанка
                    return nullptr;
                    };

                auto getLeftBlock = [&]() -> const Block* {
                    if (x - 1 >= 0) return chunk.GetBlock(x - 1, z, y);
                    if (left) return left->GetBlock(15, z, y); // Блок из левого чанка
                    return nullptr;
                    };

                auto getRightBlock = [&]() -> const Block* {
                    if (x + 1 < 16) return chunk.GetBlock(x + 1, z, y);
                    if (right) return right->GetBlock(0, z, y); // Блок из правого чанка
                    return nullptr;
                    };

                // Для верхних и нижних блоков соседние чанки не нужны (только по Y)
                auto getBottomBlock = [&]() -> const Block* {
                    return (y - 1 >= 0) ? chunk.GetBlock(x, z, y - 1) : nullptr;
                    };

                auto getTopBlock = [&]() -> const Block* {
                    return (y + 1 < 64) ? chunk.GetBlock(x, z, y + 1) : nullptr;
                    };

                // Получаем соседние блоки
                const Block* backBlock = getBackBlock();
                const Block* frontBlock = getFrontBlock();
                const Block* leftBlock = getLeftBlock();
                const Block* rightBlock = getRightBlock();
                const Block* bottomBlock = getBottomBlock();
                const Block* topBlock = getTopBlock();

                auto blockMesh = BlockMeshGenerator::GetBlockMeshData(
                    *block, backBlock, frontBlock, leftBlock, rightBlock, bottomBlock, topBlock);

                auto& verts = blockMesh.first;
                auto& inds = blockMesh.second;

                if (!verts.size())
                    continue;

                for (int i = 0; i < verts.size(); i++)
                {
                    verts[i].Position.x += x + 16 * chunk.x;
                    verts[i].Position.y += y;
                    verts[i].Position.z += z + 16 * chunk.z;
                }

                allVertices.insert(allVertices.end(), verts.begin(), verts.end());

                for (unsigned int index : inds)
                    allIndices.push_back(index + baseIndex);

                baseIndex += static_cast<unsigned int>(verts.size());
            }
        }
    }

    return std::pair(std::move(allVertices), std::move(allIndices));
}
