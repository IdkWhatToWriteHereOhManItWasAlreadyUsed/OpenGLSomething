#include "ChunkMeshGenerator.h"
#include <windows.h>
#include <psapi.h>
#include <iostream>

#pragma comment(lib, "psapi.lib")

// ‘ункци€ дл€ получени€ текущего потреблени€ пам€ти процесса (в KB)
SIZE_T getMemoryUsage() {
    PROCESS_MEMORY_COUNTERS pmc;
    if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
        return pmc.WorkingSetSize / 1024;
    }
    return 0;
}

std::pair<std::vector<Vertex>, std::vector<GLuint>>
ChunkMeshGenerator::GetChunkMeshData(
    const Chunk& chunk,
    const Chunk* left, const Chunk* right,
    const Chunk* front, const Chunk* back)
{
    SIZE_T startMemory = getMemoryUsage();

    std::vector<Vertex> allVertices;
    std::vector<unsigned int> allIndices;

    allVertices.reserve(15000);
    allIndices.reserve(22500);

    unsigned baseIndex = 0;

    // ѕредварительно вычисл€ем соседние блоки дл€ граничных случаев
    std::array<const Chunk*, 4> neighbors = { left, right, front, back };

    for (int x = 0; x < CHUNK_LENGTH; ++x)
    {
        for (int z = 0; z < CHUNK_WIDTH; ++z)
        {
            for (int y = 0; y < CHUNK_HEIGHT; ++y)
            {
                const Block* block = chunk.GetBlock(x, z, y);

                if (block->type == BlockType::Air)
                    continue;

                const Block* neighbors[6] = { nullptr };

                if (z > 0)
                    neighbors[0] = chunk.GetBlock(x, z - 1, y);
                else
                    if (back)
                        neighbors[0] = back->GetBlock(x, CHUNK_WIDTH - 1, y);

                if (z < CHUNK_WIDTH - 1) neighbors[1] = chunk.GetBlock(x, z + 1, y);
                else
                    if (front)
                        neighbors[1] = front->GetBlock(x, 0, y);

                if (x > 0)
                    neighbors[2] = chunk.GetBlock(x - 1, z, y);
                else
                    if (left)
                        neighbors[2] = left->GetBlock(CHUNK_LENGTH - 1, z, y);

                if (x < CHUNK_LENGTH - 1)
                    neighbors[3] = chunk.GetBlock(x + 1, z, y);
                else
                    if (right)
                        neighbors[3] = right->GetBlock(0, z, y);

                if (y > 0)
                    neighbors[4] = chunk.GetBlock(x, z, y - 1);

                if (y < CHUNK_HEIGHT - 1)
                    neighbors[5] = chunk.GetBlock(x, z, y + 1);

                bool hasVisibleFace = false;
                for (int i = 0; i < 6; ++i) {
                    if (!neighbors[i] || !neighbors[i]->isSolid) {
                        hasVisibleFace = true;
                        break;
                    }
                }

                if (!hasVisibleFace)
                    continue;

                auto blockMesh = BlockMeshGenerator::GetBlockMeshData(
                    *block, neighbors[0], neighbors[1], neighbors[2],
                    neighbors[3], neighbors[4], neighbors[5]);

                ////

                blockMesh = BlockMeshGenerator::GetBlockMeshData(
                    *block, nullptr, nullptr, nullptr,
                    nullptr, nullptr, nullptr);

                return blockMesh;
                auto& verts = blockMesh.first;
                auto& inds = blockMesh.second;

                if (verts.empty()) continue;

                const float posX = x + 16 * chunk.x;
                const float posY = static_cast<float>(y);
                const float posZ = z + 16 * chunk.z;

                for (auto& vertex : verts) {
                    vertex.Position.x += posX;
                    vertex.Position.y += posY;
                    vertex.Position.z += posZ;
                }

                allVertices.insert(allVertices.end(), verts.begin(), verts.end());

                for (unsigned int index : inds) {
                    allIndices.push_back(index + baseIndex);
                }

                baseIndex += static_cast<unsigned int>(verts.size());
            }
        }
    }

    SIZE_T endMemory = getMemoryUsage();

    // ¬ычисл€ем размер данных вершин и индексов в KB
    SIZE_T verticesSizeKB = (allVertices.size() * sizeof(Vertex)) / 1024;
    SIZE_T indicesSizeKB = (allIndices.size() * sizeof(GLuint)) / 1024;
    SIZE_T totalDataSizeKB = verticesSizeKB + indicesSizeKB;

    // ¬ычисл€ем разницу в пам€ти (исключа€ размер самих данных)
    SIZE_T memoryDifference = (endMemory - startMemory) - totalDataSizeKB;

    // ¬ыводим только если разница более 10 KB

    /*
    if (memoryDifference > 10 && memoryDifference < 3000) {
        std::cout << "разница " << memoryDifference
            << " KB (вершины: " << verticesSizeKB << " KB, индексы: " << indicesSizeKB
            << " KB, всего данных: " << totalDataSizeKB << " KB)" << std::endl;
    }
    */

    return std::pair(allVertices, allIndices);
}