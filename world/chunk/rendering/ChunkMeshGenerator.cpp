#include "ChunkMeshGenerator.h"
#include <chrono>
#include <iostream>

std::pair<std::vector<Vertex>, std::vector<GLuint>> 
ChunkMeshGenerator::GetChunkMeshData(
    const Chunk& chunk, 
    const Chunk* left, const Chunk* right, 
    const Chunk* front, const Chunk* back)
{
    unsigned baseIndex = 0;
    std::array<const Chunk*, 4> neighbors = { left, right, front, back };

    std::vector<Vertex> allVertices;
    std::vector<unsigned int> allIndices;

    allVertices.reserve(15000);
    allIndices.reserve(22500);

    for (int x = 0; x < CHUNK_LENGTH; ++x)
    {
        for (int z = 0; z < CHUNK_WIDTH; ++z)
        {
            for (int y = 0; y < CHUNK_HEIGHT; ++y)
            {
                const Block* block = chunk.GetBlock(x, z, y);

                // тупенько кнш но пока побудет
                if (!block->isSolid) continue;

                // Быстрая проверка видимости граней
                const Block* neighbors[6] = { nullptr };

                // Back (z-1)
                if (z > 0) neighbors[0] = chunk.GetBlock(x, z - 1, y);
                else if (back) neighbors[0] = back->GetBlock(x, CHUNK_WIDTH - 1, y);

                // Front (z+1)
                if (z < CHUNK_WIDTH - 1) neighbors[1] = chunk.GetBlock(x, z + 1, y);
                else if (front) neighbors[1] = front->GetBlock(x, 0, y);

                // Left (x-1)
                if (x > 0) neighbors[2] = chunk.GetBlock(x - 1, z, y);
                else if (left) neighbors[2] = left->GetBlock(CHUNK_LENGTH - 1, z, y);

                // Right (x+1)
                if (x < CHUNK_LENGTH - 1) neighbors[3] = chunk.GetBlock(x + 1, z, y);
                else if (right) neighbors[3] = right->GetBlock(0, z, y);

                // Bottom (y-1)
                if (y > 0) neighbors[4] = chunk.GetBlock(x, z, y - 1);

                // Top (y+1)
                if (y < CHUNK_HEIGHT - 1) neighbors[5] = chunk.GetBlock(x, z, y + 1);

                // Проверяем, есть ли хотя бы одна видимая грань
                bool hasVisibleFace = false;
                for (int i = 0; i < 6; ++i) 
                {
                    if (!neighbors[i] || !neighbors[i]->isSolid) 
                    {
                        hasVisibleFace = true;
                        break;
                    }
                }

                if (!hasVisibleFace) continue;

                auto blockMesh = BlockMeshGenerator::GetBlockMeshData(
                    *block, neighbors[0], neighbors[1], neighbors[2],
                    neighbors[3], neighbors[4], neighbors[5]);

                auto& verts = blockMesh.first;
                auto& inds = blockMesh.second;

                if (verts.empty()) continue;

                const float posX = x + 16 * chunk.x;
                const float posY = static_cast<float>(y);
                const float posZ = z + 16 * chunk.z;

                for (auto& vertex : verts) 
                {
                    vertex.Position.x += posX;
                    vertex.Position.y += posY;
                    vertex.Position.z += posZ;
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