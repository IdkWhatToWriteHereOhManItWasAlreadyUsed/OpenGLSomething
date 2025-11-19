#include "ChunkMeshGenerator.h"

std::pair<std::vector<Vertex>, std::vector<GLuint>> ChunkMeshGenerator::GetChunkMeshData(const Chunk& chunk)
{
   // std::vector<Vertex> allVertices;
   // std::vector<unsigned int> allIndices;
  //  return Mesh(allVertices, allIndices);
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

                const Block* back = (z - 1 >= 0) ? chunk.GetBlock(x, z - 1, y) : nullptr;
                const Block* front = (z + 1 < 16) ? chunk.GetBlock(x, z + 1, y) : nullptr;
                const Block* left = (x - 1 >= 0) ? chunk.GetBlock(x - 1, z, y) : nullptr;
                const Block* right = (x + 1 < 16) ? chunk.GetBlock(x + 1, z, y) : nullptr;
                const Block* bottom = (y - 1 >= 0) ? chunk.GetBlock(x, z, y - 1) : nullptr;
                const Block* top = (y + 1 < 64) ? chunk.GetBlock(x, z, y + 1) : nullptr;


                auto blockMesh = BlockMeshGenerator::GetBlockMeshData(*block, back, front, left, right, bottom, top);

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