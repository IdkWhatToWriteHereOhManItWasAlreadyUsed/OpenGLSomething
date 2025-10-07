#include "ChunkMesh.h"

ChunkMesh::ChunkMesh()
{
    for (auto& x_arr : m_blockMeshes)
        for (auto& y_arr : x_arr)
            for (auto& ptr : y_arr)
                ptr = nullptr;
}

ChunkMesh::~ChunkMesh() = default;

void ChunkMesh::SetBlockMesh(int x, int y, int z, const Mesh & blockMesh)
{
    if (x >= 0 && x < 16 && y >= 0 && y < 64 && z >= 0 && z < 16)  
        m_blockMeshes[x][z][y] = std::make_unique<Mesh>(blockMesh);  
}

void SetBlockMesh(int x, int y, int z, Mesh blockMesh)
{
    if (x >= 0 && x < 16 && y >= 0 && y < 64 && z >= 0 && z < 16)
    {
    }
       // m_blockMeshes[x][z][y] = std::make_unique<Mesh>(blockMesh);
}

std::unique_ptr<Mesh> ChunkMesh::GetCombinedMesh() const
{
    auto combinedMesh = std::make_unique<Mesh>();

    std::vector<Vertex> allVertices;
    std::vector<unsigned int> allIndices;

    allVertices.reserve(120000);
    allIndices.reserve(180000);

    unsigned int baseIndex = 0;

    for (int x = 0; x < 16; ++x)
    {
        for (int z = 0; z < 16; ++z)
        {
            for (int y = 0; y < 64; ++y)
            {
                const auto& meshPtr = m_blockMeshes[x][z][y];
                if (meshPtr)
                {
                    const auto& verts = meshPtr->GetVertices();
                    const auto& inds = meshPtr->GetIndices();

                    allVertices.insert(allVertices.end(), verts.begin(), verts.end());

                    for (unsigned int index : inds)
                    {
                        allIndices.push_back(index + baseIndex);
                    }

                    baseIndex += static_cast<unsigned int>(verts.size());
                }
            }
        }
    }

    if (!allVertices.empty())
    {
        combinedMesh->Create(allVertices, allIndices);
    }

    return combinedMesh;
}