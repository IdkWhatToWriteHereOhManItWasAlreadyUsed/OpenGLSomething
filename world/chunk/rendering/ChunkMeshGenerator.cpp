#include "ChunkMeshGenerator.h"

Mesh ChunkMeshGenerator::GetChunkMesh(const Chunk& chunk)
{
    Mesh combinedMesh;
    std::vector<Vertex> allVertices;
    std::vector<unsigned int> allIndices;

    allVertices.reserve(12000);
    allIndices.reserve(22000);

    unsigned baseIndex = 0;

    for (int x = 0; x < 16; ++x)
    {
        for (int z = 0; z < 16; ++z)
        {
            for (int y = 0; y < 64; ++y)
            {
                auto block = chunk.GetBlock(x, z, y);

                // Проверяем, является ли блок сплошным
                if (!block.isSolid)
                    continue;

                // Получаем указатели на соседей (nullptr, если за пределами чанка)
                const Block* back = (z - 1 >= 0) ? &chunk.GetBlock(x, z - 1, y) : nullptr;
                const Block* front = (z + 1 < 16) ? &chunk.GetBlock(x, z + 1, y) : nullptr;
                const Block* left = (x - 1 >= 0) ? &chunk.GetBlock(x - 1, z, y) : nullptr;
                const Block* right = (x + 1 < 16) ? &chunk.GetBlock(x + 1, z, y) : nullptr;
                const Block* bottom = (y - 1 >= 0) ? &chunk.GetBlock(x, z, y - 1) : nullptr;
                const Block* top = (y + 1 < 64) ? &chunk.GetBlock(x, z, y + 1) : nullptr;

                // Генерируем меш с учётом соседей
                auto blockMesh = BlockMeshGenerator::GetBlockMesh(block, back, front, left, right, bottom, top);

                auto& verts = blockMesh.GetVertices();
                auto& inds = blockMesh.GetIndices();

                if (!verts.size())
                    continue;

                // Смещаем позиции вершин
                for (int i = 0; i < verts.size(); i++)
                {
                    verts[i].position.x += x + 16 * chunk.x;
                    verts[i].position.y += y;
                    verts[i].position.z += z + 16 * chunk.z;
                }

                allVertices.insert(allVertices.end(), verts.begin(), verts.end());

                for (unsigned int index : inds)
                    allIndices.push_back(index + baseIndex);

                baseIndex += static_cast<unsigned int>(verts.size());
            }
        }
    }

    if (!allVertices.empty())
        combinedMesh.Create(allVertices, allIndices);

    return combinedMesh;
}