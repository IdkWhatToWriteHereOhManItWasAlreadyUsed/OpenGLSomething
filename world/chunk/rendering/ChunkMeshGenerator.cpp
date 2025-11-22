#include "ChunkMeshGenerator.h"
#include <windows.h>
#include <psapi.h>
#include <iostream>

#pragma comment(lib, "psapi.lib")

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

                if (x > 0)
                    neighbors[0] = chunk.GetBlock(x - 1, z, y);
                else
                    if (left)
                        neighbors[0] = left->GetBlock(CHUNK_LENGTH - 1, z, y);

                if (x < CHUNK_LENGTH - 1)
                    neighbors[1] = chunk.GetBlock(x + 1, z, y);
                else
                    if (right)
                        neighbors[1] = right->GetBlock(0, z, y);

                if (z > 0)
                    neighbors[2] = chunk.GetBlock(x, z - 1, y);
                else
                    if (back)
                        neighbors[2] = back->GetBlock(x, CHUNK_WIDTH - 1, y);

                if (z < CHUNK_WIDTH - 1)
                    neighbors[3] = chunk.GetBlock(x, z + 1, y);
                else
                    if (front)
                        neighbors[3] = front->GetBlock(x, 0, y);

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
                    *block,
                    neighbors[2],  // back (Z-1)
                    neighbors[3],  // front (Z+1) 
                    neighbors[0],  // left (X-1)
                    neighbors[1],  // right (X+1)
                    neighbors[4],  // bottom (Y-1)
                    neighbors[5]   // top (Y+1)
                );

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

    SIZE_T verticesSizeKB = (allVertices.size() * sizeof(Vertex)) / 1024;
    SIZE_T indicesSizeKB = (allIndices.size() * sizeof(GLuint)) / 1024;
    SIZE_T totalDataSizeKB = verticesSizeKB + indicesSizeKB;

    SIZE_T memoryDifference = (endMemory - startMemory) - totalDataSizeKB;

    /*
    if (memoryDifference > 10 && memoryDifference < 3000) {
        std::cout << "разница " << memoryDifference
            << " KB (вершины: " << verticesSizeKB << " KB, индексы: " << indicesSizeKB
            << " KB, всего данных: " << totalDataSizeKB << " KB)" << std::endl;
    }
    */

    return std::pair(allVertices, allIndices);
}