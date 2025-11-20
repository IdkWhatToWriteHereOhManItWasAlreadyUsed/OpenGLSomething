#include "ChunkMeshGenerator.h"

std::pair<std::vector<Vertex>, std::vector<GLuint>> ChunkMeshGenerator::GetChunkMeshData(const Chunk& chunk, const Chunk* left, const Chunk* right, const Chunk* front, const Chunk* back)
{
    std::vector<Vertex> allVertices;
    std::vector<unsigned int> allIndices;

    allVertices.reserve(12000);
    allIndices.reserve(20000);

    unsigned baseIndex = 0;

    for (int x = 0; x < CHUNK_LENGTH; ++x)
    {
        for (int z = 0; z < CHUNK_WIDTH; ++z)
        {
            for (int y = 0; y < CHUNK_HEIGHT; ++y)
            {
                auto block = chunk.GetBlock(x, z, y);

                if (!block->isSolid)
                    continue;

                auto getBackBlock = [&]() -> const Block* {
                    if (z - 1 >= 0) return chunk.GetBlock(x, z - 1, y);
                    if (back) return back->GetBlock(x, 15, y);
                    return nullptr; 
                    };

                auto getFrontBlock = [&]() -> const Block* {
                    if (z + 1 < CHUNK_WIDTH) return chunk.GetBlock(x, z + 1, y);
                    if (front) return front->GetBlock(x, 0, y);
                    return nullptr;
                    };

                auto getLeftBlock = [&]() -> const Block* {
                    if (x - 1 >= 0) return chunk.GetBlock(x - 1, z, y);
                    if (left) return left->GetBlock(15, z, y);
                    return nullptr;
                    };

                auto getRightBlock = [&]() -> const Block* {
                    if (x + 1 < CHUNK_LENGTH) return chunk.GetBlock(x + 1, z, y);
                    if (right) return right->GetBlock(0, z, y);
                    return nullptr;
                    };

                auto getBottomBlock = [&]() -> const Block* {
                    return (y - 1 >= 0) ? chunk.GetBlock(x, z, y - 1) : nullptr;
                    };

                auto getTopBlock = [&]() -> const Block* {
                    return (y + 1 < CHUNK_HEIGHT) ? chunk.GetBlock(x, z, y + 1) : nullptr;
                    };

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
